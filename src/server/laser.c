/* $Id: laser.c,v 1.1 2001/05/18 13:52:15 bertg Exp $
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
#include <errno.h>
#include <math.h>
#include <limits.h>

#ifdef _WINDOWS
# include "NT/winServer.h"
#endif

#define SERVER
#include "version.h"
#include "config.h"
#include "const.h"
#include "list.h"
#include "global.h"
#include "proto.h"
#include "map.h"
#include "score.h"
#include "saudio.h"
#include "error.h"
#include "portability.h"
#include "objpos.h"
#include "asteroid.h"


void Laser_pulse_collision(void)
{
    typedef struct victim {
	int			ind;	/* player index */
	position		pos;
	DFLOAT			prev_dist;
    } victim_t;

    int				ind, i, j, p, max, hits, sc = 0,
				max_victims = 0,
				num_victims = 0,
				objnum = -1;
    victim_t			*victims = NULL;
    DFLOAT			x, y, x1, x2, y1, y2, dx, dy, dist;
    player			*pl, *vic;
    pulse_t			*pulse;
    object			*obj = NULL, *ast = NULL;
    list_t			obj_list = NULL;
    list_t			ast_list;
    list_iter_t			iter;
    char			msg[MSG_LEN];

    for (p = 0; p < NumPulses; p++) {
	pulse = Pulses[p];
	if (pulse->id != -1) {
	    ind = GetInd[pulse->id];
	    pl = Players[ind];
	} else {
	    ind = -1;
	    pl = NULL;
	}
	if (--pulse->life < 0) {
	    free(Pulses[p]);
	    if (--NumPulses > p) {
		Pulses[p] = Pulses[NumPulses];
		p--;
	    }
	    if (pl)
		pl->num_pulses--;
	    continue;
	}
	if (pulse->len < PULSE_LENGTH) {
	    pulse->len = 0;
	    continue;
	}
	if (obj == NULL) {
	    if (NumObjs >= MAX_TOTAL_SHOTS) {
		pulse->len = 0;
		continue;
	    }
	    objnum = NumObjs++;
	    obj = Obj[objnum];
	}

	pulse->pos.x += tcos(pulse->dir) * PULSE_SPEED;
	pulse->pos.y += tsin(pulse->dir) * PULSE_SPEED;
	if (BIT(World.rules->mode, WRAP_PLAY)) {
	    if (pulse->pos.x < 0) {
		pulse->pos.x += World.width;
	    }
	    else if (pulse->pos.x >= World.width) {
		pulse->pos.x -= World.width;
	    }
	    if (pulse->pos.y < 0) {
		pulse->pos.y += World.height;
	    }
	    else if (pulse->pos.y >= World.height) {
		pulse->pos.y -= World.height;
	    }
	    x1 = pulse->pos.x;
	    y1 = pulse->pos.y;
	    x2 = x1 + tcos(pulse->dir) * pulse->len;
	    y2 = y1 + tsin(pulse->dir) * pulse->len;
	} else {
	    x1 = pulse->pos.x;
	    y1 = pulse->pos.y;
	    if (x1 < 0 || x1 >= World.width
		|| y1 < 0 || y1 >= World.height) {
		pulse->len = 0;
		continue;
	    }
	    x2 = x1 + tcos(pulse->dir) * pulse->len;
	    if (x2 < 0) {
		pulse->len = (int)(pulse->len * (0 - x1) / (x2 - x1));
		x2 = x1 + tcos(pulse->dir) * pulse->len;
	    }
	    if (x2 >= World.width) {
		pulse->len = (int)(pulse->len * (World.width - 1 - x1)
		    / (x2 - x1));
		x2 = x1 + tcos(pulse->dir) * pulse->len;
	    }
	    y2 = y1 + tsin(pulse->dir) * pulse->len;
	    if (y2 < 0) {
		pulse->len = (int)(pulse->len * (0 - y1) / (y2 - y1));
		x2 = x1 + tcos(pulse->dir) * pulse->len;
		y2 = y1 + tsin(pulse->dir) * pulse->len;
	    }
	    if (y2 > World.height) {
		pulse->len = (int)(pulse->len * (World.height - 1 - y1)
		    / (y2 - y1));
		x2 = x1 + tcos(pulse->dir) * pulse->len;
		y2 = y1 + tsin(pulse->dir) * pulse->len;
	    }
	    if (pulse->len <= 0) {
		pulse->len = 0;
		continue;
	    }
	}

	if (round_delay == 0) {
	    num_victims = 0;
	    for (i = 0; i < NumPlayers; i++) {
		vic = Players[i];
		if (BIT(vic->status, PLAYING|GAME_OVER|KILLED|PAUSE)
		    != PLAYING) {
		    continue;
		}
		if (BIT(vic->used, HAS_PHASING_DEVICE)) {
		    continue;
		}
		if (vic->id == pulse->id
		    && selfImmunity) {
		    continue;
		}
		if (selfImmunity &&
		    IS_TANK_PTR(vic) &&
		    vic->lock.pl_id == pulse->id) {
		    continue;
		}
		if (BIT(World.rules->mode, TEAM_PLAY)
		    && teamImmunity
		    && vic->team == pulse->team
		    && vic->id != pulse->id) {
		    continue;
		}
		if (vic->id == pulse->id && !pulse->refl) {
		    continue;
		}
		if (Wrap_length(vic->pos.x - x1, vic->pos.y - y1)
		    > pulse->len + SHIP_SZ) {
		    continue;
		}
		if (max_victims == 0) {
		    size_t victim_bufsize = NumPlayers * sizeof(victim_t);
		    victims = (victim_t *) malloc(victim_bufsize);
		    if (victims == NULL) {
			break;
		    }
		    max_victims = NumPlayers;
		}
		victims[num_victims].ind = i;
		victims[num_victims].pos.x = vic->pos.x;
		victims[num_victims].pos.y = vic->pos.y;
		victims[num_victims].prev_dist = 1e10;
		num_victims++;
	    }
	}

	dx = x2 - x1;
	dy = y2 - y1;
	dx = WRAP_DX(dx);
	dy = WRAP_DY(dy);
	max = (int)MAX(ABS(dx), ABS(dy));
	if (max == 0) {
	    continue;
	}

	ast_list = Asteroid_get_list();
	if (ast_list != NULL) {
	    if (obj_list != NULL) {
		List_clear(obj_list);
	    }
	    else {
		obj_list = List_new();
	    }
	    if (obj_list != NULL) {
		/* fill list with interesting objects
		 * which are close to our pulse. */
		DFLOAT midx = x1 + (dx * 0.5);
		DFLOAT midy = y1 + (dy * 0.5);
		DFLOAT adx, ady;
		int range;
		for (iter = List_begin(ast_list);
		     iter != List_end(ast_list);
		     LI_FORWARD(iter))
		{
		    ast = LI_DATA(iter);
		    adx = midx - ast->pos.x;
		    ady = midy - ast->pos.y;
		    adx = WRAP_DX(adx);
		    ady = WRAP_DX(ady);
		    range = ast->pl_radius + pulse->len / 2;
		    if (sqr(adx) + sqr(ady) < sqr(range)) {
			List_push_back(obj_list, ast);
		    }
		}
	    }
	}

	obj->type = OBJ_PULSE;
	obj->life = 1;
	obj->id = pulse->id;
	obj->team = pulse->team;
	obj->count = 0;
	if (pulse->id == -1)
	    obj->status = FROMCANNON;
	Object_position_init_pixels(obj, x1, y1);

	for (i = hits = 0; i <= max; i += PULSE_SAMPLE_DISTANCE) {
	    x = x1 + (i * dx) / max;
	    y = y1 + (i * dy) / max;
	    obj->vel.x = (x - CLICK_TO_FLOAT(obj->pos.cx));
	    obj->vel.y = (y - CLICK_TO_FLOAT(obj->pos.cy));
	    /* changed from = x - obj->pos.x to make lasers disappear
	       less frequently when wrapping. There's still a small
	       chance of it happening though. */
	    Move_object(objnum);
	    if (obj->life == 0) {
		break;
	    }
	    if (BIT(World.rules->mode, WRAP_PLAY)) {
		if (x < 0) {
		    x += World.width;
		    x1 += World.width;
		}
		else if (x >= World.width) {
		    x -= World.width;
		    x1 -= World.width;
		}
		if (y < 0) {
		    y += World.height;
		    y1 += World.height;
		}
		else if (y >= World.height) {
		    y -= World.height;
		    y1 -= World.height;
		}
	    }

	    /* check for collision with objects. */
	    if (obj_list != NULL) {
		for (iter = List_begin(ast_list);
		     iter != List_end(ast_list);
		     LI_FORWARD(iter))
		{
		    DFLOAT adx, ady;
		    ast = LI_DATA(iter);
		    adx = x - ast->pos.x;
		    ady = y - ast->pos.y;
		    adx = WRAP_DX(adx);
		    ady = WRAP_DX(ady);
		    if (sqr(adx) + sqr(ady) <= sqr(ast->pl_radius)) {
			obj->life = 0;
			ast->life -= ASTEROID_HIT(WIRE_PTR(ast)->size);
			if (ast->life < 0)
			    ast->life = 0;
			if (ast->life == 0
			    && ind != -1
			    && asteroidScoring) {
			    sc = (int)Rate(Players[ind]->score, ASTEROID_SCORE);
			    SCORE(ind, sc,
				  OBJ_X_IN_BLOCKS(ast), OBJ_Y_IN_BLOCKS(ast),
				  "");
			}
			break;
		    }
		}
	    }

	    if (obj->life == 0) {
		continue;
	    }

	    if (round_delay > 0) {
		/* don't check collision with players */
		continue;
	    }

	    for (j = 0; j < num_victims; j++) {
		dist = Wrap_length(x - victims[j].pos.x,
				   y - victims[j].pos.y);
		if (dist <= SHIP_SZ) {
		    vic = Players[victims[j].ind];
		    vic->forceVisible++;
		    if (BIT(vic->have, HAS_MIRROR)
			&& (rfrac() * (2 * vic->item[ITEM_MIRROR])) >= 1) {
			pulse->pos.x = x - tcos(pulse->dir) * 0.5
					    * PULSE_SAMPLE_DISTANCE;
			pulse->pos.y = y - tsin(pulse->dir) * 0.5
					    * PULSE_SAMPLE_DISTANCE;
			pulse->dir = (int)Wrap_findDir(vic->pos.x - pulse->pos.x,
						  vic->pos.y - pulse->pos.y)
				     * 2 - RES / 2 - pulse->dir;
			pulse->dir = MOD2(pulse->dir, RES);
			pulse->life += vic->item[ITEM_MIRROR];
			pulse->len = PULSE_LENGTH;
			pulse->refl = true;
			continue;
		    }
		    hits++;
		    sound_play_sensors(vic->pos.x, vic->pos.y,
				       PLAYER_EAT_LASER_SOUND);
		    if (BIT(vic->used, (HAS_SHIELD|HAS_EMERGENCY_SHIELD))
			== (HAS_SHIELD|HAS_EMERGENCY_SHIELD))
			continue;
		    if (!BIT(obj->type, KILLING_SHOTS))
			continue;
		    if (BIT(pulse->mods.laser, STUN)
			|| (laserIsStunGun == true
			    && allowLaserModifiers == false)) {
			if (BIT(vic->used, HAS_SHIELD|HAS_LASER|HAS_SHOT)
			    || BIT(vic->status, THRUSTING)) {
			    if (pl) {
				sprintf(msg,
				    "%s got paralysed by %s's stun laser.",
				    vic->name, pl->name);
				if (vic->id == pl->id)
				    strcat(msg, " How strange!");
			    } else {
				sprintf(msg,
				    "%s got paralysed by a stun laser.",
				    vic->name);
			    }
			    Set_message(msg);
			    CLR_BIT(vic->used,
				    HAS_SHIELD|HAS_LASER|OBJ_SHOT);
			    CLR_BIT(vic->status, THRUSTING);
			    vic->stunned += 5;
			}
		    } else if (BIT(pulse->mods.laser, BLIND)) {
			vic->damaged += (FPS + 6);
			vic->forceVisible += (FPS + 6);
			if (pl)
			    Record_shove(vic, pl, frame_loops + FPS + 6);
		    } else {
			Add_fuel(&(vic->fuel), (long)ED_LASER_HIT);
			if (!BIT(vic->used, HAS_SHIELD)
			    && !BIT(vic->have, HAS_ARMOR)) {
			    SET_BIT(vic->status, KILLED);
			    if (pl) {
				sprintf(msg,
				    "%s got roasted alive by %s's laser.",
				    vic->name, pl->name);
				if (vic->id == pl->id) {
				    SCORE(victims[j].ind, PTS_PR_PL_SHOT,
					  OBJ_X_IN_BLOCKS(vic),
					  OBJ_Y_IN_BLOCKS(vic),
					  vic->name);
				    strcat(msg, " How strange!");
				} else {
				    sc = (int)floor(Rate(pl->score,
							 vic->score)
					 * laserKillScoreMult);
				    Score_players(ind, sc, vic->name,
						  victims[j].ind, -sc,
						  pl->name);
				}
			    } else {
				sc = Rate(CANNON_SCORE, vic->score) / 4;
				SCORE(victims[j].ind, -sc,
				      OBJ_X_IN_BLOCKS(vic),
				      OBJ_Y_IN_BLOCKS(vic),
				      "Cannon");
				sprintf(msg,
				    "%s got roasted alive by cannonfire.",
				    vic->name);
			    }
			    sound_play_sensors(vic->pos.x, vic->pos.y,
					       PLAYER_ROASTED_SOUND);
			    Set_message(msg);
			    if (pl && pl->id != vic->id) {
				pl->kills++;
				Robot_war(victims[j].ind, ind);
			    }
			}
			if (!BIT(vic->used, HAS_SHIELD)
			    && BIT(vic->have, HAS_ARMOR)) {
			    Player_hit_armor(victims[j].ind);
			}

		    }
		}
		else if (dist >= victims[j].prev_dist) {
		    victims[j] = victims[--num_victims];
		    j--;
		} else {
		    victims[j].prev_dist = dist;
		}
	    }
	    if (hits > 0) {
		break;
	    }
	}
	if (i < max) {
	    pulse->len = (pulse->len * i) / max;
	}
    }
    if (max_victims > 0 && victims != NULL) {
	free(victims);
    }
    if (objnum >= 0 && obj != NULL) {
	obj->type = OBJ_DEBRIS;
	obj->life = 0;
    }
    if (obj_list != NULL) {
	List_delete(obj_list);
    }
}

