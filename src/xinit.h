/* $Id: xinit.h,v 3.2 1993/06/16 01:26:50 bjoerns Exp $
 *
 *	This file is part of the XPilot project, written by
 *
 *	    Bjørn Stabell (bjoerns@staff.cs.uit.no)
 *	    Ken Ronny Schouten (kenrsc@stud.cs.uit.no)
 *
 *	Copylefts are explained in the LICENSE file.
 *
 * $NCDId: @(#)proto.h,v 1.7 1992/09/10 03:26:40 mellon Exp $
 */

#ifndef	XINIT_H
#define	XINIT_H

#include <X11/Intrinsic.h>
#include <X11/Xproto.h>
#include <X11/Xlib.h>
#include <X11/Xos.h>

#include "client.h"

extern Atom		ProtocolAtom, KillAtom;

/*
 * Prototypes for xinit.c
 */
extern int Init_window(client_t *pl);
extern int Alloc_msgs(int number);
extern void Free_msgs(void);
extern void Expose_info_window(client_t *pl);
extern void Expose_help_window(client_t *pl);
extern void Expose_button_window(client_t *pl, int color, Window w);
extern void Info(client_t *pl, Window w);
extern void Help(client_t *pl, Window w);
extern void Quit(client_t *pl);
extern int FatalError(Display *disp);
extern void Draw_score_table(void);

extern void DrawShadowText(Display*, Window w, GC gc,
			   int x_border, int start_y,
			   char *str, Pixel fg, Pixel bg);
extern void ShadowDrawString(Display*, Window w, GC gc, int x,
			   int start_y, char *str, Pixel fg, Pixel bg);

#endif

