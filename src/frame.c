/* $Id: frame.c,v 3.2 1993/05/29 01:42:48 bjoerns Exp $
 *
 *	This file is part of the XPilot project, written by
 *
 *	    Bjørn Stabell (bjoerns@staff.cs.uit.no)
 *	    Ken Ronny Schouten (kenrsc@stud.cs.uit.no)
 *
 *	Copylefts are explained in the LICENSE file.
 */

#include <unistd.h>
#include <sys/types.h>
#include <sys/param.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "global.h"
#include "version.h"
#include "bit.h"
#include "netserver.h"

#ifndef	lint
static char sourceid[] =
    "@(#)$Id: frame.c,v 3.2 1993/05/29 01:42:48 bjoerns Exp $";
#endif

#define BLOCK_FULL	((FULL + (BLOCK_SZ - 1)) / BLOCK_SZ)
#define BLOCK_CENTER	((CENTER + (BLOCK_SZ - 1)) / BLOCK_SZ)

/*
 * Structure with player position info measured in blocks instead of pixels.
 * Used for map state info updating.
 */
typedef struct {
    ipos		world;
    ipos		realWorld;
    int			wrappedWorld;
} block_visibility_t;


long			loops = 0;


static int inview(player *pl, float x, float y)
{
    if (x > pl->world.x
	&& x < pl->world.x + FULL
	&& y > pl->world.y
	&& y < pl->world.y + FULL) {
	return 1;
    }
    if (!pl->wrappedWorld) {
	return 0;
    }
    if ((pl->wrappedWorld & 1) && x > FULL) {
	x -= World.x * BLOCK_SZ;
    }
    if ((pl->wrappedWorld & 2) && y > FULL) {
	y -= World.y * BLOCK_SZ;
    }
    return (x > pl->realWorld.x
	&& x < pl->realWorld.x + FULL
	&& y > pl->realWorld.y
	&& y < pl->realWorld.y + FULL);
}

static int block_inview(block_visibility_t *pl, int x, int y)
{
    if (x >= pl->world.x
	&& x <= pl->world.x + BLOCK_FULL
	&& y >= pl->world.y
	&& y <= pl->world.y + BLOCK_FULL) {
	return 1;
    }
    if (!pl->wrappedWorld) {
	return 0;
    }
    if ((pl->wrappedWorld & 1) && x > BLOCK_FULL) {
	x -= World.x;
    }
    if ((pl->wrappedWorld & 2) && y > BLOCK_FULL) {
	y -= World.y;
    }
    return (x >= pl->realWorld.x
	&& x <= pl->realWorld.x + BLOCK_FULL
	&& y >= pl->realWorld.y
	&& y <= pl->realWorld.y + BLOCK_FULL);
}

static void Frame_status(int conn, int ind)
{
    player		*pl = Players[ind];
    int			lock_ind,
			lock_id = -1,
			lock_dist = 0,
			lock_dir = 0;

    if (pl->lock.tagged == LOCK_PLAYER) {
	lock_id = pl->lock.pl_id;
	lock_ind = GetInd[lock_id];
	if ((!BIT(World.rules->mode, LIMITED_VISIBILITY)
	    || pl->lock.distance <= pl->sensor_range)
#ifndef SHOW_CLOAKERS_RANGE
	    && (pl->visibility[lock_ind].canSee
		|| TEAM(ind, lock_ind))
#endif
	    && pl->lock.distance != 0) {
	    lock_dir = Wrap_findDir(Players[lock_ind]->pos.x - pl->pos.x,
				    Players[lock_ind]->pos.y - pl->pos.y);

	    /* Don't send direction and distance if we are in 'blind' mode */
	    if (!playersOnRadar && !inview(pl,
					   Players[lock_ind]->pos.x,
					   Players[lock_ind]->pos.y))
		lock_dist = 0.0;
	    else
		lock_dist = pl->lock.distance;
	}
    }

    Send_self(conn,
	(int) (pl->pos.x + 0.5),
	(int) (pl->pos.y + 0.5),
	(int) pl->vel.x,
	(int) pl->vel.y,
	pl->dir,
	pl->power,
	pl->turnspeed,
	pl->turnresistance,
	lock_id,
	lock_dist,
	lock_dir,
	pl->check,
	pl->cloaks,
	pl->sensors,
	pl->mines,
	pl->missiles,
	pl->ecms,
	pl->transporters,
	pl->extra_shots,
	pl->rear_shots,
	pl->after_burners,
	pl->fuel.num_tanks,
	pl->fuel.current,
	pl->fuel.sum,
	pl->fuel.max);

    if (BIT(pl->status, SELF_DESTRUCT) && pl->count > 0) {
	Send_destruct(conn, pl->count);
    }
    if (Shutdown != -1) {
	Send_shutdown(conn, Shutdown, ShutdownDelay);
    }
}

