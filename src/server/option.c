/* $Id: option.c,v 5.10 2001/05/28 16:28:59 bertg Exp $
 *
 * XPilot, a multiplayer gravity war game.  Copyright (C) 1991-2001 by
 *
 *      Bjørn Stabell        <bjoern@xpilot.org>
 *      Ken Ronny Schouten   <ken@xpilot.org>
 *      Bert Gijsbers        <bert@xpilot.org>
 *      Dick Balaska         <dick@xpilot.org>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>

#ifndef _WINDOWS
# include <unistd.h>
#endif

#define SERVER
#include "version.h"
#include "config.h"
#include "const.h"
#include "global.h"
#include "proto.h"
#include "defaults.h"
#include "error.h"
#include "types.h"
#include "commonproto.h"


char option_version[] = VERSION;


#define	HASH_SIZE	317


typedef struct _hash_value hash_value;
struct _hash_value {
    char	*value;
    int		override;
    optOrigin	origin;
    option_desc	*desc;
    int		refcount;
};


typedef struct _hash_node hash_node;
struct _hash_node {
    hash_node	*next;
    char	*name;
    hash_value	*value;
};


static int hash_nodes_allocated;
static int hash_nodes_freed;
static int hash_values_allocated;
static int hash_values_freed;
static hash_node* Option_hash_array[HASH_SIZE];


/*
 * Compute a reasonable case-insensitive hash value across a character string.
 */
static int Option_hash_string(const char *name)
{
    unsigned int	hashVal = 0;
    const unsigned char	*string = (const unsigned char *)name;
    int			i;

    for (i = 0; string[i] != '\0'; i++) {
	unsigned char	c = string[i];

	if (isascii(c) && isalpha(c) && islower(c)) {
	    c = toupper(c);
	}

	hashVal = (((hashVal << 3) + c) ^ i);

	while (hashVal > HASH_SIZE) {
	    hashVal = (hashVal % HASH_SIZE) + (hashVal / HASH_SIZE);
	}
    }

    return (int)(hashVal % HASH_SIZE);
}


/*
 * Free a hash value structure if its
 * reference count drops to zero.
 */
static void Option_free_value(hash_value* val)
{
    if (val->refcount <= 0) {
	error("Illegal refcount in free_value");
	return;
    }
    val->refcount--;
    if (val->refcount == 0) {
	if (val->value) {
	    if (!val->desc || val->value != val->desc->defaultValue) {
		free(val->value);
		val->value = NULL;
	    }
	}
	free(val);
	hash_values_freed++;
    }
}


/*
 * Allocate a new option hash value and fill in its values.
 */
static hash_value *Option_allocate_value(
	const char	*value,
	option_desc	*desc,
	optOrigin	origin)
{
    hash_value	*tmp = (hash_value *)malloc(sizeof(hash_value));

    if (tmp == NULL) {
	error("Not enough memory");
    }
    else {
	tmp->desc = desc;
	tmp->override = 0;
	tmp->origin = origin;
	tmp->refcount = 0;
	if (value == NULL) {
	    if (desc != NULL && desc->defaultValue != NULL) {
		tmp->value = xp_safe_strdup(desc->defaultValue);
	    }
	    else {
		tmp->value = NULL;
	    }
	}
	else {
	    tmp->value = xp_strdup(value);
	    if (tmp->value == NULL) {
		error("Not enough memory");
		free(tmp);
		tmp = NULL;
	    }
	}
    }

    if (tmp) {
	hash_values_allocated++;
    }

    return tmp;
}


/*
 * Free a hash node and its hash value.
 */
static void Option_free_node(hash_node* node)
{
    if (node->value) {
	Option_free_value(node->value);
	node->value = NULL;
    }
    node->next = NULL;
    free(node);
    hash_nodes_freed++;
}


/*
 * Allocate a new node for the hash table and fill in its values.
 */
