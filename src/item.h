/* $Id: item.h,v 3.2 1993/06/23 03:05:43 bjoerns Exp $
 *
 *	This file is part of the XPilot project, written by
 *
 *	    Bjørn Stabell (bjoerns@staff.cs.uit.no)
 *	    Ken Ronny Schouten (kenrsc@stud.cs.uit.no)
 *	    Bert Gijsbers (bert@mc.bio.uva.nl)
 *
 *	Copylefts are explained in the LICENSE file.
 */

#ifndef ITEM_H
#define ITEM_H

#define ITEM_ROCKET_PACK	0
#define ITEM_CLOAKING_DEVICE	1
#define ITEM_ENERGY_PACK	2
#define ITEM_WIDEANGLE_SHOT	3
#define ITEM_BACK_SHOT		4
#define ITEM_MINE_PACK		5
#define ITEM_SENSOR_PACK	6
#define ITEM_TANK		7
#define ITEM_ECM		8
#define ITEM_AFTERBURNER	9
#define ITEM_TRANSPORTER	10
#define NUM_ITEMS		11

/* Each item is ITEM_SIZE x ITEM_SIZE, and the diagonal is 2*ITEM_RANGE */
#define ITEM_SIZE		16
#define ITEM_RANGE		(ITEM_SIZE*1.41/2)

#endif /* ITEM_H */