static void Frame_map(int conn, int ind)
{
    player		*pl = Players[ind];
    int			i,
			x,
			y;
    block_visibility_t	bv;

    x = pl->pos.x / BLOCK_SZ;
    y = pl->pos.y / BLOCK_SZ;
    bv.world.x = x - BLOCK_CENTER;
    bv.world.y = y - BLOCK_CENTER;
    bv.wrappedWorld = 0;
    if (BIT(World.rules->mode, WRAP_PLAY)) {
	bv.realWorld = bv.world;
	if (bv.world.x < 0) {
	    bv.wrappedWorld |= 1;
	    bv.world.x += World.x;
	} else if (bv.world.x + BLOCK_FULL >= World.x) {
	    bv.realWorld.x -= World.x;
	    bv.wrappedWorld |= 1;
	}
	if (bv.world.y < 0) {
	    bv.wrappedWorld |= 2;
	    bv.world.y += World.y;
	} else if (bv.world.y + BLOCK_FULL >= World.y) {
	    bv.realWorld.y -= World.y;
	    bv.wrappedWorld |= 2;
	}
    }

    for (i = 0; i < World.NumFuels; i++) {
	if (block_inview(&bv,
			 World.fuel[i].pos.x / BLOCK_SZ,
			 World.fuel[i].pos.y / BLOCK_SZ)) {
	    Send_fuel(conn, i, (int) World.fuel[i].fuel);
	}
    }

    for (i = 0; i < World.NumCannons; i++) {
	if (block_inview(&bv,
			 World.cannon[i].pos.x,
			 World.cannon[i].pos.y)) {
	    Send_cannon(conn, i, World.cannon[i].dead_time);
	    if (World.cannon[i].dead_time <= 0) {
		World.cannon[i].active = 1;
	    }
	}
    }

    for (i = 0; i < World.NumTargets; i++) {
	if (block_inview(&bv,
			 World.targets[i].pos.x,
			 World.targets[i].pos.y)) {
	    Send_target(conn, i, World.targets[i].dead_time,
			World.targets[i].damage);
	}
    }
}

