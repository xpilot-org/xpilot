/* $Id: xinit.c,v 3.11 1993/06/22 18:05:56 bjoerns Exp $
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
#include <limits.h>

#include "version.h"
#include "icon.h"
#include "client.h"
#include "paint.h"
#include "draw.h"
#include "xinit.h"
#include "bit.h"

#ifndef	lint
static char sourceid[] =
    "@(#)$Id: xinit.c,v 3.11 1993/06/22 18:05:56 bjoerns Exp $";
#endif

/*
 * Globals.
 */
static XFontStruct	*font;
static message_t	*MsgBlock;
extern message_t	*Msg[];
extern int		RadarHeight;
int			ButtonHeight;

Atom	ProtocolAtom, KillAtom;

static char	*keyHelpList = NULL, *keyHelpDesc = NULL;
static int	buttonColor, windowColor;
static int	KeyDescOffset;

#ifndef NO_ROTATING_DASHES
char dashes[NUM_DASHES] = { 8, 4 };
#endif

/* How far away objects should be placed from each other etc... */
#define BORDER	10
#define BTN_BORDER 4

/* Information window dimensions */
#define ABOUT_WINDOW_WIDTH	440
#define ABOUT_WINDOW_HEIGHT	500


static void createAboutWindow();
static void createHelpWindow();


/*
 * Set specified font for that GC.
 * Return font that is used for this GC, even if setting a new
 * font failed (return default font in that case).
 */
XFontStruct* Set_font(Display* dpy, GC gc, char* fontName)
{
    XFontStruct*	font;

    if ((font = XLoadQueryFont(dpy, fontName)) == NULL) {
	error("Couldn't find font '%s', using default font", fontName);
	font = XQueryFont(dpy, XGContextFromGC(gc));
    } else
	XSetFont(dpy, gc, font->fid);

    return font;
}


/*
 * The following function initializes a player window.
 * It returns 0 if the initialization was successful, 
 * or -1 if it couldn't initialize the double buffering routine.
 */
