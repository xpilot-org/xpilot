/* $Id: default.c,v 3.7 1993/06/19 18:17:00 bjoerns Exp $
 *
 *	This file is part of the XPilot project, written by
 *
 *	    Bjørn Stabell (bjoerns@staff.cs.uit.no)
 *	    Ken Ronny Schouten (kenrsc@stud.cs.uit.no)
 *
 *	Copylefts are explained in the LICENSE file.
 */

#include <X11/Xos.h>
#include <X11/keysym.h>
#ifdef	apollo
#    include <X11/ap_keysym.h>
#endif
#include "const.h"
#include "object.h"
#include "client.h"
#include "pack.h"
#include "bit.h"

#ifndef	lint
static char sourceid[] =
    "@(#)$Id: default.c,v 3.7 1993/06/19 18:17:00 bjoerns Exp $";
#endif

/*
 * Default fonts
 */
#define GAME_FONT		"-*-times-*-*-*-*-18-*-*-*-*-*-iso8859-1"
#define MESSAGE_FONT		"-*-times-*-*-*-*-14-*-*-*-*-*-iso8859-1"
#define SCORE_LIST_FONT		"-*-fixed-bold-*-*-*-13-*-*-*-c-*-iso8859-1"
#define BUTTON_FONT		"-*-*-bold-o-*-*-14-*-*-*-*-*-iso8859-1"
#define TEXT_FONT		"-*-*-bold-i-*-*-14-*-*-*-p-*-iso8859-1"


static struct _keyResources
{
    char    *resource;
    keys_t	key;
    char	*helpLine;
} keyResources[] = {
    "keyTurnLeft",		KEY_TURN_LEFT,	"Turn left (anti-clockwise)",
    "keyTurnRight",		KEY_TURN_RIGHT,	"Turn right (clockwise)",
    "keyThrust",		KEY_THRUST,	"Thrust",
    "keyShield",		KEY_SHIELD,	"Raise shield",
    "keyFireShot",		KEY_FIRE_SHOT,	"Fire shot",
    "keyFireMissile",	KEY_FIRE_MISSILE,	"Fire missile",
    "keyFireTorpedo",       KEY_FIRE_TORPEDO,	"Fire torpedo",
    "keyFireHeat",          KEY_FIRE_HEAT,	"Fire heat seaking missile",
    "keyFireNuke",          KEY_FIRE_NUKE,	"Fire nuclear missile",
    "keyDropMine",		KEY_DROP_MINE,	"Drop a mine (bomb)",
    "keyDetachMine",	KEY_DETACH_MINE,	"Detach a mine",
    "keyLockClose", 	KEY_LOCK_CLOSE,	"Lock on closest player",
    "keyLockNext", 		KEY_LOCK_NEXT,	"Lock on next player",
    "keyLockPrev", 		KEY_LOCK_PREV,	"Lock on previous player",
    "keyRefuel",		KEY_REFUEL,	"Refuel",
    "keyCloak",		KEY_CLOAK,	"Toggle cloakdevice",
    "keyEcm",		KEY_ECM,	"Use ECM",
    "keySelfDestruct",	KEY_SELF_DESTRUCT,	"Toggle self destruct",
    "keyIdMode",		KEY_ID_MODE,	"Toggle ID mode",
    "keyPause",		KEY_PAUSE,	"Toggle pause mode",
    "keySwapSettings",	KEY_SWAP_SETTINGS,"Swap control settings",
    "keyChangeHome",	KEY_CHANGE_HOME,"Change home base",
    "keyConnector",		KEY_CONNECTOR,	"Use connector (pick up ball)",
    "keyDropBall",		KEY_DROP_BALL,	"Drop a ball",
    "keyTankNext",          KEY_TANK_NEXT,	"Shift to next tank",
    "keyTankPrev",          KEY_TANK_PREV,	"Shift to previous tank",
    "keyTankDetach",        KEY_TANK_DETACH,	"Detach tank",
    "keyIncreasePower",	KEY_INCREASE_POWER,	"Increase power",
    "keyDecreasePower",	KEY_DECREASE_POWER,	"Decrease power",
    "keyIncreaseTurnspeed",	KEY_INCREASE_TURNSPEED,	"Increase turnspeed",
    "keyDecreaseTurnspeed",	KEY_DECREASE_TURNSPEED,	"Decrease turnspeed",
    "keyTransporter",	KEY_TRANSPORTER,	"Use transporter",
    "keyToggleVelocity",	KEY_TOGGLE_VELOCITY,	"N/A",
    "keyToggleCompass",	KEY_TOGGLE_COMPASS,	"N/A",
};