static void Frame_shots(int conn, int ind)
{
    player		*pl = Players[ind];
    int			i, color, x, y;
    object		*shot;

    for (i = 0; i < NumObjs; i++) {
	shot = Obj[i];
	if (!inview(pl, shot->pos.x, shot->pos.y)) {
	    continue;
	}
	x = (int) (shot->pos.x + 0.5);
	y = (int) (shot->pos.y + 0.5);
	if (BIT(shot->type, OBJ_SPARK|OBJ_DEBRIS|OBJ_SHOT)
	    && shot->id != -1
	    && shot->id != pl->id
	    && TEAM(ind, GetInd[shot->id])) {
	    color = BLUE;
	} else {
	    if ((color = shot->color) == BLACK) {
		color = WHITE;
	    }
	}
	switch (shot->type) {
	case OBJ_SPARK:
	case OBJ_DEBRIS:
	case OBJ_CANNON_DEBRIS:
	    Send_debris(conn, x, y, color);
	    break;
	case OBJ_SHOT:
	case OBJ_CANNON_SHOT:
	    Send_shot(conn, x, y, color);
	    break;
	case OBJ_TORPEDO:
	case OBJ_NUKE:
	case OBJ_SMART_SHOT:
	case OBJ_HEAT_SHOT:
	    Send_smart(conn, x, y, shot->dir);
	    break;
	case OBJ_BALL:
	    Send_ball(conn, x, y, shot->id);
	    break;
	case OBJ_MINE:
	    Send_mine(conn, x, y);
	    break;
	case OBJ_BALL_PACK:
	    Send_item(conn, x, y, 'B');
	    break;
	case OBJ_WIDEANGLE_SHOT:
	    Send_item(conn, x, y, 'W');
	    break;
	case OBJ_AFTER_BURNER:
	    Send_item(conn, x, y, 'A');
	    break;
	case OBJ_REAR_SHOT:
	    Send_item(conn, x, y, 'R');
	    break;
	case OBJ_SMART_SHOT_PACK:
	    Send_item(conn, x, y, 'S');
	    break;
	case OBJ_ENERGY_PACK:
	    Send_item(conn, x, y, 'F');
	    break;
	case OBJ_MINE_PACK:
	    Send_item(conn, x, y, 'M');
	    break;
	case OBJ_SENSOR_PACK:
	    Send_item(conn, x, y, 'I');
	    break;
	case OBJ_ECM:
	    Send_item(conn, x, y, 'E');
	    break;
	case OBJ_TANK:
	    Send_item(conn, x, y, 'T');
	    break;
	case OBJ_CLOAKING_DEVICE:
	    Send_item(conn, x, y, 'C');
	    break;
	case OBJ_TRANSPORTER:
	    Send_item(conn, x, y, 't');
	    break;
	default:
	    error("Frame_shots: Shot type %d not defined.", shot->type);
	    break;
	}
    }
}

static void Frame_ships(int conn, int ind)
{
    player		*pl = Players[ind],
			*pl_i;
    int			i, flag;

    for (i = 0; i < NumPlayers; i++) {
	pl_i = Players[i];
	if (!BIT(pl_i->status, PLAYING|PAUSE)) {
	    continue;
	}
	if (BIT(pl_i->status, GAME_OVER)) {
	    continue;
	}
	if (!inview(pl, pl_i->pos.x, pl_i->pos.y)) {
	    continue;
	}
	if (BIT(pl_i->status, PAUSE)) {
	    Send_paused(conn,
		(int) (pl_i->pos.x + 0.5),
		(int) (pl_i->pos.y + 0.5),
		pl_i->count);
	    continue;
	}
	if (pl_i->ecmInfo.size > 0) {
	    Send_ecm(conn,
		(int) (pl_i->ecmInfo.pos.x + 0.5),
		(int) (pl_i->ecmInfo.pos.y + 0.5),
		pl_i->ecmInfo.size);
	}
	if (pl_i->transInfo.count) {
	    player *pl = Players[GetInd[pl_i->transInfo.pl_id]];
	    Send_trans(conn, (int) (pl->pos.x + 0.5), (int) (pl->pos.y + 0.5),
		       (int) (pl_i->pos.x + 0.5), (int) (pl_i->pos.y + 0.5));
	}

	/* Don't transmit inforation is fighter is invisible */
	if (!pl->visibility[i].canSee
	    && i != ind
	    && !TEAM(i, ind)) {
	    continue;
	}

	/* Transmit ship information */
	Send_ship(conn,
	    (int) (pl_i->pos.x + 0.5),
	    (int) (pl_i->pos.y + 0.5),
	    pl_i->id,
	    pl_i->dir,
	    BIT(pl_i->used, OBJ_SHIELD) != 0,
	    BIT(pl_i->used, OBJ_CLOAKING_DEVICE) != 0
	);
	if (BIT(pl_i->used, OBJ_REFUEL)) {
	    if (inview(pl, World.fuel[pl_i->fs].pos.x,
			   World.fuel[pl_i->fs].pos.y)) {
		Send_refuel(conn,
		    (int) (World.fuel[pl_i->fs].pos.x + 0.5),
		    (int) (World.fuel[pl_i->fs].pos.y + 0.5),
		    (int) (pl_i->pos.x + 0.5),
		    (int) (pl_i->pos.y + 0.5));
	    }
	}
	if (pl_i->ball != NULL
	    /* && BIT(pl_i->used, OBJ_CONNECTOR) */
	    && inview(pl, pl_i->ball->pos.x, pl_i->ball->pos.y)) {
	    Send_connector(conn,
		(int) (pl_i->ball->pos.x + 0.5),
		(int) (pl_i->ball->pos.y + 0.5),
		(int) (pl_i->pos.x + 0.5),
		(int) (pl_i->pos.y + 0.5));  
	}
    }
}

