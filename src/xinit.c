/* $Id: xinit.c,v 3.6 1993/06/14 08:41:17 bjoerns Exp $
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
#include <X11/Xutil.h>

#include <stdio.h>
#include <stdlib.h>
#ifndef	apollo
#    include <string.h>
#endif

#include "version.h"
#include "icon.h"
#include "client.h"
#include "draw.h"
#include "xinit.h"
#include "bit.h"

#ifndef	lint
static char sourceid[] =
    "@(#)$Id: xinit.c,v 3.6 1993/06/14 08:41:17 bjoerns Exp $";
#endif

/*
 * Globals.
 */
static XFontStruct	*font;
static message_t	*MsgBlock;
extern message_t	*Msg[];
extern int		RadarHeight;

Atom	ProtocolAtom, KillAtom;

static char	*keyHelpList = NULL, *keyHelpDesc = NULL;
static int	buttonColor, windowColor;

#ifndef NO_ROTATING_DASHES
char dashes[NUM_DASHES] = { 8, 4 };
#endif

/* How far away objects should be placed from each other etc... */
#define BORDER	10
#define BTN_BORDER 4

static void createAboutWindow(client_t *pl);
static void createHelpWindow(client_t *pl);


/*
 * The following function initializes a player window.
 * It returns 0 if the initialization was successful, 
 * or -1 if it couldn't initialize the double buffering routine.
 */
