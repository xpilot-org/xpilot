/* $Id:
 *
 *	This file is part of the XPilot project, written by
 *
 *	    Bjørn Stabell (bjoerns@staff.cs.uit.no)
 *	    Ken Ronny Schouten (kenrsc@stud.cs.uit.no)
 *
 *	Copylefts are explained in the LICENSE file.
 */

#include <X11/Xproto.h>
#include <X11/Xlib.h>
#include <X11/Xos.h>
#include <X11/keysym.h>
#ifdef	apollo
#    include <X11/ap_keysym.h>
#endif
#include <errno.h>
#include "client.h"
#include "xinit.h"
#include "draw.h"
#include "keys.h"
#include "bit.h"
#include "setup.h"
#include "netclient.h"

/*
 * The client needs a different definition of FPS than the server.
 */
#ifdef FPS
#error /* FPS defined in xevent.c */
#endif
#define FPS		(Setup->frames_per_second)

extern int		scoresChanged;
extern setup_t		*Setup;

static BITV_DECL(keyv, NUM_KEYS);

static keys_t Lookup_key(KeySym ks, client_t *pl, bool reset)
{
    keys_t ret = KEY_DUMMY;
    static int i = 0;

    if (reset)
	i = 0;

    while (i < MAX_KEY_DEFS && pl->keyDefs[i].key) {
	if (pl->keyDefs[i].keysym == ks) {
	    ret = pl->keyDefs[i].key;
	    i++;
	    break;
	} else {
	    i++;
	}
    }

    return (ret);
}

int Key_init(void)
{
    memset(keyv, 0, sizeof keyv);
    return 0;
}

int Key_update(void)
{
    return Send_keyboard(keyv);
}

void Key_event(client_t *pl, XEvent *event)
{
    KeySym  	ks;
    keys_t	key;
    bool	first_iteration = True;

    ks = XLookupKeysym(&event->xkey, 0);

    while ((key = Lookup_key(ks, pl, first_iteration)) != KEY_DUMMY) {
	first_iteration = False;
	if (event->type == KeyPress) { /* --- KEYPRESS --- */
	    BITV_SET(keyv, key);
	    switch (key) {
	    case KEY_ID_MODE:
		TOGGLE_BIT(pl->instruments, SHOW_SHIP_NAME);
		break;

	    case KEY_REFUEL:
	    case KEY_TANK_NEXT:
	    case KEY_TANK_PREV:
		pl->fuel.count = FUEL_NOTIFY;
		break;

	    case KEY_SWAP_SETTINGS:
	    case KEY_INCREASE_POWER:
	    case KEY_DECREASE_POWER:
	    case KEY_INCREASE_TURNSPEED:
	    case KEY_DECREASE_TURNSPEED:
		pl->control_count = CONTROL_DELAY;
		break;

	    default:
		break;
	    }
	}
	else if (event->type == KeyRelease) { /* --- KEYRELEASE --- */
	    BITV_CLR(keyv, key);
	    switch (key) {
	    case KEY_REFUEL:
		pl->fuel.count = FUEL_NOTIFY;
		break;

	    default:
		break;
	    }
	}
    }
    Net_key_change();
}

int xevent(client_t *pl)
{
    int			i, n;
    XEvent		event;
    XClientMessageEvent	*cmev;

    n = XEventsQueued(pl->disp, QueuedAfterFlush);
    for (i = 0; i < n; i++) {
	XNextEvent(pl->disp, &event);

	switch (event.type) {

	case ClientMessage:
	    cmev = (XClientMessageEvent *)&event;
	    if (cmev->message_type == ProtocolAtom
		&& cmev->data.l[0] == KillAtom) {
		errno = 0;
		error("WM Quit");
		return -1;
	    }
	    break;

	case KeyPress:
	case KeyRelease:
	    Key_event(pl, &event);
	    break;

	case ButtonPress:
	    Expose_button_window(pl, BLACK, event.xbutton.window);
	    if (event.xbutton.window == pl->info_b)
		Info(pl, pl->info_b);
	    if (event.xbutton.window == pl->help_b)
		Help(pl, pl->help_b);
	    break;

	case ButtonRelease:
	    if (event.xbutton.window == pl->quit_b) {
		errno = 0;
		error("Quit");
		return -1;
	    }
	    else if (event.xbutton.window== pl->info_close_b)
		Info(pl, pl->info_close_b);
	    else if (event.xbutton.window == pl->help_close_b)
		Help(pl, pl->help_close_b);
	    else if (event.xbutton.window == pl->help_next_b)
		Help(pl, pl->help_next_b);
	    else if (event.xbutton.window == pl->help_prev_b)
		Help(pl, pl->help_prev_b);
	    break;

	case Expose:
	    if (event.xexpose.count > 0)	/* We don't want any */
		break;				/* subarea exposures */

	    if (event.xexpose.window == pl->players)
		scoresChanged++;
	    else if (event.xexpose.window == pl->info_w)
		Expose_info_window(pl);
	    else if (event.xexpose.window == pl->help_w)
		Expose_help_window(pl);
	    else  if (event.xexpose.window == pl->radar)
		Paint_world_radar(pl);
	    else
		Expose_button_window(pl, RED, event.xexpose.window);
	    break;

	    /* Back in play */
	case FocusIn:
	    pl->gotFocus = true;
	    XAutoRepeatOff(pl->disp);
	    break;

	    /* Probably not playing now */
	case FocusOut:
	case UnmapNotify:
	    pl->gotFocus = false;
	    XAutoRepeatOn(pl->disp);
	    break;

	case MappingNotify:
	    XRefreshKeyboardMapping(&event.xmapping);
	    break;

	default:
	    break;
	}
    }

    return 0;
}