static void Frame_radar(int conn, int ind)
{
    int			i;
    player		*pl = Players[ind];
    object		*shot;
    float		x, y;
    
#ifndef NO_SMART_MIS_RADAR
    if (missilesOnRadar) {
	if (loops & 1) {
	    for (i = 0; i < NumObjs; i++) {
		shot = Obj[i];
		if (BIT(shot->type, (OBJ_SMART_SHOT|OBJ_TORPEDO|OBJ_NUKE
				    |OBJ_HEAT_SHOT))) {
		    x = shot->pos.x;
		    y = shot->pos.y;
		    if (Wrap_length(pl->pos.x - x,
				    pl->pos.y - y) <= pl->sensor_range) {
			Send_radar(conn, (int) (x + 0.5), (int) (y + 0.5));
		    }
		}
	    }
	}
    }
#endif
    if (playersOnRadar) {
	for (i = 0; i < NumPlayers; i++) {
	    if (i == ind
		|| BIT(Players[i]->status, PLAYING|GAME_OVER) != PLAYING
		|| !pl->visibility[i].canSee) {
		continue;
	    }
	    x = Players[i]->pos.x;
	    y = Players[i]->pos.y;
	    if (BIT(World.rules->mode, LIMITED_VISIBILITY)
		&& Wrap_length(pl->pos.x - x,
			       pl->pos.y - y) > pl->sensor_range) {
		continue;
	    }
	    if (BIT(pl->used, OBJ_COMPASS)
		&& pl->lock.tagged == LOCK_PLAYER
		&& GetInd[pl->lock.pl_id] == i
		&& loops % 5 >= 3) {
		continue;
	    }
	    Send_radar(conn, (int) (x + 0.5), (int) (y + 0.5));
	}
    }
}

void Frame_update(void)
{
    int			i,
			conn,
			ind;
    player		*pl;

    if (++loops >= LONG_MAX)	/* Used for misc. timing purposes */
	loops = 0;

    for (i = 0; i < NumPlayers; i++) {
	pl = Players[i];
	conn = pl->conn;
	if (conn == NOT_CONNECTED) {
	    continue;
	}
	if (Send_start_of_frame(conn) == -1) {
	    continue;
	}
	/*
	 * If status is GAME_OVER, the user may look through the other
	 * players 'eyes'.  This is done by using two indexes, one
	 * determining which data should be used (ind, set below) and
	 * one determining which connection to send it to (conn).
	 */
	if (BIT(pl->status, GAME_OVER|PLAYING) == (GAME_OVER|PLAYING)
	    && (pl->lock.tagged == LOCK_PLAYER)) {
	    ind = GetInd[pl->lock.pl_id];
	} else {
	    ind = i;
	}
	if (Players[ind]->damaged > 0) {
	    Send_damaged(conn, Players[ind]->damaged);
	    Players[ind]->damaged--;
	} else {
	    Frame_status(conn, ind);
	    Frame_map(conn, ind);
	    Frame_shots(conn, ind);
	    Frame_ships(conn, ind);
	    Frame_radar(conn, ind);
	}
	Send_end_of_frame(conn);
    }
}

void Set_message(char *message)
{
    player		*pl;
    int			i;

    for (i = 0; i < NumPlayers; i++) {
	pl = Players[i];
	if (pl->conn != NOT_CONNECTED) {
	    Send_message(pl->conn, message);
	}
    }
}