int Init_window(client_t *pl)
{
    int			i, p;
    XGCValues		xgc;
    char		msg[256];


    /*
     * Get misc. display info.
     */
    pl->disp_type = DT_IS_DISPLAY;
    if (HavePlanes(pl->disp))
	SET_BIT(pl->disp_type, DT_HAVE_PLANES | DT_HAVE_COLOR);


    /*
     * Initializes colors.
     */
    pl->colors[BLACK].red	= 0; 
    pl->colors[BLACK].green	= 0; 
    pl->colors[BLACK].blue	= 0; 
    pl->colors[WHITE].red	= 65535;
    pl->colors[WHITE].green	= 65535;
    pl->colors[WHITE].blue	= 65535;
    pl->colors[BLUE].red	= 10000;
    pl->colors[BLUE].green	= 30000;
    pl->colors[BLUE].blue	= 65535;
    pl->colors[RED].red		= 65535;
    pl->colors[RED].green	= 15000;
    pl->colors[RED].blue	= 10000;
    pl->colormap		= NULL;


    /*
     * Initializes the double buffering routine.
     */
    pl->dbuf_state = start_dbuff(pl, pl->disp,
				 DefaultColormap(pl->disp,
						 DefaultScreen(pl->disp)),
				 BIT(pl->disp_type, DT_HAVE_COLOR) ? 2 : 1,
				 pl->colors);

    if (pl->dbuf_state == NULL) {

	error("Short of colors, creating private cmap for '%s'", pl->name);
	/*
	 * Create a private colormap if we can't allocate enough colors.
	 */
	pl->colormap = XCreateColormap(pl->disp, DefaultRootWindow(pl->disp),
				       DefaultVisual(pl->disp,
						     DefaultScreen(pl->disp)),
				       AllocNone);
	/*
	 * Try to initialize the double buffering again.
	 */
	pl->dbuf_state = start_dbuff(pl, pl->disp, pl->colormap,
				     BIT(pl->disp_type, DT_HAVE_COLOR) ? 2 : 1,
				     pl->colors);
    }

    if (pl->dbuf_state == NULL) {
	/* Can't setup double buffering */
	return -1;
    }


    /*
     * Create toplevel window (we need this first so that we can create GCs)
     */
    pl->top = XCreateSimpleWindow(pl->disp, DefaultRootWindow(pl->disp), 0, 0,
				  1026, 768, 0, 0, pl->colors[WHITE].pixel);
    if (pl->colormap)
	XSetWindowColormap(pl->disp, pl->top, pl->colormap);


    /*
     * Creates and initializes the graphic contexts.
     */
    pl->gc = XCreateGC(pl->disp, pl->top, 0, &xgc);
    pl->gcr = XCreateGC(pl->disp, pl->top, 0, &xgc);
    pl->gcb = XCreateGC(pl->disp, pl->top, 0, &xgc);
    pl->gcp = XCreateGC(pl->disp, pl->top, 0, &xgc);
    pl->gctxt = XCreateGC(pl->disp, pl->top, 0, &xgc);

    XSetBackground(pl->disp, pl->gc, pl->colors[BLACK].pixel);
    XSetDashes(pl->disp, pl->gc, 0, dashes, NUM_DASHES);
    XSetLineAttributes(pl->disp, pl->gc, 0, LineSolid, CapButt, JoinBevel);

    /*
     * Set fonts
     */
    pl->font = NULL;
    if ((font = XLoadQueryFont(pl->disp,
/*		"-*-data 70-*-r-*--13-*-*-*-m-80-iso8859-1")) == NULL) {*/
		"-*-times-*-*-*-*-18-*-*-*-*-*-iso8859-1"))==NULL) {
	error("Couldn't find Data70 font, please install it.");
	if ((font = XLoadQueryFont(pl->disp,
			"-*-*-*-r-*-*-13-*-*-*-m-80-iso8859-1")) == NULL) {
	    XGCValues values;
	    XGetGCValues(pl->disp, pl->gc, GCFont, &values);
	    font = XQueryFont(pl->disp, values.font);
	}
    }
    pl->font = font;
    XSetFont(pl->disp, pl->gc, font->fid);		/* Game area */

    if (((font = XLoadQueryFont(pl->disp,
		"-*-*-bold-r-*-*-13-*-*-*-c-80-iso8859-1")) == NULL)
	|| ((font = XLoadQueryFont(pl->disp,
		"-*-*-bold-r-*-*-13-*-*-*-m-80-iso8859-1")) == NULL)) {
	error("Could not load font.  Will use default font.");
    } else
	XSetFont(pl->disp, pl->gcp, font->fid);		/* Player list area */

    if ((font = XLoadQueryFont(pl->disp,
	      "-*-*-bold-o-*-*-14-*-*-*-*-90-iso8859-1")) == NULL) {
	error("Could not load font.  Will use default font.");
	pl->buttonFont = NULL;
    } else {
	XSetFont(pl->disp, pl->gcb, font->fid);		/* Buttons */
	pl->buttonFont = font;
    }

    if ((font = XLoadQueryFont(pl->disp,
	      "-*-*-bold-i-*-*-17-*-*-*-p-86-iso8859-1")) == NULL) {
	error("Could not load font.  Will use default font.");
	pl->txtLineSpacing = 30;
	pl->txtFont = NULL;
    } else {
	XSetFont(pl->disp, pl->gctxt, font->fid);	/* Info windows */
	pl->txtLineSpacing = font->ascent + font->descent + 1;
	pl->txtFont = font;
    }

    XSetState(pl->disp, pl->gcr,
	      WhitePixel(pl->disp, DefaultScreen(pl->disp)),
	      BlackPixel(pl->disp, DefaultScreen(pl->disp)),
	      GXcopy, AllPlanes);
    XSetState(pl->disp, pl->gc,
	      WhitePixel(pl->disp, DefaultScreen(pl->disp)),
	      BlackPixel(pl->disp, DefaultScreen(pl->disp)),
	      GXcopy, AllPlanes);
    XSetState(pl->disp, pl->gcb,
	      WhitePixel(pl->disp, DefaultScreen(pl->disp)),
	      BlackPixel(pl->disp, DefaultScreen(pl->disp)),
	      GXcopy, AllPlanes);
    XSetState(pl->disp, pl->gcp,
	      WhitePixel(pl->disp, DefaultScreen(pl->disp)),
	      BlackPixel(pl->disp, DefaultScreen(pl->disp)),
	      GXcopy, AllPlanes);

    
    if (BIT(pl->disp_type, DT_HAVE_PLANES))
	XSetPlaneMask(pl->disp, pl->gc, pl->dbuf_state->drawing_planes);


    /*
     * A little hack that enables us to draw on both sets of double buffering
     * planes at once.
     */
    for (p=0; p<2; p++) {
	pl->dpl_1[p] = pl->dpl_2[p] = 0;

	for (i=0; i<32; i++)
	    if (!((1<<i)&pl->dbuf_state->masks[p]))
		if (pl->dpl_1[p])
		    pl->dpl_2[p] = 1<<i;
		else
		    pl->dpl_1[p] = 1<<i;
    }


    /*
     * Creates the windows.
     */
    if (BIT(pl->disp_type, DT_HAVE_COLOR)) {
	windowColor = BLUE;
	buttonColor = RED;
    } else {
	buttonColor = BLACK;
	windowColor = BLACK;
    }

    pl->draw = XCreateSimpleWindow(pl->disp, pl->top, 258, 0,
				   768, 768, 0, 0, pl->colors[BLACK].pixel);
    pl->radar = XCreateSimpleWindow(pl->disp, pl->top, 0, 0,
				    256, RadarHeight, 0, 0,
				    pl->colors[BLACK].pixel);
    pl->quit_b = XCreateSimpleWindow(pl->disp, pl->top, 0, RadarHeight+1,
				     85, 22, 0, 0,
				     pl->colors[buttonColor].pixel);
    pl->about_b = XCreateSimpleWindow(pl->disp, pl->top, 86, RadarHeight+1,
				     85, 22, 0, 0,
				     pl->colors[buttonColor].pixel);
    pl->help_b = XCreateSimpleWindow(pl->disp, pl->top, 172, RadarHeight+1,
				     84, 22, 0, 0,
				     pl->colors[buttonColor].pixel);
    pl->players = XCreateSimpleWindow(pl->disp, pl->top, 0, RadarHeight+24,
				      256, 746-RadarHeight, 0, 0,
				      pl->colors[windowColor].pixel);

    createAboutWindow(pl);
    createHelpWindow(pl);


    /*
     * Selecting events the we can handle.
     */
    XSelectInput(pl->disp, pl->top,
		 KeyPressMask | KeyReleaseMask
		 | FocusChangeMask | StructureNotifyMask);
    XSelectInput(pl->disp, pl->quit_b,
		 ExposureMask | ButtonPressMask | ButtonReleaseMask);
    XSelectInput(pl->disp, pl->about_close_b,
		 ExposureMask | ButtonPressMask | ButtonReleaseMask);
    XSelectInput(pl->disp, pl->help_close_b,
		 ExposureMask | ButtonPressMask | ButtonReleaseMask);
    XSelectInput(pl->disp, pl->about_next_b,
		 ExposureMask | ButtonPressMask | ButtonReleaseMask);
    XSelectInput(pl->disp, pl->about_prev_b,
		 ExposureMask | ButtonPressMask | ButtonReleaseMask);
    XSelectInput(pl->disp, pl->about_b,
		 ButtonPressMask | ButtonReleaseMask| ExposureMask);
    XSelectInput(pl->disp, pl->help_b,
		 ButtonPressMask | ButtonReleaseMask | ExposureMask);
    XSelectInput(pl->disp, pl->about_w, ExposureMask);
    XSelectInput(pl->disp, pl->help_w, ExposureMask);
    XSelectInput(pl->disp, pl->radar, ExposureMask);
    XSelectInput(pl->disp, pl->players, ExposureMask);
    XSelectInput(pl->disp, pl->draw, 0);


    /*
     * Initialize miscellaneous window hints and properties.
     */
    {
	extern char	**Argv;
	extern int	Argc;
	XClassHint	xclh;
	XWMHints	xwmh;
	XSizeHints	xsh;

	xwmh.flags		= InputHint|StateHint|IconPixmapHint; 
	xwmh.input		= True;
	xwmh.initial_state	= NormalState;
	xwmh.icon_pixmap	= XCreateBitmapFromData(pl->disp, pl->top,
							(char *) icon_bits,
							icon_width, icon_height);

	xsh.flags = (PPosition|PSize|PMinSize|PMaxSize|PBaseSize);
	xsh.width = xsh.base_width = xsh.min_width = xsh.max_width = 1026;
	xsh.height = xsh.base_height = xsh.min_height = xsh.max_height = 768;
	xsh.x = (DisplayWidth(pl->disp, DefaultScreen(pl->disp))
		 - xsh.width) /2;
	xsh.y = (DisplayHeight(pl->disp, DefaultScreen(pl->disp))
		 - xsh.height) /2;

	xclh.res_name = NULL;		/* NULL: Automatically uses Argv[0], */
	xclh.res_class = "XPilot";	/* stripped of directory prefixes. */

	/*
	 * Set the above properties.
	 */
	XSetWMProperties(pl->disp, pl->top, NULL, NULL, Argv, Argc,
			 &xsh, &xwmh, &xclh);

	/*
	 * Now initialize icon and window title name.
	 */
	sprintf(msg,
		"Successful connection to server at \"%s\".", pl->servername);
	XStoreName(pl->disp, pl->top, msg);

	sprintf(msg, "%s:%s", pl->name, pl->servername);
	XSetIconName(pl->disp, pl->top, msg);

	/*
	 * Specify IO error handler and the WM_DELETE_WINDOW atom in
	 * an attempt to catch 'nasty' quits.
	 */
	ProtocolAtom = XInternAtom(pl->disp, "WM_PROTOCOLS", False);
	KillAtom = XInternAtom(pl->disp, "WM_DELETE_WINDOW", False);
	XSetWMProtocols(pl->disp, pl->top, &KillAtom, 1);
	XSetIOErrorHandler(FatalError);
    }


    /*
     * Initialize misc. pixmaps if this is monochrome.
     */
    if (!BIT(pl->disp_type, DT_HAVE_PLANES)) {
	pl->p_radar = XCreatePixmap(pl->disp, pl->radar, 256, RadarHeight, 1);
	pl->s_radar = XCreatePixmap(pl->disp, pl->radar, 256, RadarHeight, 1);
	pl->p_draw  = XCreatePixmap(pl->disp, pl->draw, 768, 768, 1);
    }
    else {
	if (BIT(pl->instruments, SHOW_SLIDING_RADAR) != 0) {
	    pl->s_radar = XCreatePixmap(pl->disp, pl->radar,
					256, RadarHeight,
					DefaultDepth(pl->disp,
					DefaultScreen(pl->disp)));
	} else {
	    pl->s_radar = pl->radar;
	}
	pl->p_radar = pl->s_radar;
	pl->p_draw = pl->draw;
    }

    /*
     * Following initializes the text that may be specified to scroll
     * across the window title.
     */
#ifdef SCROLL
    sprintf(pl->scroll, "						    "
	    "					"
	    TITLE "\"%s\" connected to server at \"%s\"..... "
	    "The game world is %s, dimensions: %d boxes wide and %d boxes "
	    "high.  It was created, and made made available, by %s.  You are "
	    "playing with rules bitfield $%04lx, huh?  Well, don't let it "
	    "bother you.  You will find %d cannons, %d gravs and %d starting "
	    "positions in this world.  Not to mention %d energy stations, "
	    "which will hopefully satisfy your needs.  If you are playing in "
	    "race mode, it might help to inform you that there are %d "
	    "checkpoints in each round.............  "
	    "Controls: 'a' and 's' turn your "
	    "fighter left and right, 'shift' activates your splendid "
	    "(but aye so energy-consuming) engines.  'Return' fires your "
	    "cannon, and if you have first activated the compass/lock-"
	    "computer and selected a target (with either 'Select' (nearest), "
	    "'Next' or 'Prev') - you may fire smart missiles by pressing the "
	    "'\\' (BackSlash) key.....  Other controls are: 'ctrl' or 'f' for "
	    "recharging your energy, obtained by maneuvering close to an "
	    "energy station and holding down the appropriate key.  'Space' "
	    "or 'Meta-R' activates your shield.  So, All that's left is to "
	    "wish you good luck... :)	   Who knows, you might need it? :) "
	    "								  ",
	    pl->name, pl->servername, Setup->name, Setup->x, Setup->y,
	    Setup->author, Setup->mode, World.NumCannons, World.NumGravs,
	    World.NumBases, World.NumFuels, World.NumChecks);
    pl->scroll_len = strlen(pl->scroll);
#endif

    XAutoRepeatOff(pl->disp);	    /* We don't want any autofire, yet! */


    /*
     * Maps the windows, makes the visible. Voila!
     */
    XMapWindow(pl->disp, pl->top);
    XMapWindow(pl->disp, pl->draw);
    XMapWindow(pl->disp, pl->radar);
    XMapWindow(pl->disp, pl->quit_b);
    XMapWindow(pl->disp, pl->about_b);
    XMapWindow(pl->disp, pl->help_b);
    XMapWindow(pl->disp, pl->players);


    XSync(pl->disp, False);

    return 0;
}


