/* $Id: version.h,v 3.20 1993/08/31 14:48:51 bjoerns Exp $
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
 * Update these for each new released version.
 *
 * IMPORTANT!!!!!
 *
 * If you're working on an unofficial version, please change the
 * VERSION_STATUS field to avoid confusion.  Only the OFFICIAL
 * version can have a VERSION_STATUS field that is empty or contains
 * the word "beta" or "alpha".
 */
#define VERSION_MAJOR		"3"
#define VERSION_MINOR		"0"
#define VERSION_PATCHLEVEL	"4"
#define VERSION_STATUS		"beta"

/*
 * Don't change these
 */
#define VERSION		\
	VERSION_MAJOR "." VERSION_MINOR "." VERSION_PATCHLEVEL VERSION_STATUS
#define TITLE		"XPilot " VERSION

#if defined(__hpux)
#   pragma COPYRIGHT_DATE	"1991-93"
#   pragma COPYRIGHT	"Bjørn Stabell, Ken Ronny Schouten & Bert Gÿsbers"
#   pragma VERSIONID	TITLE
#endif

#define COPYRIGHT	\
	"© 1991-93 by Bjørn Stabell, Ken Ronny Schouten & Bert Gÿsbers" 
#endif
