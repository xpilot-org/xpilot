/* $Id: rules.c,v 1.1 1993/03/09 14:31:46 kenrsc Exp $
 *
 *	This file is part of the XPilot project, written by
 *
 *	    Bjørn Stabell (bjoerns@staff.cs.uit.no)
 *	    Ken Ronny Schouten (kenrsc@stud.cs.uit.no)
 *
 *	Copylefts are explained in the LICENSE file.
 */

#include "global.h"
#include "map.h"
#include "rules.h"

#ifndef	lint
static char sourceid[] =
    "@(#)$Id: rules.c,v 1.1 1993/03/09 14:31:46 kenrsc Exp $";
#endif


#define INIT_ITEM(item, m, c)		\
{					\
    World.items[item].max = m;		\
    World.items[item].chance = c;	\
    World.items[item].num = 0;		\
}


long	KILLING_SHOTS =
          (OBJ_SHOT|OBJ_CANNON_SHOT|OBJ_SMART_SHOT|OBJ_DUST|OBJ_TORPEDO|OBJ_HEAT_SHOT);
long	DEF_BITS = (ID_MODE|VELOCITY_GAUGE|FUEL_GAUGE|POWER_GAUGE);
long	KILL_BITS = (THRUSTING|PLAYING|KILLED|SELF_DESTRUCT|PAUSE);
long	DEF_HAVE = (OBJ_SHOT|OBJ_SHIELD|OBJ_COMPASS|OBJ_REFUEL);
long	DEF_USED = (OBJ_SHIELD|OBJ_COMPASS);
long	USED_KILL = (OBJ_REFUEL);

void Set_world_rules(void)
{
    static rules_t rules;

	rules.mode = 
	  ((crashWithPlayer ? CRASH_WITH_PLAYER : 0) |
	   (playerKillings ? PLAYER_KILLINGS : 0) |
	   (playerShielding ? PLAYER_SHIELDING : 0) |
	   (limitedVisibility ? LIMITED_VISIBILITY : 0) |
	   (limitedLives ? LIMITED_LIVES : 0) |
	   (teamPlay ? TEAM_PLAY : 0) |
	   (onePlayerOnly ? ONE_PLAYER_ONLY : 0) |
	   (timing ? TIMING : 0) |
	   (edgeWrap ? WRAP_PLAY : 0));
	rules.lives = worldLives;
	World.rules = &rules;

    if (!BIT(World.rules->mode, PLAYER_KILLINGS))
	CLR_BIT(KILLING_SHOTS, OBJ_SHOT|OBJ_SMART_SHOT|OBJ_TORPEDO|OBJ_HEAT_SHOT);
    if (!BIT(World.rules->mode, PLAYER_SHIELDING))
	CLR_BIT(DEF_HAVE, OBJ_SHIELD);

    /*
     * Initializes special items.  First parameter is type, second is
     * maximum number in the world at any time, third is frequency.
     */
    
    INIT_ITEM(ITEM_ENERGY_PACK, 9, 479);
    INIT_ITEM(ITEM_TANK, 6, 800);
    INIT_ITEM(ITEM_ECM, 5, 999);
    INIT_ITEM(ITEM_MINE_PACK, 12, 300);
    INIT_ITEM(ITEM_SMART_SHOT_PACK, 6, 975);
    INIT_ITEM(ITEM_CLOAKING_DEVICE, 5, 1197);
    INIT_ITEM(ITEM_SENSOR_PACK, 5, 1197);
    INIT_ITEM(ITEM_WIDEANGLE_SHOT, 6, 711);
    INIT_ITEM(ITEM_REAR_SHOT, 6, 653);
    INIT_ITEM(ITEM_AFTER_BURNER, 6, 700);
    INIT_ITEM(ITEM_BALL, 0, 70);
    DEF_USED &= DEF_HAVE;
}