int Alloc_msgs(int number)
{
    message_t *x;
    int i;

    if ((x = (message_t *)malloc(number * sizeof(message_t))) == NULL) {
	error("No memory for messages");
	return -1;
    }
    MsgBlock = x;
    for (i=0; i<number; i++) {
	Msg[i]=x;
	x->txt[0] = '\0';
	x->life = 0;
        x++;
    }
    return 0;
}


void Free_msgs(void)
{
    free(MsgBlock);
}


void DrawShadowText(client_t *pl, Display *disp, Window w, GC gc, int x,
		    int start_y, char *str, Pixel fg, Pixel bg)
{
    char line[256];
    int i, y = start_y;

    if (str==NULL || *str=='\0')
	return;

    do {

	for (i=0; *str != '\0' && *str != '\n'; str++, i++)
	    line[i] = *str;
	line[i] = '\0';

	ShadowDrawString(pl, disp, w, gc, x, y, line, fg, bg);

	y += pl->txtLineSpacing;
    } while (*(++str) != '\0');
}


#define NUM_ABOUT_PAGES	2

void Expose_about_window(client_t *pl)
{
    XClearWindow(pl->disp, pl->about_w);

    switch (pl->about_page) {
    case 0:
	DrawShadowText(pl, pl->disp, pl->about_w, pl->gctxt,
	BORDER, BORDER + pl->txtLineSpacing,
	"ABOUT XPILOT\n"
	"\n"
	"XPilot is still not a finished product, so please apology for\n"
	"any bugs etc.  However, if you find any, we would greatly\n"
	"appreciate that you reported to us.\n"
	"\n"
	"New versions are continuously being developed, but at a random\n"
	"rate.  Currently, this isn't very fast at all, mainly due to the\n"
	"mandatory work in conjunction with our studies (really!!).\n"
	"\n"
	"For more info, read the man pages for xpilot(6) and xpilots(6).\n"
	"\n\n"
	"Good luck as a future xpilot,\n"
	"Bjørn Stabell & Ken Ronny Schouten\n",
	pl->colors[WHITE].pixel, pl->colors[BLACK].pixel);
	break;
    case 1:
	DrawShadowText(pl, pl->disp, pl->about_w, pl->gctxt,
	BORDER, BORDER + pl->txtLineSpacing,
	"GAME OBJECTIVE\n"
	"\n"
	"The primary goal of the game is to collect points by\n"
	"destroying friends and cannons with your guns.\n"
	"\n"
	"Another important task is to refuel your ship. 	This is\n"
	"vital because your engine, radar, guns and shields all\n"
	"require fuel.  Some even work better the more fuel you\n"
	"have aboard (mainly the radar).\n"
	"\n"
	"Scattered around the world you will find some stationary\n"
	"objects resembling red triangles.  These are bonus items\n"
	"that may help you in a multitude of ways; first, the most\n"
	"normal item, is the fuel-packs labeled F, then there are\n"
	"smart missiles labeled S, wide angle shots labeled W, and\n"
	"lastly you may by lucky enough to find a cloaking device\n"
	"labeled, you guessed it, C.\n",
	pl->colors[WHITE].pixel, pl->colors[BLACK].pixel);
	break;
    default:
	error("Unkown page number %d\n", pl->about_page);
	break;
    }
}