static hash_node *Option_allocate_node(const char *name, hash_value *value)
{
    hash_node	*tmp = (hash_node *)malloc(sizeof(hash_node));

    if (tmp == NULL) {
	error("Not enough memory");
    }
    else {
	tmp->next = NULL;
	tmp->value = value;
	tmp->name = xp_strdup(name);
	if (tmp->name == NULL) {
	    error("Not enough memory");
	    free(tmp);
	    tmp = NULL;
	}
	else {
	    if (tmp->value) {
		tmp->value->refcount++;
	    }
	}
    }

    if (tmp) {
	hash_nodes_allocated++;
    }

    return tmp;
}


/*
 * Add a hash node to the hash table.
 */
static void Option_add_node(hash_node *node)
{
    hash_node	*np;
    int		ix = Option_hash_string(node->name);

    for (np = Option_hash_array[ix]; np; np = np->next) {
	if (!strcasecmp(node->name, np->name)) {
	    error("Option_add_node node exists (%s, %s)\n",
		    node->name, np->name);
	    exit(1);
	}
    }

    node->next = Option_hash_array[ix];
    Option_hash_array[ix] = node;
}


/*
 * Add an option description to the hash table.
 */
bool Option_add_desc(option_desc *desc)
{
    hash_value	*val = Option_allocate_value(NULL, desc, OPT_INIT);
    hash_node	*node1, *node2;

    if (!val) {
	return FALSE;
    }

    node1 = Option_allocate_node(desc->name, val);
    if (!node1) {
	Option_free_value(val);
	return FALSE;
    }

    node2 = NULL;
    if (strcasecmp(desc->name, desc->commandLineOption)) {
	node2 = Option_allocate_node(desc->commandLineOption, val);
	if (!node2) {
	    Option_free_node(node1);
	    return FALSE;
	}
    }

    Option_add_node(node1);
    if (node2 != NULL) {
	Option_add_node(node2);
    }

    return TRUE;
}


/*
 * Convert an option origin enumerated constant
 * to a character representation.
 */
static const char* Origin_name(optOrigin opt_origin)
{
    const char *source;

    switch (opt_origin) {
	case OPT_COMMAND: source = "command line"; break;
	case OPT_DEFAULTS: source = "defaults file"; break;
	case OPT_MAP: source = "map file"; break;
	default: source = "unknow origin"; break;
    }

    return source;
}


/*
 * Modify the value for a hash node.
 */
static void Option_change_node(
	hash_node	*node,
	const char	*name,
	const char	*value,
	int		override,
	optOrigin	opt_origin)
{
    bool	set_ok = FALSE;

    if (node->value == NULL) {
	set_ok = TRUE;
    }
    else {
	if (node->value->desc != NULL) {
	    option_desc	*desc = node->value->desc;
	    if ((desc->flags & opt_origin) == 0) {
		warn("Not allowed to change option '%s' from %s.",
		      node->name, Origin_name(opt_origin));
		return;
	    }
	}

	switch (opt_origin) {
	    case OPT_COMMAND:
		/* command line always overrides */
		set_ok = TRUE;
		break;

	    case OPT_DEFAULTS:
		switch (node->value->origin) {
		    case OPT_COMMAND:
			/* never modify command line arg. */
			break;

		    case OPT_DEFAULTS:
			/* can't change if previous value has override. */
			if (!node->value->override) {
			    set_ok = TRUE;
			}
			break;

		    case OPT_MAP:
			/* defaults file override wins over map. */
			if (override) {
			    set_ok = TRUE;
			}
			break;
		    
		    case OPT_INIT:
			set_ok = TRUE;
			break;

		    default:
			error("unknown node->value origin in set value");
			exit(1);
		}
		break;

	    case OPT_MAP:
		switch (node->value->origin) {
		    case OPT_COMMAND:
			/* never modify command line arg. */
			break;

		    case OPT_DEFAULTS:
			/* can't change if defaults value has override. */
			if (!node->value->override) {
			    set_ok = TRUE;
			}
			break;

		    case OPT_MAP:
			/* can't change if previous value has override. */
			if (!node->value->override) {
			    set_ok = TRUE;
			}
			break;
		    
		    case OPT_INIT:
			set_ok = TRUE;
			break;

		    default:
			error("unknown node->value origin in set value");
			exit(1);
		}
		break;

	    default:
		error("unknown opt_origin in set value");
		exit(1);
	}
    }

    if (set_ok == TRUE) {
	if (node->value == NULL) {
	    node->value = Option_allocate_value(value, NULL, opt_origin);
	    if (node->value == NULL) {
		error("Not enough memory.");
		exit(1);
	    }
	    else {
		node->value->refcount++;
	    }
	}
	else {
	    if (node->value->value != NULL) {
		option_desc *desc = node->value->desc;
		if (!desc || node->value->value != desc->defaultValue) {
		    free(node->value->value);
		}
	    }
	    if (value == NULL) {
		node->value->value = NULL;
	    }
	    else {
		node->value->value = xp_strdup(value);
	    }
	}
	node->value->override = override;
	node->value->origin = opt_origin;
    }
#if DEVELOPMENT
    else {
	warn("Not modifying option '%s' set by '%s' by '%s'\n",
	     node->name, Origin_name(node->value->origin), opt_origin);
    }
#endif
}


