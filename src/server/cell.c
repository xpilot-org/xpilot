/* $Id: cell.c,v 1.2 2001/05/21 07:58:24 bertg Exp $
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
#include <math.h>
#include <limits.h>
#include <assert.h>

#ifdef _WINDOWS
# include "NT/winServer.h"
#endif

#define SERVER
#include "version.h"
#include "config.h"
#include "const.h"
#include "global.h"
#include "proto.h"
#include "error.h"
#include "object.h"


static cell_node **Cells;


void Free_cells(void)
{
    if (Cells) {
	free(Cells);
	Cells = NULL;
    }
}


void Alloc_cells(void)
{
    unsigned		size;
    cell_node		*cell_ptr;
    int			x, y;

    Free_cells();

    size = sizeof(cell_node *) * World.x;
    size += sizeof(cell_node) * World.x * World.y;
    if (!(Cells = (cell_node **) malloc(size))) {
	error("No Cell mem");
	End_game();
    }
    cell_ptr = (cell_node *) &Cells[World.x];
    for (x = 0; x < World.x; x++) {
	Cells[x] = cell_ptr;
	for (y = 0; y < World.y; y++) {
	    cell_ptr->next = cell_ptr;
	    cell_ptr->prev = cell_ptr;
	    cell_ptr->obj = NULL;
	    cell_ptr->head = cell_ptr;
	    cell_ptr++;
	}
    }
}


void Cell_init_object(object *obj)
{
    obj->cell.next = &(obj->cell);
    obj->cell.prev = &(obj->cell);
    obj->cell.obj = obj;
    obj->cell.head = NULL;
}


void Cell_add_object_debug(object *obj, const char *file, int line)
{
    int			bx, by;
    cell_node		*obj_node_ptr, *cell_node_ptr;
    cell_node		*prev, *next;

    if (obj->cell.obj != obj) {
	printf("%s:%d: obj cell obj != obj\n", file, line);
	abort();
    }

    bx = obj->pos.bx;
    by = obj->pos.by;
    if (bx < 0 || bx >= World.x || by < 0 || by >= World.y) {
	return;
    }

    obj_node_ptr = &(obj->cell);
    next = obj_node_ptr->next;
    prev = obj_node_ptr->prev;
    next->prev = prev;
    prev->next = next;
    cell_node_ptr = &Cells[bx][by];
    obj_node_ptr->next = cell_node_ptr->next;
    obj_node_ptr->prev = cell_node_ptr;
    cell_node_ptr->next->prev = obj_node_ptr;
    cell_node_ptr->next = obj_node_ptr;
    obj_node_ptr->head = cell_node_ptr;
}


void Cell_remove_object_debug(object *obj, const char *file, int line)
{
    cell_node		*obj_node_ptr;
    cell_node		*next, *prev;

    if (obj == NULL) {
	printf("%s:%d: obj == NULL\n", file, line);
	abort();
    }
    if (obj->cell.obj != obj) {
	printf("%s:%d: obj cell obj != obj\n", file, line);
	abort();
    }

    obj_node_ptr = &(obj->cell);
    next = obj_node_ptr->next;
    prev = obj_node_ptr->prev;

    if (next->prev != obj_node_ptr) {
	printf("%s:%d: obj next prev != obj node\n", file, line);
	abort();
    }
    if (prev->next != obj_node_ptr) {
	printf("%s:%d: obj prev next != obj node\n", file, line);
	abort();
    }

    next->prev = prev;
    prev->next = next;

    obj_node_ptr->next = obj_node_ptr;
    obj_node_ptr->prev = obj_node_ptr;

    obj_node_ptr->head = NULL;
}


void Cell_get_objects(int x, int y, int r, object ***list, int *count)
{
    static object	*ObjectList[MAX_TOTAL_SHOTS + 1];
    int			minx, maxx, miny, maxy,
			xr, yr, xw, yw;
    register object	**object_store;
    cell_node		*cell_node_ptr, *next;

    if (BIT(World.rules->mode, WRAP_PLAY)) {
	if (2*r > World.x) {
	    r = World.x / 2;
	}
	if (2*r > World.y) {
	    r = World.y / 2;
	}
    }
    else {
	if (r > World.x) {
	    r = World.x;
	}
	if (r > World.y) {
	    r = World.y;
	}
    }
    minx = x - r;
    maxx = x + r;
    miny = y - r;
    maxy = y + r;
    if (BIT(World.rules->mode, WRAP_PLAY)) {
	if (minx < 0) {
	    minx += World.x;
	    maxx += World.x;
	}
	if (miny < 0) {
	    miny += World.y;
	    maxy += World.y;
	}
    }
    else {
	if (minx < 0) {
	    minx = 0;
	}
	if (miny < 0) {
	    miny = 0;
	}
	if (maxx >= World.x) {
	    maxx = World.x - 1;
	}
	if (maxy >= World.y) {
	    maxy = World.y - 1;
	}
    }

    object_store = ObjectList;
    for (xr = xw = minx; xr <= maxx; xr++, xw++) {
	if (xw >= World.x) {
	    xw -= World.x;
	}
	for (yr = yw = miny; yr <= maxy; yr++, yw++) {
	    if (yw >= World.y) {
		yw -= World.y;
	    }
	    cell_node_ptr = &Cells[xw][yw];
	    assert(cell_node_ptr->obj == NULL);
	    assert(cell_node_ptr->head == cell_node_ptr);
	    next = cell_node_ptr->next;
	    while (next != cell_node_ptr) {
		assert(next->obj != NULL);
		assert(next->head == cell_node_ptr);
		*object_store++ = next->obj;
		next = next->next;
	    }
	}
    }
    *object_store = NULL;
    *list = &ObjectList[0];
    if (count != NULL) {
	*count = (object_store - ObjectList);
    }
}