static void createAboutWindow(client_t *pl)
{
    const int	windowWidth = 450,
    		buttonWindowHeight = 2*BTN_BORDER
		    + pl->buttonFont->ascent + pl->buttonFont->descent,
		windowHeight = 500;
    int		textWidth;

    pl->about_w
	= XCreateSimpleWindow(pl->disp, pl->draw,
			      FULL/2 - windowWidth/2, FULL/2 - windowHeight/2,
			      windowWidth, windowHeight,
			      5, pl->colors[WHITE].pixel, 
			      pl->colors[windowColor].pixel);


    textWidth = XTextWidth(pl->buttonFont, "CLOSE", 5);
    pl->about_close_b
	= XCreateSimpleWindow(pl->disp, pl->about_w,
			      BORDER, (windowHeight - BORDER
				       - buttonWindowHeight - 4),
			      2*BTN_BORDER + textWidth,
			      buttonWindowHeight,
			      0, 0,
			      pl->colors[buttonColor].pixel);

    textWidth = XTextWidth(pl->buttonFont, "NEXT", 4);
    pl->about_next_b
	= XCreateSimpleWindow(pl->disp, pl->about_w,
			      windowWidth/2 - BTN_BORDER - textWidth/2,
			      windowHeight - BORDER - buttonWindowHeight - 4,
			      2*BTN_BORDER + textWidth, buttonWindowHeight,
			      0, 0,
			      pl->colors[buttonColor].pixel);
    textWidth = XTextWidth(pl->buttonFont, "PREV", 4);
    pl->about_prev_b
	= XCreateSimpleWindow(pl->disp, pl->about_w,
			      windowWidth - BORDER - 2*BTN_BORDER - textWidth,
			      windowHeight - BORDER - buttonWindowHeight - 4,
			      2*BTN_BORDER + textWidth, buttonWindowHeight,
			      0, 0,
			      pl->colors[buttonColor].pixel);
}