static int ON(char *optval)
{
    return (strcasecmp(optval, "true") == 0
	    || strcasecmp(optval, "on") == 0
	    || strcasecmp(optval, "yes") == 0);
}


static float atod(char *str)
{
    float tmp;

    sscanf(str, "%f", &tmp);
    return (tmp);
}


char* Get_keyhelpstring(keys_t key)
{
    int i=0;
    char* str = NULL;

    for (i = 0; i < NELEM(keyResources); i++)
	if (keyResources[i].key == key) {
	    str = keyResources[i].helpLine;
	    break;
	}

    return str;
}


void Get_defaults(client_t *pl)
{
    char		*str;
    int			i;
    static struct _keyDefs keyDefs[MAX_KEY_DEFS] =
	{
	    XK_a,			KEY_TURN_LEFT,
	    XK_s,			KEY_TURN_RIGHT,
	    XK_Shift_R,		KEY_THRUST,
	    XK_space,		KEY_SHIELD,
	    XK_Return,		KEY_FIRE_SHOT,
	    XK_backslash,		KEY_FIRE_MISSILE,
	    XK_quoteright,          KEY_FIRE_TORPEDO,
	    XK_semicolon,           KEY_FIRE_HEAT,
	    XK_n,                   KEY_FIRE_NUKE,
	    XK_Tab,			KEY_DROP_MINE,
	    XK_bracketright,	KEY_DETACH_MINE,
	    XK_Select,		KEY_LOCK_CLOSE,
	    XK_Next,		KEY_LOCK_NEXT,
	    XK_Prior,		KEY_LOCK_PREV,
	    XK_Home,		KEY_CHANGE_HOME,
	    XK_Control_L,		KEY_REFUEL,
	    XK_bracketleft,		KEY_ECM,
	    XK_Delete,		KEY_CLOAK,
	    XK_t,			KEY_TRANSPORTER,
	    XK_Control_L,		KEY_CONNECTOR,
	    XK_d,			KEY_DROP_BALL,
	    XK_q,			KEY_SELF_DESTRUCT,
	    XK_i,			KEY_ID_MODE,
	    XK_p,			KEY_PAUSE,
	    XK_v,			KEY_TOGGLE_VELOCITY,
	    XK_c,			KEY_TOGGLE_COMPASS,
	    XK_Escape,		KEY_SWAP_SETTINGS,
	    XK_KP_Multiply,		KEY_INCREASE_POWER,
	    XK_KP_Divide,		KEY_DECREASE_POWER,
	    XK_KP_Add,		KEY_INCREASE_TURNSPEED,
	    XK_KP_Subtract,		KEY_DECREASE_TURNSPEED,
	    XK_w,                   KEY_TANK_PREV,
	    XK_e,                   KEY_TANK_NEXT,
	    XK_r,                   KEY_TANK_DETACH,
	};


    /*
     * Defaults.
     */
    pl->power			= 45.0;
    pl->turnspeed		= 30.0;
    pl->turnresistance		= 0.12;

    pl->power_s			= 35.0;
    pl->turnspeed_s		= 25.0;
    pl->turnresistance_s	= 0.12;
    pl->fuel.l3			= 500;
    pl->fuel.l2			= 200;
    pl->fuel.l1			= 100;
    pl->instruments		= SHOW_HUD_INSTRUMENTS | SHOW_HUD_HORIZONTAL;
    pl->instruments		|= SHOW_SHIP_NAME;
    bcopy(keyDefs, pl->keyDefs, sizeof(keyDefs));

    /*
     * Name
     */
    if (pl->name[0] == '\0') {
	if ((pl->disp != NULL)
	    && (str = XGetDefault(pl->disp, "xpilot", "name")) != NULL) {
	    strncpy(pl->name, str, MAX_NAME_LEN);
	    pl->name[MAX_NAME_LEN-1] = '\0';
	} else
	    strcpy(pl->name, pl->realname);
    }
    CAP_LETTER(pl->name[0]);


    /*
     * Control sensitivity.
     */
    str = XGetDefault(pl->disp, "xpilot", "power");
    if (str)
	pl->power = atod(str);
    str = XGetDefault(pl->disp, "xpilot", "turnSpeed");
    if (str)
	pl->turnspeed = atod(str);
    str = XGetDefault(pl->disp, "xpilot", "turnResistance");
    if (str)
	pl->turnresistance = atod(str);

    str = XGetDefault(pl->disp, "xpilot", "altPower");
    if (str)
	pl->power_s = atod(str);
    str = XGetDefault(pl->disp, "xpilot", "altTurnSpeed");
    if (str)
	pl->turnspeed_s = atod(str);
    str = XGetDefault(pl->disp, "xpilot", "altTurnResistance");
    if (str)
	pl->turnresistance_s = atod(str);

    /*
     * Misc. data, fuel limits on HUD.
     */
    if (pl->team == TEAM_NOT_SET) {
	str = XGetDefault(pl->disp, "xpilot", "team");
	if (str)
	    pl->team = atoi(str);
    }
    str = XGetDefault(pl->disp, "xpilot", "fuelNotify");
    if (str)
	pl->fuel.l3 = atod(str);
    str = XGetDefault(pl->disp, "xpilot", "fuelWarning");
    if (str)
	pl->fuel.l2 = atod(str);
    str = XGetDefault(pl->disp, "xpilot", "fuelCritical");
    if (str)
	pl->fuel.l1 = atod(str);

    /*
     * Visual appearance of objects on screen.
     */
    str = XGetDefault(pl->disp, "xpilot", "mineDraw");
    if (str) {
	pl->mine_draw = strdup(str);
    } else {
	pl->mine_draw = NULL;
    }

    /*
     * Instruments.
     */

    /* HUD */
    str = XGetDefault(pl->disp, "xpilot", "showHUD");
    if (str) {
	if (ON(str)) {
	    SET_BIT(pl->instruments, SHOW_HUD_INSTRUMENTS);
	} else {
	    CLR_BIT(pl->instruments, SHOW_HUD_INSTRUMENTS);
	}
    }
    str = XGetDefault(pl->disp, "xpilot", "verticalHUDLine");
    if (str) {
	if (ON(str)) {
	    SET_BIT(pl->instruments, SHOW_HUD_VERTICAL);
	} else {
	    CLR_BIT(pl->instruments, SHOW_HUD_VERTICAL);
	}
    }
    str = XGetDefault(pl->disp, "xpilot", "horizontalHUDLine");
    if (str) {
	if (ON(str)) {
	    SET_BIT(pl->instruments, SHOW_HUD_HORIZONTAL);
	} else {
	    CLR_BIT(pl->instruments, SHOW_HUD_HORIZONTAL);
	}
    }
    str = XGetDefault(pl->disp, "xpilot", "speedFactHUD");
    pl->hud_move_fact = str?atod(str):0.0;
    str = XGetDefault(pl->disp, "xpilot", "speedFactPTR");
    pl->ptr_move_fact = str?atod(str):0.0;
    str = XGetDefault(pl->disp, "xpilot", "BackgroundPointDist");
    pl->map_point_distance = str ? atoi(str) : 8;


    /* FUEL */
    str = XGetDefault(pl->disp, "xpilot", "fuelMeter");
    if (str) {
	if (ON(str)) {
	    SET_BIT(pl->instruments, SHOW_FUEL_METER);
	} else {
	    CLR_BIT(pl->instruments, SHOW_FUEL_METER);
	}
    }
    str = XGetDefault(pl->disp, "xpilot", "fuelGauge");
    if (str) {
	if (ON(str)) {
	    SET_BIT(pl->instruments, SHOW_FUEL_GAUGE);
	} else {
	    CLR_BIT(pl->instruments, SHOW_FUEL_GAUGE);
	}
    }

    /* Misc. meters. */
    str = XGetDefault(pl->disp, "xpilot", "turnSpeedMeter");
    if (str) {
	if (ON(str)) {
	    SET_BIT(pl->instruments, SHOW_TURNSPEED_METER);
	} else {
	    CLR_BIT(pl->instruments, SHOW_TURNSPEED_METER);
	}
    }
    str = XGetDefault(pl->disp, "xpilot", "powerMeter");
    if (str) {
	if (ON(str)) {
	    SET_BIT(pl->instruments, SHOW_POWER_METER);
	} else {
	    CLR_BIT(pl->instruments, SHOW_POWER_METER);
	}
    }
    str = XGetDefault(pl->disp, "xpilot", "packetSizeMeter");
    if (str) {
	if (ON(str)) {
	    SET_BIT(pl->instruments, SHOW_PACKET_SIZE_METER);
	} else {
	    CLR_BIT(pl->instruments, SHOW_PACKET_SIZE_METER);
	}
    }
    str = XGetDefault(pl->disp, "xpilot", "packetDrawMeter");
    if (str) {
	if (ON(str)) {
	    SET_BIT(pl->instruments, SHOW_PACKET_DRAW_METER);
	} else {
	    CLR_BIT(pl->instruments, SHOW_PACKET_DRAW_METER);
	}
    }
    str = XGetDefault(pl->disp, "xpilot", "packetLossMeter");
    if (str) {
	if (ON(str)) {
	    SET_BIT(pl->instruments, SHOW_PACKET_LOSS_METER);
	} else {
	    CLR_BIT(pl->instruments, SHOW_PACKET_LOSS_METER);
	}
    }
    str = XGetDefault(pl->disp, "xpilot", "packetDropMeter");
    if (str) {
	if (ON(str)) {
	    SET_BIT(pl->instruments, SHOW_PACKET_DROP_METER);
	} else {
	    CLR_BIT(pl->instruments, SHOW_PACKET_DROP_METER);
	}
    }

    /* Radar type */
    str = XGetDefault(pl->disp, "xpilot", "slidingRadar");
    if (str) {
	if (ON(str)) {
	    SET_BIT(pl->instruments, SHOW_SLIDING_RADAR);
	} else {
	    CLR_BIT(pl->instruments, SHOW_SLIDING_RADAR);
	}
    }

    /* Fonts */
    if (str = XGetDefault(pl->disp, "xpilot", "gameFont"))
	strcpy(pl->gameFontName, str);
    else
	strcpy(pl->gameFontName, GAME_FONT);

    if (str = XGetDefault(pl->disp, "xpilot", "messageFont"))
	strcpy(pl->messageFontName, str);
    else
	strcpy(pl->messageFontName, MESSAGE_FONT);

    if (str = XGetDefault(pl->disp, "xpilot", "scoreListFont"))
	strcpy(pl->scoreListFontName, str);
    else
	strcpy(pl->scoreListFontName, SCORE_LIST_FONT);

    if (str = XGetDefault(pl->disp, "xpilot", "buttonFont"))
	strcpy(pl->buttonFontName, str);
    else
	strcpy(pl->buttonFontName, BUTTON_FONT);

    if (str = XGetDefault(pl->disp, "xpilot", "textFont"))
	strcpy(pl->textFontName, str);
    else
	strcpy(pl->textFontName, TEXT_FONT);

    /* Key bindings */
    for (i = 0; i < NELEM(keyResources); i++)
	if (str = XGetDefault(pl->disp, "xpilot", keyResources[i].resource)) {
	    KeySym ks;
	    int j;

	    if ((ks = XStringToKeysym(str)) == NoSymbol) {
		printf("%s is not a valid keysym.\n", str);
		continue;
	    }

	    for (j = 0; j < MAX_KEY_DEFS; j++)
		if (!pl->keyDefs[j].keysym
		    || pl->keyDefs[j].key == keyResources[i].key) {
		    pl->keyDefs[j].keysym = ks;
		    pl->keyDefs[j].key = keyResources[i].key;
		    break;
		}

	    if (j >= MAX_KEY_DEFS) {
		printf("Too may key definitions.  Only %d allowed.\n",
		       MAX_KEY_DEFS);
		i = NELEM(keyResources);
		break;
	    }
	}
}
