/* $Id: client.h,v 3.10 1993/06/19 21:41:32 kenrsc Exp $
 *
 *	This file is part of the XPilot project, written by
 *
 *	    Bjørn Stabell (bjoerns@staff.cs.uit.no)
 *	    Ken Ronny Schouten (kenrsc@stud.cs.uit.no)
 *
 *	Copylefts are explained in the LICENSE file.
 */

#ifndef CLIENT_H
#define CLIENT_H

#include "const.h"
#include "types.h"
#include "keys.h"
#include "dbuff.h"

#define SHOW_HUD_INSTRUMENTS	(1<<0)		    
#define SHOW_HUD_VERTICAL	(1<<1)
#define SHOW_HUD_HORIZONTAL	(1<<2)
#define SHOW_FUEL_METER		(1<<3)
#define SHOW_FUEL_GAUGE		(1<<4)
#define SHOW_TURNSPEED_METER	(1<<5)
#define SHOW_POWER_METER	(1<<6)
#define SHOW_SHIP_NAME		(1<<7)
#define SHOW_SLIDING_RADAR	(1<<8)
#define SHOW_PACKET_SIZE_METER	(1<<10)
#define SHOW_PACKET_DRAW_METER	(1<<11)
#define SHOW_PACKET_LOSS_METER	(1<<12)
#define SHOW_PACKET_DROP_METER	(1<<13)

#define PACKET_LOSS		0
#define PACKET_DROP		1
#define PACKET_DRAW		2

#define MAX_SCORE_OBJECTS	10

typedef struct {
    float	ratio;
    short	id;
    short	team;
    short	score;
    short	life;
    short	mychar;
    short	war_id;
    short	name_width;	/* In pixels */
    short	name_len;	/* In bytes */
    char	name[MAX_CHARS];
} other_t;

typedef struct {
    short	x,		/* Block index */
		y;		/* Block index */
    long	fuel;		/* Amount of fuel available */
} fuelstation_t;

typedef struct {
    short	x,		/* Block index */
		y,		/* Block index */
		id,		/* Id of owner or -1 */
		team;		/* Team this base belongs to */
} homebase_t;

typedef struct {
    short	x,		/* Block index */
		y,		/* Block index */
                dead_time;	/* Frames inactive */
} cannontime_t;

typedef struct {
    short	x,		/* Block index */
		y,		/* Block index */
		dead_time;	/* Frames inactive */
    u_short	damage;		/* Damage to target */
} target_t;

typedef struct {
    short	x,		/* Block index */
		y;		/* Block index */
} checkpoint_t;

typedef struct {
    int		score,
                x,
                y,
                count,
                len;
    char	msg[10],
                hud_msg[MAX_CHARS+10];
} score_object_t;