static void createHelpWindow(client_t *pl)
{
    const int	windowWidth = 420,
    		buttonWindowHeight = 2*BTN_BORDER
		    + pl->buttonFont->ascent + pl->buttonFont->descent;
    int windowHeight = 0;
    char* Get_keyhelpstring(key_t);

    if (keyHelpList == NULL) {
	int sizeList = 1, sizeDesc = 1, i = 0;

	for (i = 0; i < MAX_KEY_DEFS && pl->keyDefs[i].key; i++) {
	    char* str;

	    /* Key name */
	    str = XKeysymToString(pl->keyDefs[i].keysym);
	    sizeList += strlen(str) + 1;
	    keyHelpList = realloc(keyHelpList, sizeList);
	    strcat(keyHelpList, str);
	    keyHelpList[sizeList-2] = '\n';
	    keyHelpList[sizeList-1] = '\0';

	    /* Description of action invoked for this key */
	    str = Get_keyhelpstring(pl->keyDefs[i].key);
	    sizeDesc += strlen(str) + 1;
	    keyHelpDesc = realloc(keyHelpDesc, sizeDesc);
	    strcat(keyHelpDesc, str);
	    keyHelpDesc[sizeDesc-2] = '\n';
	    keyHelpDesc[sizeDesc-1] = '\0';

	    windowHeight += pl->txtLineSpacing;
	}
    }

    windowHeight += buttonWindowHeight + 4 + 3*BORDER;
    error("Window = %dx%d\n", windowWidth, windowHeight);

    /*
     * Create main window.
     */
    pl->help_w
	= XCreateSimpleWindow(pl->disp, DefaultRootWindow(pl->disp),
			      0, 0,
			      windowWidth, windowHeight,
			      2, pl->colors[WHITE].pixel,
			      pl->colors[BLUE].pixel);
    XStoreName(pl->disp, pl->help_w, "XPilot - key reference");
    XSetIconName(pl->disp, pl->help_w, "XPilot/keys");

    /*
     * Create buttons.
     */
    pl->help_close_b = XCreateSimpleWindow(pl->disp, pl->help_w,
					   BORDER, (windowHeight - BORDER
						    - buttonWindowHeight - 4),
					   (XTextWidth(pl->buttonFont,
						       "CLOSE", 5)
					   + 2*BTN_BORDER),
					   buttonWindowHeight,
					   0, 0,
					   pl->colors[buttonColor].pixel);
}

    
void Expose_help_window(client_t *pl)
{
    XClearWindow(pl->disp, pl->help_w);

    DrawShadowText(pl, pl->disp, pl->help_w, pl->gctxt,
		   BORDER, BORDER + pl->txtLineSpacing,
		   keyHelpList,
		   pl->colors[WHITE].pixel, pl->colors[BLACK].pixel);
    DrawShadowText(pl, pl->disp, pl->help_w, pl->gctxt,
		   200, BORDER + pl->txtLineSpacing,
		   keyHelpDesc,
		   pl->colors[WHITE].pixel, pl->colors[BLACK].pixel);
}