int Init_window()
{
    int			i, p, values;
    XGCValues		xgc;
    char		msg[256];


    /*
     * Get misc. display info.
     */
    disp_type = DT_IS_DISPLAY;
    if (HavePlanes(disp))
	SET_BIT(disp_type, DT_HAVE_PLANES | DT_HAVE_COLOR);


    /*
     * Initializes colors.
     */
    colors[BLACK].red	= 0; 
    colors[BLACK].green	= 0; 
    colors[BLACK].blue	= 0; 
    colors[WHITE].red	= 65535;
    colors[WHITE].green	= 65535;
    colors[WHITE].blue	= 65535;
    colors[BLUE].red	= 10000;
    colors[BLUE].green	= 30000;
    colors[BLUE].blue	= 65535;
    colors[RED].red		= 65535;
    colors[RED].green	= 15000;
    colors[RED].blue	= 10000;
    colormap		= NULL;


    /*
     * Initializes the double buffering routine.
     */
    dbuf_state = start_dbuff(disp,
			     DefaultColormap(disp,
					     DefaultScreen(disp)),
			     BIT(disp_type, DT_HAVE_COLOR)
			     ? COLOR_SWITCH : PIXMAP_COPY,
			     BIT(disp_type, DT_HAVE_COLOR) ? 2 : 1,
			     colors);

    if (dbuf_state == NULL) {

	error("Short of colors, creating private cmap for '%s'", name);
	/*
	 * Create a private colormap if we can't allocate enough colors.
	 */
	colormap = XCreateColormap(disp, DefaultRootWindow(disp),
				   DefaultVisual(disp,
						 DefaultScreen(disp)),
				   AllocNone);
	/*
	 * Try to initialize the double buffering again.
	 */
	dbuf_state = start_dbuff(disp, colormap,
				 BIT(disp_type, DT_HAVE_COLOR)
				 ? COLOR_SWITCH : PIXMAP_COPY,
				 BIT(disp_type, DT_HAVE_COLOR) ? 2 : 1,
				 colors);
    }

    if (dbuf_state == NULL) {
	/* Can't setup double buffering */
	return -1;
    }


    /*
     * Create toplevel window (we need this first so that we can create GCs)
     */
    top = XCreateSimpleWindow(disp, DefaultRootWindow(disp), 0, 0,
			      1026, 768, 0, 0, colors[WHITE].pixel);
    if (colormap)
	XSetWindowColormap(disp, top, colormap);


    /*
     * Creates and initializes the graphic contexts.
     */
    xgc.line_width = 0;
    xgc.line_style = LineSolid;
    xgc.cap_style = CapButt;
    xgc.join_style = JoinMiter;		/* I think this is fastest, is it? */
    xgc.graphics_exposures = False;
    values
	= GCLineWidth|GCLineStyle|GCCapStyle|GCJoinStyle|GCGraphicsExposures;

    messageGC
	= XCreateGC(disp, top, values, &xgc);
    radarGC
	= XCreateGC(disp, top, values, &xgc);
    buttonGC
	= XCreateGC(disp, top, values, &xgc);
    ratingListGC
	= XCreateGC(disp, top, values, &xgc);
    textGC
	= XCreateGC(disp, top, values, &xgc);
    gc
	= XCreateGC(disp, top, values, &xgc);
    XSetBackground(disp, gc, colors[BLACK].pixel);
    XSetDashes(disp, gc, 0, dashes, NUM_DASHES);


    /*
     * Set fonts
     */
    gameFont
	= Set_font(disp, gc, gameFontName);
    messageFont
	= Set_font(disp, messageGC, messageFontName);
    ratingListFont
	= Set_font(disp, ratingListGC, ratingListFontName);
    buttonFont
	= Set_font(disp, buttonGC, buttonFontName);
    textFont
	= Set_font(disp, textGC, textFontName);

    XSetState(disp, gc,
	      WhitePixel(disp, DefaultScreen(disp)),
	      BlackPixel(disp, DefaultScreen(disp)),
	      GXcopy, AllPlanes);
    XSetState(disp, radarGC,
	      WhitePixel(disp, DefaultScreen(disp)),
	      BlackPixel(disp, DefaultScreen(disp)),
	      GXcopy, AllPlanes);
    XSetState(disp, messageGC,
	      WhitePixel(disp, DefaultScreen(disp)),
	      BlackPixel(disp, DefaultScreen(disp)),
	      GXcopy, AllPlanes);
    XSetState(disp, buttonGC,
	      WhitePixel(disp, DefaultScreen(disp)),
	      BlackPixel(disp, DefaultScreen(disp)),
	      GXcopy, AllPlanes);
    XSetState(disp, ratingListGC,
	      WhitePixel(disp, DefaultScreen(disp)),
	      BlackPixel(disp, DefaultScreen(disp)),
	      GXcopy, AllPlanes);

    
    if (BIT(disp_type, DT_HAVE_PLANES))
	XSetPlaneMask(disp, gc, dbuf_state->drawing_planes);


    /*
     * A little hack that enables us to draw on both sets of double buffering
     * planes at once.
     */
    for (p=0; p<2; p++) {
	dpl_1[p] = dpl_2[p] = 0;

	for (i=0; i<32; i++)
	    if (!((1<<i)&dbuf_state->masks[p]))
		if (dpl_1[p])
		    dpl_2[p] = 1<<i;
		else
		    dpl_1[p] = 1<<i;
    }


    /*
     * Creates the windows.
     */
    if (BIT(disp_type, DT_HAVE_COLOR)) {
	windowColor = BLUE;
	buttonColor = RED;
    } else {
	buttonColor = BLACK;
	windowColor = BLACK;
    }

    draw = XCreateSimpleWindow(disp, top, 258, 0,
			       768, 768, 0, 0, colors[BLACK].pixel);
    radar = XCreateSimpleWindow(disp, top, 0, 0,
				256, RadarHeight, 0, 0,
				colors[BLACK].pixel);

    /* Create buttons */
#define BUTTON_WIDTH	84
    ButtonHeight
	= buttonFont->ascent + buttonFont->descent + 2*BTN_BORDER;

    quit_b
	= XCreateSimpleWindow(disp, top,
			      1 + 0*BUTTON_WIDTH, RadarHeight+1,
			      BUTTON_WIDTH, ButtonHeight, 0, 0,
			      colors[buttonColor].pixel);
    about_b
	= XCreateSimpleWindow(disp, top,
			      2 + 1*BUTTON_WIDTH, RadarHeight+1,
			      BUTTON_WIDTH, ButtonHeight, 0, 0,
			      colors[buttonColor].pixel);
    help_b
	= XCreateSimpleWindow(disp, top,
			      3 + 2*BUTTON_WIDTH, RadarHeight+1,
			      BUTTON_WIDTH, ButtonHeight, 0, 0,
			      colors[buttonColor].pixel);

    /* Create score list window */
    players
	= XCreateSimpleWindow(disp, top, 0, RadarHeight+ButtonHeight+2,
			      256, 768 - (RadarHeight - ButtonHeight - 2),
			      0, 0,
			      colors[windowColor].pixel);

    /* Create information windows */
    createAboutWindow();
    createHelpWindow();


    /*
     * Selecting events the we can handle.
     */
    XSelectInput(disp, top,
		 KeyPressMask | KeyReleaseMask
		 | FocusChangeMask | StructureNotifyMask);
    XSelectInput(disp, quit_b,
		 ExposureMask | ButtonPressMask | ButtonReleaseMask);
    XSelectInput(disp, about_close_b,
		 ExposureMask | ButtonPressMask | ButtonReleaseMask);
    XSelectInput(disp, help_close_b,
		 ExposureMask | ButtonPressMask | ButtonReleaseMask);
    XSelectInput(disp, about_next_b,
		 ExposureMask | ButtonPressMask | ButtonReleaseMask);
    XSelectInput(disp, about_prev_b,
		 ExposureMask | ButtonPressMask | ButtonReleaseMask);
    XSelectInput(disp, about_b,
		 ButtonPressMask | ButtonReleaseMask| ExposureMask);
    XSelectInput(disp, help_b,
		 ButtonPressMask | ButtonReleaseMask | ExposureMask);
    XSelectInput(disp, about_w, ExposureMask);
    XSelectInput(disp, help_w, ExposureMask);
    XSelectInput(disp, radar, ExposureMask);
    XSelectInput(disp, players, ExposureMask);
    XSelectInput(disp, draw, 0);


    /*
     * Initialize miscellaneous window hints and properties.
     */
    {
	extern char	**Argv;
	extern int	Argc;
	XClassHint	xclh;
	XWMHints	xwmh;
	XSizeHints	xsh;

	xwmh.flags	   = InputHint|StateHint|IconPixmapHint; 
	xwmh.input	   = True;
	xwmh.initial_state = NormalState;
	xwmh.icon_pixmap   = XCreateBitmapFromData(disp, top,
						   (char *)icon_bits,
						   icon_width, icon_height);

	xsh.flags = (PPosition|PSize|PMinSize|PMaxSize|PBaseSize);
	xsh.width = xsh.base_width = xsh.min_width = xsh.max_width = 1026;
	xsh.height = xsh.base_height = xsh.min_height = xsh.max_height = 768;
	xsh.x = (DisplayWidth(disp, DefaultScreen(disp))
		 - xsh.width) /2;
	xsh.y = (DisplayHeight(disp, DefaultScreen(disp))
		 - xsh.height) /2;

	xclh.res_name = NULL;	/* NULL: Automatically uses Argv[0], */
	xclh.res_class = "XPilot"; /* stripped of directory prefixes. */

	/*
	 * Set the above properties.
	 */
	XSetWMProperties(disp, top, NULL, NULL, Argv, Argc,
			 &xsh, &xwmh, &xclh);

	/*
	 * Now initialize icon and window title name.
	 */
	sprintf(msg,
		"Successful connection to server at \"%s\".", servername);
	XStoreName(disp, top, msg);

	sprintf(msg, "%s:%s", name, servername);
	XSetIconName(disp, top, msg);

	/*
	 * Specify IO error handler and the WM_DELETE_WINDOW atom in
	 * an attempt to catch 'nasty' quits.
	 */
	ProtocolAtom = XInternAtom(disp, "WM_PROTOCOLS", False);
	KillAtom = XInternAtom(disp, "WM_DELETE_WINDOW", False);
	XSetWMProtocols(disp, top, &KillAtom, 1);
	XSetIOErrorHandler(FatalError);
    }


    /*
     * Initialize misc. pixmaps if this is monochrome.
     */
    if (!BIT(disp_type, DT_HAVE_PLANES)) {
	p_radar = XCreatePixmap(disp, radar, 256, RadarHeight, 1);
	s_radar = XCreatePixmap(disp, radar, 256, RadarHeight, 1);
	p_draw  = XCreatePixmap(disp, draw, 768, 768, 1);
    }
    else {
	if (BIT(instruments, SHOW_SLIDING_RADAR) != 0) {
	    s_radar = XCreatePixmap(disp, radar,
				    256, RadarHeight,
				    DefaultDepth(disp,
						 DefaultScreen(disp)));
	} else {
	    s_radar = radar;
	}
	p_radar = s_radar;
	p_draw = draw;
    }

    XAutoRepeatOff(disp);	/* We don't want any autofire, yet! */


    /*
     * Maps the windows, makes the visible. Voila!
     */
    XMapWindow(disp, top);
    XMapWindow(disp, draw);
    XMapWindow(disp, radar);
    XMapWindow(disp, quit_b);
    XMapWindow(disp, about_b);
    XMapWindow(disp, help_b);
    XMapWindow(disp, players);


    XSync(disp, False);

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


void ShadowDrawString(Display* dpy, Window w, GC gc,
		      int x, int y, char* str, Pixel fg, Pixel bg)
{
    if (HaveColor(dpy)) {
	XSetForeground(dpy, gc, bg);
	XDrawString(dpy, w, gc, x+1, y+1, str, strlen(str));
	x--; y--;
    }
    XSetForeground(dpy, gc, fg);
    XDrawString(dpy, w, gc, x, y, str, strlen(str));
}


/*
 * General text formatting routine,
 * will wrap around if necessary at whitespaces.
 */
void DrawShadowText(Display* dpy, Window w, GC gc,
		    int x_border, int y_start,
		    char *str, Pixel fg, Pixel bg)
{
    XFontStruct*	font = XQueryFont(dpy, XGContextFromGC(gc));
    int			y, x;
    XWindowAttributes	wattr;

    if (str==NULL || *str=='\0')
	return;

    /* Get width of window */
    XGetWindowAttributes(dpy, w, &wattr);

    /* Start position */
    x = x_border;
    y = y_start + font->ascent;

    do {
	char word[LINE_MAX];
	int wordLen, i;

	for (i=0; *str && !isspace(*str) && i < LINE_MAX-1; str++, i++)
	    word[i] = *str;
	word[i] = '\0';

	/* Word length in pixels */
	wordLen = XTextWidth(font, word, i);

	/* We need a linebreak? */
	if (x + wordLen > wattr.width - BORDER) {
	    x = x_border;
	    y += font->ascent + font->descent + 1;
	}

	/* Draw word and move cursor to point to after this word */
	ShadowDrawString(dpy, w, gc, x, y, word, fg, bg);
	x += wordLen;

	/* Handle whitespace */
	for (; isspace(*str); str++)
	    switch (*str) {
		/* New paragraph */
	    case '\n':
		x = x_border;
		y += font->ascent + font->descent + 1;
		break;

		/* Just a space */
	    default:
		x += XTextWidth(font, " ", 1);
		break;
	    }
    } while (*str != '\0');
}


#define NUM_ABOUT_PAGES	2

void Expose_about_window()
{
    XClearWindow(disp, about_w);

    switch (about_page) {
    case 0:
	DrawShadowText(disp, about_w, textGC,
	BORDER, BORDER,
	"ABOUT XPILOT\n"
	"\n"
	"XPilot is still not a finished product, so please apology for "
	"any bugs etc.  However, if you find any, we would greatly "
	"appreciate that you reported to us.\n"
	"\n"
	"New versions are continuously being developed, but at a random "
	"rate.  Currently, this isn't very fast at all, mainly due to the "
	"mandatory work in conjunction with our studies (really!!).\n"
	"\n"
	"For more info, read the man pages for xpilot(6) and xpilots(6).\n"
	"\n"
	"Good luck as a future xpilot,\n"
	"Bjørn Stabell & Ken Ronny Schouten",
	colors[WHITE].pixel, colors[BLACK].pixel);
	break;
    case 1:
	DrawShadowText(disp, about_w, textGC,
	BORDER, BORDER,
	"GAME OBJECTIVE\n"
	"\n"
	"The primary goal of the game is to collect points by "
	"destroying friends and cannons with your guns.\n"
	"\n"
	"Another important task is to refuel your ship.  This is "
	"vital because your engine, radar, guns and shields all "
	"require fuel.  Some even work better the more fuel you "
	"have aboard (mainly the radar).\n"
	"\n"
	"Scattered around the world you will find some stationary "
	"objects resembling red triangles.  These are bonus items "
	"that may help you in a multitude of ways; first, the most "
	"normal item, is the fuel-packs labeled F, then there are "
	"smart missiles labeled S, wide angle shots labeled W, and "
	"lastly you may by lucky enough to find a cloaking device "
	"labeled, you guessed it, C.",
	colors[WHITE].pixel, colors[BLACK].pixel);
	break;
    default:
	error("Unkown page number %d\n", about_page);
	break;
    }
}


static void createAboutWindow()
{
    const int	windowWidth = ABOUT_WINDOW_WIDTH,
    		buttonWindowHeight = 2*BTN_BORDER
		    + buttonFont->ascent + buttonFont->descent,
		windowHeight = ABOUT_WINDOW_HEIGHT;
    int		textWidth;

    about_w
	= XCreateSimpleWindow(disp, draw,
			      FULL/2 - windowWidth/2, FULL/2 - windowHeight/2,
			      windowWidth, windowHeight,
			      5, colors[WHITE].pixel, 
			      colors[windowColor].pixel);


    textWidth = XTextWidth(buttonFont, "CLOSE", 5);
    about_close_b
	= XCreateSimpleWindow(disp, about_w,
			      BORDER, (windowHeight - BORDER
				       - buttonWindowHeight - 4),
			      2*BTN_BORDER + textWidth,
			      buttonWindowHeight,
			      0, 0,
			      colors[buttonColor].pixel);

    textWidth = XTextWidth(buttonFont, "NEXT", 4);
    about_next_b
	= XCreateSimpleWindow(disp, about_w,
			      windowWidth/2 - BTN_BORDER - textWidth/2,
			      windowHeight - BORDER - buttonWindowHeight - 4,
			      2*BTN_BORDER + textWidth, buttonWindowHeight,
			      0, 0,
			      colors[buttonColor].pixel);
    textWidth = XTextWidth(buttonFont, "PREV", 4);
    about_prev_b
	= XCreateSimpleWindow(disp, about_w,
			      windowWidth - BORDER - 2*BTN_BORDER - textWidth,
			      windowHeight - BORDER - buttonWindowHeight - 4,
			      2*BTN_BORDER + textWidth, buttonWindowHeight,
			      0, 0,
			      colors[buttonColor].pixel);
}


static void createHelpWindow()
{
    const int buttonWindowHeight
	= 2*BTN_BORDER + buttonFont->ascent + buttonFont->descent;
    int windowWidth=0, windowHeight=0, maxKeyNameLen=0, maxKeyDescLen=0;

    char* Get_keyhelpstring(key_t);

    if (keyHelpList == NULL) {
	int	sizeList = 1, sizeDesc = 1, i = 0;

	/*
	 * Make sure the strings are empty and null terminated.
	 */
	keyHelpList = malloc(1);
	keyHelpList[0] = '\0';
	keyHelpDesc = malloc(1);
	keyHelpDesc[0] = '\0';

	/*
	 * Build the key help string, and while we're at it find
	 * the extent (physical :) of the text.
	 */
	for (i = 0; i < MAX_KEY_DEFS && keyDefs[i].key; i++) {
	    int len;
	    char* str;

	    /*
	     * Key name
	     */
	    str = XKeysymToString(keyDefs[i].keysym);
	    sizeList += strlen(str) + 1;
	    keyHelpList = realloc(keyHelpList, sizeList);
	    strcat(keyHelpList, str);
	    keyHelpList[sizeList-2] = '\n';
	    keyHelpList[sizeList-1] = '\0';

	    /* Store longest keysym name */
	    len = XTextWidth(textFont, str, strlen(str));
	    if (len > maxKeyNameLen)
		maxKeyNameLen = len;

	    /*
	     * Description of action invoked for this key
	     */
	    str = Get_keyhelpstring(keyDefs[i].key);
	    sizeDesc += strlen(str) + 1;
	    keyHelpDesc = realloc(keyHelpDesc, sizeDesc);
	    strcat(keyHelpDesc, str);
	    keyHelpDesc[sizeDesc-2] = '\n';
	    keyHelpDesc[sizeDesc-1] = '\0';

	    /* Store longest desc */
	    len = XTextWidth(textFont, str, strlen(str));
	    if (len > maxKeyDescLen)
		maxKeyDescLen = len;

	    windowHeight += textFont->ascent + textFont->descent + 1;
	}
    }

    /*
     * Now calculate window dimensions and the offset we need to
     * put the description (the x coordinate it should begin on).
     */
    windowHeight += buttonWindowHeight + 4 + 3*BORDER;
    windowWidth = 4*BORDER + maxKeyNameLen + maxKeyDescLen;
    KeyDescOffset = 3*BORDER + maxKeyNameLen;

    /*
     * Create main window.
     */
    help_w
	= XCreateSimpleWindow(disp, DefaultRootWindow(disp),
			      0, 0,
			      windowWidth, windowHeight,
			      2, colors[WHITE].pixel,
			      colors[BLUE].pixel);
    XStoreName(disp, help_w, "XPilot - key reference");
    XSetIconName(disp, help_w, "XPilot/keys");

    /*
     * Create buttons.
     */
    help_close_b = XCreateSimpleWindow(disp, help_w,
					   BORDER, (windowHeight - BORDER
						    - buttonWindowHeight - 4),
					   (XTextWidth(buttonFont,
						       "CLOSE", 5)
					   + 2*BTN_BORDER),
					   buttonWindowHeight,
					   0, 0,
					   colors[buttonColor].pixel);
}

    
void Expose_help_window()
{
    XClearWindow(disp, help_w);

    DrawShadowText(disp, help_w, textGC,
		   BORDER, BORDER, keyHelpList,
		   colors[WHITE].pixel, colors[BLACK].pixel);
    DrawShadowText(disp, help_w, textGC,
		   KeyDescOffset, BORDER, keyHelpDesc,
		   colors[WHITE].pixel, colors[BLACK].pixel);
}


void Expose_button_window(int color, Window w)
{
    if (BIT(disp_type, DT_HAVE_COLOR)) {
	XWindowAttributes	wattr;			/* Get window height */
	XGetWindowAttributes(disp, w, &wattr);	/* and width */

	XSetForeground(disp, buttonGC, colors[color].pixel);
	XFillRectangle(disp, w, buttonGC, 0, 0, wattr.width, wattr.height);
	XSetForeground(disp, buttonGC, colors[WHITE].pixel);
    } else
	XClearWindow(disp, w);

    if (w == quit_b)
	ShadowDrawString(disp, w, buttonGC,
			 (BUTTON_WIDTH
			  - XTextWidth(buttonFont, "QUIT", 4)) / 2,
			 BTN_BORDER + buttonFont->ascent,
			 "QUIT",
			 colors[WHITE].pixel, colors[BLACK].pixel);

    if (w == about_b)
	ShadowDrawString(disp, w, buttonGC,
			 (BUTTON_WIDTH
			  - XTextWidth(buttonFont, "ABOUT", 5)) / 2,
			 BTN_BORDER + buttonFont->ascent,
			 "ABOUT", 
			 colors[WHITE].pixel, colors[BLACK].pixel);
    if (w == about_close_b)
	ShadowDrawString(disp, w, buttonGC,
			 BTN_BORDER, buttonFont->ascent + BTN_BORDER,
			 "CLOSE",
			 colors[WHITE].pixel, colors[BLACK].pixel);
    if (w == about_next_b)
	ShadowDrawString(disp, w, buttonGC,
			 BTN_BORDER, buttonFont->ascent + BTN_BORDER,
			 "NEXT",
			 colors[WHITE].pixel, colors[BLACK].pixel);
    if (w == about_prev_b)
	ShadowDrawString(disp, w, buttonGC,
			 BTN_BORDER, buttonFont->ascent + BTN_BORDER,
			 "PREV",
			 colors[WHITE].pixel, colors[BLACK].pixel);

    if (w == help_b)
	ShadowDrawString(disp, w, buttonGC,
			 (BUTTON_WIDTH
			  - XTextWidth(buttonFont, "KEYS", 4)) / 2,
			 BTN_BORDER + buttonFont->ascent,
			 "KEYS",
			 colors[WHITE].pixel, colors[BLACK].pixel);
    if (w == help_close_b)
	ShadowDrawString(disp, w, buttonGC,
			 BTN_BORDER, buttonFont->ascent + BTN_BORDER,
			 "CLOSE",
			 colors[WHITE].pixel, colors[BLACK].pixel);
}


void About(Window w)
{
    if (w == about_b) {
	XMapWindow(disp, about_w);
	XMapSubwindows(disp, about_w);
    } else if (w == about_close_b) {
	about_page = 0;
	Expose_button_window(RED, about_b);
	XUnmapSubwindows(disp, about_w);
	XUnmapWindow(disp, about_w);
    } else if (w == about_next_b) {
	Expose_button_window(RED, about_next_b);
	about_page++;
	if (about_page == NUM_ABOUT_PAGES)
	    about_page = 0;
	Expose_about_window();
    } else if (w == about_prev_b) {
	Expose_button_window(RED, about_prev_b);
	about_page--;
	if (about_page == -1)
	    about_page = NUM_ABOUT_PAGES-1;
	Expose_about_window();
    }
}


void Help(Window w)
{
    if (w == help_b) {
	XMapWindow(disp,help_w);
	XMapSubwindows(disp, help_w);
    } else if (w == help_close_b) {
	Expose_button_window(RED, help_b);
	XUnmapSubwindows(disp, help_w);
	XUnmapWindow(disp,help_w);
    }
}


/*
 * Cleanup player structure, close the display etc.
 */
void Quit()
{
    if (disp != NULL) {
	XAutoRepeatOn(disp);
	if (quit_b) {
	    Expose_button_window(RED, quit_b);
	    quit_b = 0;
	}
	if (dbuf_state) {
	    end_dbuff(dbuf_state);
	    dbuf_state = NULL;
	}
	if (colormap) {
	    XFreeColormap(disp, colormap);
	    colormap = NULL;
	}
	XCloseDisplay(disp);
	disp = NULL;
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
