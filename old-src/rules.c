/* $Id: rules.c,v 1.4 1993/03/23 20:21:01 kenrsc Exp $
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
    "@(#)$Id: rules.c,v 1.4 1993/03/23 20:21:01 kenrsc Exp $";
#endif


#define INIT_ITEM(item, p)			\
{						\
    World.items[item].max = p*10;		\
    World.items[item].chance = 1100 - p*1000;	\
    World.items[item].num = 0;			\
}


long	KILLING_SHOTS =
          (OBJ_SHOT|OBJ_CANNON_SHOT|OBJ_SMART_SHOT|OBJ_TORPEDO|OBJ_HEAT_SHOT);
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

    INIT_ITEM(ITEM_ENERGY_PACK, itemFuel);
    INIT_ITEM(ITEM_TANK, itemTank);
    INIT_ITEM(ITEM_ECM, itemEcm);
    INIT_ITEM(ITEM_MINE_PACK, itemMine);
    INIT_ITEM(ITEM_SMART_SHOT_PACK, itemSmartmissile);
    INIT_ITEM(ITEM_CLOAKING_DEVICE, itemCloaking);
    INIT_ITEM(ITEM_SENSOR_PACK, itemSensor);
    INIT_ITEM(ITEM_WIDEANGLE_SHOT, itemWideangle);
    INIT_ITEM(ITEM_REAR_SHOT, itemRearshot);
    INIT_ITEM(ITEM_AFTER_BURNER, itemAfterburner);
    DEF_USED &= DEF_HAVE;
}