void Expose_button_window(client_t *pl, int color, Window w)
{
    if (BIT(pl->disp_type, DT_HAVE_COLOR)) {
	XSetForeground(pl->disp, pl->gcb, pl->colors[color].pixel);
	XFillRectangle(pl->disp, w, pl->gcb, 0, 0, 256, 22);
	XSetForeground(pl->disp, pl->gcb, pl->colors[WHITE].pixel);
    } else
	XClearWindow(pl->disp, w);

    if (w == pl->quit_b)
	ShadowDrawString(pl, pl->disp, w, pl->gcb, 24, 16, "QUIT", 
			 pl->colors[WHITE].pixel, pl->colors[BLACK].pixel);
    if (w == pl->about_b)
	ShadowDrawString(pl, pl->disp, w, pl->gcb, 24, 16, "ABOUT", 
			 pl->colors[WHITE].pixel, pl->colors[BLACK].pixel);

    if (w == pl->about_close_b)
	ShadowDrawString(pl, pl->disp, w, pl->gcb,
			 BTN_BORDER, pl->buttonFont->ascent + BTN_BORDER,
			 "CLOSE",
			 pl->colors[WHITE].pixel, pl->colors[BLACK].pixel);
    if (w == pl->about_next_b)
	ShadowDrawString(pl, pl->disp, w, pl->gcb,
			 BTN_BORDER, pl->buttonFont->ascent + BTN_BORDER,
			 "NEXT",
			 pl->colors[WHITE].pixel, pl->colors[BLACK].pixel);
    if (w == pl->about_prev_b)
	ShadowDrawString(pl, pl->disp, w, pl->gcb,
			 BTN_BORDER, pl->buttonFont->ascent + BTN_BORDER,
			 "PREV",
			 pl->colors[WHITE].pixel, pl->colors[BLACK].pixel);

    if (w == pl->help_b)
	ShadowDrawString(pl, pl->disp, w, pl->gcb, 24, 16, "KEYS", 
			 pl->colors[WHITE].pixel, pl->colors[BLACK].pixel);
    if (w == pl->help_close_b)
	ShadowDrawString(pl, pl->disp, w, pl->gcb,
			 BTN_BORDER, pl->buttonFont->ascent + BTN_BORDER,
			 "CLOSE",
			 pl->colors[WHITE].pixel, pl->colors[BLACK].pixel);
}