/*
 * Scan through the hash table of option name-value pairs looking for an option
 * with the specified name; if found, and if override is true, change to the
 * new value; if found and override is not true, do nothing. If not found, add
 * to the hash table regardless of override.   Either way, if desc is nonzero,
 * it is attached to the name-value pair - this will only happen once anyway.
 */
void Option_set_value(
	const char	*name,
	const char	*value,
	int		override,
	optOrigin	opt_origin)
{
    hash_node	*np;
    hash_value	*vp;
    int		ix = Option_hash_string(name);

    for (np = Option_hash_array[ix]; np; np = np->next) {
	if (!strcasecmp(name, np->name)) {
	    Option_change_node(np, name, value, override, opt_origin);
	    return;
	}
    }

    if (!value) {
	return;
    }

    vp = Option_allocate_value(value, NULL, opt_origin);
    if (!vp) {
	exit(1);
    }
    np = Option_allocate_node(name, vp);
    if (!np) {
	exit(1);
    }

    np->next = Option_hash_array[ix];
    Option_hash_array[ix] = np;
}


/*
 * Return the value of the specified option,
 * or (char *)0 if there is no value for that option.
 */
char *getOption(const char *name)
{
    hash_node	*np;
    int		ix = Option_hash_string(name);

    for (np = Option_hash_array[ix]; np; np = np->next) {
	if (!strcasecmp(name, np->name)) {
	    return np->value->value;
	}
    }

    return (char *)NULL;
}


/*
 * Free all hashed options related dynamically allocated memory.
 */
void Options_hash_free(void)
{
    int		i;
    hash_node	*np;

    for (i = 0; i < HASH_SIZE; i++) {
	while ((np = Option_hash_array[i]) != NULL) {
	    Option_hash_array[i] = np->next;
	    Option_free_node(np);
	}
    }

    if (hash_nodes_allocated != hash_nodes_freed) {
	errno = 0;
	error("hash nodes alloc = %d, hash nodes free = %d, delta = %d\n",
		hash_nodes_allocated, hash_nodes_freed,
		hash_nodes_allocated - hash_nodes_freed);
    }

    if (hash_values_allocated != hash_values_freed) {
	errno = 0;
	error("hash values alloc = %d, hash values free = %d, delta = %d\n",
		hash_values_allocated, hash_values_freed,
		hash_values_allocated - hash_values_freed);
    }
}


/*
 * Print info about our hashing function performance.
 */