typedef struct {
    ipos	pos;
    ipos	vel;
    ipos	world;
    ipos	realWorld;
    short	wrappedWorld;
    short	dir;
    short	check;
    short	cloaks;
    short	sensors;
    short	mines;
    short	missiles;
    short	ecms;
    short 	transporters;
    short	extra_shots;
    short	rear_shots;
    short	after_burners;

    short	lock_id;		/* Id of player locked onto */
    short	lock_dir;		/* Direction of lock */
    short	lock_dist;		/* Distance to player locked onto */

    short	self_visible;		/* Are we alive and playing? */
    short	damaged;		/* Damaged by ECM */
    short	destruct;		/* If self destructing */
    short	shutdown_delay;
    short	shutdown_count;

    short	map_point_distance;	/* spacing of navigation points */
    long	control_count;		/* Display control for how long? */
    struct {
	long	sum;			/* Sum of fuel in all tanks */
	long	max;			/* How much fuel can you take? */
	short	current;		/* Number of currently used tank */
	short	num_tanks;		/* Number of tanks */
	long	count;			/* Display fuel for how long? */
	long	l1;			/* Fuel critical level */
	long	l2;			/* Fuel warning level */
	long	l3;			/* Fuel notify level */
    } fuel;

    float	power;			/* Force of thrust */
    float	power_s;		/* Saved power fiks */
    float	turnspeed;		/* How fast player acc-turns */
    float	turnspeed_s;		/* Saved turnspeed */
    float	turnresistance;		/* How much is lost in % */
    float	turnresistance_s;	/* Saved (see above) */

    float	hud_move_fact;		/* scale the hud-movement (speed) */
    float	ptr_move_fact;		/* scale the speed pointer length */
    long	instruments;		/* Instruments on screen (bitmask) */
    int		packet_size;		/* Current frame update packet size */
    int		packet_loss;		/* lost packets per second */
    int		packet_drop;		/* dropped packets per second */
    char	*packet_measure;	/* packet measurement in a second */
    long	packet_loop;		/* start of measurement */
    
    char	lblstr[MAX_CHARS];	/* Label string for player */
    char	name[MAX_CHARS];	/* Nick-name of player */
    char	realname[MAX_CHARS];	/* Real name of player */
    char	servername[MAX_CHARS];	/* Name of server connecting to */
    Display	*disp;			/* Display of player (pointer) */
    short	about_page;		/* Which page is the player on? */
    u_short	team;			/* What team is the player on? */

    u_byte	disp_type;		/* Display type */
#define	DT_NONE			0
#define	DT_HAVE_COLOR		1
#define	DT_HAVE_PLANES		2
#define	DT_IS_DISPLAY		4

    XFontStruct* gameFont;		/* The fonts used in the game */
    XFontStruct* messageFont;
    XFontStruct* scoreListFont;
    XFontStruct* buttonFont;
    XFontStruct* textFont;
    char	gameFontName[FONT_LEN];	/* The fonts used in the game */
    char	messageFontName[FONT_LEN];
    char	scoreListFontName[FONT_LEN];
    char	buttonFontName[FONT_LEN];
    char	textFontName[FONT_LEN];

    GC		gc;			/* GC for the game area */
    GC		gcm;			/* GC for messages in the game area */
    GC		gcr;			/* GC for the radar */
    GC		gcb;			/* GC for the buttons */
    GC		gcp;			/* GC for the player list */
    GC		gctxt;			/* GC for the info/help text */

    Window	top;			/* Top-level window (topshell) */
    Window	draw;			/* Main play window */
    Pixmap	p_draw;			/* Saved pixmap for the drawing */
					/* area (monochromes use this) */
    Window	radar;			/* Radar window */
    Window	players;		/* Player list window */
    Pixmap	p_radar, s_radar;	/* Pixmaps for the radar (implements */
					/* the planes hack on the radar for */
					/* monochromes) */
    long	dpl_1[2], dpl_2[2];	/* Used by radar hack */
    Window	quit_b;			/* Quit button */
    Window	help_b;			/* Help window button */
    Window	about_b;		/* About button */
    Window	help_w;			/* Help window */
    Window	about_w;		/* About window */
    Window	about_close_b;		/* About window's close button */
    Window	about_next_b;		/* About window's next button */
    Window	about_prev_b;		/* About window's previous button */
    Window	help_close_b;		/* Help window's close button */
    XColor	colors[4];		/* Colors */
    Colormap	colormap;		/* Private colormap */
    bool	gotFocus;

    dbuff_state_t   *dbuf_state;	/* Holds current dbuff state */

#ifdef SCROLL
    char	scroll[MAX_SCROLL_LEN]; /* Scrolling string */
    int		scroll_len;		/* Scrolling string length */
#endif

    struct _keyDefs {
	KeySym	keysym;			/* Keysym-to-action array */
	keys_t	key;
    } keyDefs[MAX_KEY_DEFS];

    int		rplay_fd;		/* rplay UDP socket fd */
    other_t	*self;			/* player info */

    char	*mine_draw;		/* formula how to draw mines */
} client_t;

extern client_t		client;

int Fuel_by_pos(int x, int y);
int Target_alive(int x, int y, int *damage);
int Handle_fuel(int ind, int fuel);
int Cannon_dead_time_by_pos(int x, int y);
int Handle_cannon(int ind, int dead_time);
int Handle_target(int num, int dead_time, int damage);
int Base_team_by_pos(int x, int y);
int Base_id_by_pos(int x, int y);
int Handle_base(int id, int ind);
int Check_pos_by_index(int ind, int *xp, int *yp);
int Check_index_by_pos(int x, int y);
other_t *Other_by_id(int id);
int Handle_leave(int id);
int Handle_player(int id, int team, int mychar, char *name);
int Handle_score(int id, int score, int life);
int Handle_score_object(int score, int x, int y, char *msg);
int Handle_war(int robot_id, int killer_id);
void Client_score_table(void);
int Client_init(char *server);
int Client_setup(void);
void Client_cleanup(void);
int Client_start(void);
int Client_power(void);
int Client_fd(void);
int Client_input(void);
void Client_flush(void);
void Client_sync(void);
dbuff_state_t *start_dbuff(client_t *pl, Display *display, Colormap cmap,
			   unsigned long planes, XColor *colors);
void dbuff_switch(client_t *pl, dbuff_state_t *state);
void end_dbuff(client_t *pl, dbuff_state_t *state);

#endif