void About(client_t *pl, Window w)
{
    if (w == pl->about_b) {
	XMapWindow(pl->disp, pl->about_w);
	XMapSubwindows(pl->disp, pl->about_w);
    } else if (w == pl->about_close_b) {
	pl->about_page = 0;
	Expose_button_window(pl, RED, pl->about_b);
	XUnmapSubwindows(pl->disp, pl->about_w);
	XUnmapWindow(pl->disp, pl->about_w);
    } else if (w == pl->about_next_b) {
	Expose_button_window(pl, RED, pl->about_next_b);
	pl->about_page++;
	if (pl->about_page == NUM_ABOUT_PAGES)
	    pl->about_page = 0;
	Expose_about_window(pl);
    } else if (w == pl->about_prev_b) {
	Expose_button_window(pl, RED, pl->about_prev_b);
	pl->about_page--;
	if (pl->about_page == -1)
	    pl->about_page = NUM_ABOUT_PAGES-1;
	Expose_about_window(pl);
    }
}


void Help(client_t *pl, Window w)
{
    if (w == pl->help_b) {
	XMapWindow(pl->disp,pl->help_w);
	XMapSubwindows(pl->disp, pl->help_w);
    } else if (w == pl->help_close_b) {
	Expose_button_window(pl, RED, pl->help_b);
	XUnmapSubwindows(pl->disp, pl->help_w);
	XUnmapWindow(pl->disp,pl->help_w);
    }
}


/*
 * Cleanup player structure, close the display etc.
 */
void Quit(client_t *pl)
{
    if (pl->disp != NULL) {
	XAutoRepeatOn(pl->disp);
	if (pl->quit_b) {
	    Expose_button_window(pl, RED, pl->quit_b);
	    pl->quit_b = 0;
	}
	if (pl->dbuf_state) {
	    end_dbuff(pl, pl->dbuf_state);
	    pl->dbuf_state = NULL;
	}
	if (pl->colormap) {
	    XFreeColormap(pl->disp, pl->colormap);
	    pl->colormap = NULL;
	}
	XCloseDisplay(pl->disp);
	pl->disp = NULL;
    }
}


int FatalError(Display *disp)
{
    /*
     * Quit(&client);
     * It's already a fatal I/O error, nothing to cleanup.
     */

    exit(0);
}


void Paint_score_start(client_t *pl)
{
    XClearWindow(pl->disp, pl->players);
}


void Paint_score_entry(client_t *pl, int entry_num, char *label_str)
{
    ShadowDrawString(pl, pl->disp, pl->players, pl->gcp,
		     1, 20 + (20 * entry_num),
		     label_str,
		     pl->colors[WHITE].pixel,
		     pl->colors[BLACK].pixel);
}
