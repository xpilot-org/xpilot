/* $Id: global.h,v 1.7 1993/03/24 03:24:01 bjoerns Exp $
 *
 *	This file is part of the XPilot project, written by
 *
 *	    Bjørn Stabell (bjoerns@staff.cs.uit.no)
 *	    Ken Ronny Schouten (kenrsc@stud.cs.uit.no)
 *
 *	Copylefts are explained in the LICENSE file.
 */

#ifndef	GLOBAL_H
#define	GLOBAL_H

#if defined(hpux)
#   pragma HP_ALIGN NATURAL
#endif

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <setjmp.h>
#include <X11/Xlib.h>
#include <X11/Intrinsic.h>
#include "config.h"
#include "types.h"
#include "rules.h"
#include "object.h"
#include "map.h"
#include "draw.h"
#include "dbuff.h"
#include "bit.h"
#include "version.h"
#include "proto.h"


typedef struct {
    int max_num;
    char name[80];
    char host[80];
} server;


/*
 * Global data.
 */
extern player		**Players;
extern object		*Obj[];
extern wireobj		ships[];
extern long		loops;
extern long		Id;
extern int		NumPlayers;
extern int		NumPseudoPlayers;
extern int		NumObjs;
extern int		NumRobots, WantedNumRobots;
extern World_map	World;
extern message_t	*Msg[];
extern server		Server;
extern int		RadarHeight;
extern jmp_buf		SavedEnv;
extern double		ShotsMass, ShipPower, ShipMass, ShotsSpeed, Gravity;
extern int		ShotsMax, ShotsLife;
extern bool		ShotsGravity;
extern long		DEF_BITS, KILL_BITS, DEF_HAVE, DEF_USED, USED_KILL;
extern Atom		ProtocolAtom, KillAtom;
extern long		GetInd[];
extern double		tbl_sin[];
extern XColor		colors[];
extern int		Shutdown, ShutdownDelay;
extern int		RadarHeight;
extern bool		RawMode;
extern bool		NoQuit;
extern int		framesPerSecond;
extern char		*mapFileName;
extern int		mapRule;
extern char		*mapData;
extern int		mapWidth;
extern int		mapHeight;
extern char		*mapName;
extern char		*mapAuthor;
extern bool		crashWithPlayer;
extern bool		playerKillings;
extern bool		playerShielding;
extern bool		limitedVisibility;
extern bool		limitedLives;
extern int		worldLives;
extern bool		teamPlay;
extern bool		onePlayerOnly;
extern bool		timing;
extern bool		edgeWrap;
extern ipos		gravityPoint;
extern double		gravityAngle;
extern bool		gravityPointSource;
extern bool		gravityClockwise;
extern bool		gravityAnticlockwise;
extern int		MovingItemsRand;
extern int 		ThrowItemOnKillRand;
extern bool		updateScores;
extern double 		dropItemOnKillProb;
extern double 		movingItemProb;
extern double 		itemEnergyPackProb;
extern double 		itemTankProb;
extern double		itemECMProb;
extern double		itemMineProb;
extern double 		itemMissileProb;
extern double		itemCloakProb;
extern double		itemSensorProb;
extern double		itemWideangleProb;
extern double		itemRearshotProb;
extern double		itemAfterburnerProb;
extern double		maxItemDensity;

#if defined(__sun__)
#  define srand(s)	srandom(s)
#  define rand()	random()
#endif /* __sun__ */

#endif /* GLOBAL_H */