void Options_hash_performance(void)
{
#ifdef DEVELOPMENT
    int			bucket_use_count;
    int			i;
    hash_node		*np;
    unsigned char	histo[HASH_SIZE];
    char		msg[MSG_LEN];

    if (getenv("XPILOTSHASHPERF") == NULL) {
	return;
    }

    memset(histo, 0, sizeof(histo));
    for (i = 0; i < HASH_SIZE; i++) {
	bucket_use_count = 0;
	for (np = Option_hash_array[i]; np; np = np->next) {
	    bucket_use_count++;
	}
	histo[bucket_use_count]++;
    }

    sprintf(msg, "hash perf histo:");
    for (i = 0; i < NELEM(histo); i++) {
	sprintf(msg + strlen(msg), " %d", histo[i]);
	if (strlen(msg) > 75) {
	    break;
	}
    }
    printf("%s\n", msg);
#endif
}


/*
 * Set the option description variable.
 */
static void Option_parse_node(hash_node *np)
{
    option_desc	*desc;
    const char	*value;

    /* Does it have a description?   If so, get a pointer to it */
    if ((desc = np->value->desc) == NULL) {
	return;
    }

    /* get value from command line, defaults file or map file. */
    value = np->value->value;
    if (value == NULL) {
	/* no value has been set, so get the option default value. */
	value = desc->defaultValue;
	if (value == NULL) {
	    /* no value at all.  (mapData or serverHost.) */
	    return;
	}
    }

    if (!desc->variable) {
	if (desc->type == valVoid) {
	    return;
	}
	else {
	    abort();
	}
    }

    switch (desc->type) {

    case valVoid:
	break;

    case valInt:
	{
	    int	*ptr = (int *)desc->variable;

	    *ptr = atoi(value);
	    break;
	}

    case valReal:
	{
	    DFLOAT	*ptr = (DFLOAT *)desc->variable;

	    *ptr = atof(value);
	    break;
	}

    case valBool:
	{
	    bool	*ptr = (bool *)desc->variable;

	    if (!strcasecmp(value, "yes")
		|| !strcasecmp(value, "on")
		|| !strcasecmp(value, "true"))
		*ptr = true;
	    else if (!strcasecmp(value, "no")
		     || !strcasecmp(value, "off")
		     || !strcasecmp(value, "false"))
		*ptr = false;
	    else {
		error("Invalid boolean value for %s - %s\n",
		      desc->name, value);
	    }
	    break;
	}

    case valIPos:
	{
	    ipos	*ptr = (ipos *)desc->variable;
	    char	*s;

	    s = strchr(value, ',');
	    if (!s) {
		error("Invalid coordinate pair for %s - %s\n",
		      desc->name, value);
		break;
	    }
	    ptr->x = atoi(value);
	    ptr->y = atoi(++s);
	    break;
	}

    case valString:
	{
	    char	**ptr = (char **)desc->variable;

	    *ptr = xp_strdup(value);
	    if (*ptr == NULL) {
		error("Not enough memory");
		exit(1);
	    }
	    break;
	}

    case valSec:
	{
	    int	*ptr = (int *)desc->variable;

	    *ptr = (int)(atof(value) * FPS);
	    break;
	}

    case valPerSec:
	{
	    DFLOAT	*ptr = (DFLOAT *)desc->variable;

	    *ptr = (DFLOAT)(atof(value) / FPS);
	    break;
	}
    }
}


/*
 * Go through the hash table looking for name-value pairs that have defaults
 * assigned to them.   Process the defaults and, if possible, set the
 * associated variables.
 */
void Options_parse(void)
{
    int		i;
    hash_node	*np;
    char	*fpsstr;

    /*
     * This must be done in order that FPS will return the eventual
     * frames per second for computing valSec and valPerSec.
     */
    if ((fpsstr = getOption("framesPerSecond")) != NULL) {
	framesPerSecond = atoi(fpsstr);
    }
    if (FPS <= 0) {
	errno = 0;
	error("Can't run with %d frames per second, should be positive\n",
	    FPS);
	End_game();
    }

    for (i = 0; i < HASH_SIZE; i++) {
	for (np = Option_hash_array[i]; np; np = np->next) {
	    Option_parse_node(np);
	}
    }

    Options_hash_performance();
    Options_hash_free();
}


