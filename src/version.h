/* $Id: version.h,v 3.14 1993/08/01 20:12:35 bjoerns Exp $
 *
 *	This file is part of the XPilot project, written by
 *
 *	    Bjørn Stabell (bjoerns@staff.cs.uit.no)
 *	    Ken Ronny Schouten (kenrsc@stud.cs.uit.no)
 *	    Bert Gÿsbers (bert@mc.bio.uva.nl)
 *
 *	Copylefts are explained in the LICENSE file.
 */

#ifndef	VERSION_H
#define	VERSION_H

/*
 * Update these
 */
#define MAJOR		"3"
#define MINOR		"0"
#define	PATCHLEVEL	"0"

/*
 * Don't change these
 */
#define VERSION		MAJOR "." MINOR " PL" PATCHLEVEL
#define TITLE		"XPilot " VERSION
#define COPYRIGHT
	"(C) 1991-93 by Bjørn Stabell, Ken Ronny Schouten & Bert Gÿsbers" 

#if defined(hpux)
#    pragma COPYRIGHT	"Bjørn Stabell, Ken Ronny Schouten & Bert Gÿsbers"
#    pragma COPYRIGHT_DATE	"1992, 1993"
#    pragma VERSIONID		TITLE " --- $Id: version.h,v 3.14 1993/08/01 20:12:35 bjoerns Exp $"
#endif

#endif
