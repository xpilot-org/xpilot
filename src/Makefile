#
# Set the version number here so that we can we use it when installing
# the binaries in the destination directory.
#
VERSION=3.0naughtPL0

#
# Flags for Apollo's running Domain/OS 10.4 and using Apollo's C compiler 6.9.
# Note that you MUST specify `-W0,-natural' to the Apollo C compiler.
# Boy, did that cost me a *lot* of trouble to discover ... (Bert Gijsbers).
# Apollo's don't need any of the normal system libraries as they are shared :)
#
APOLLO_CFLAGS = $(DEFINES) -D_APOLLO_SOURCE -D_MATH_BUILTINS -W0,-natural -A cpu,mathlib
APOLLO_OPT = -O
APOLLO_DEBUG = -g
APOLLO_MLIB =
APOLLO_XLIB =
#
# Flags for the HP Precision Architecture.
# We don't use +w1 as the XPilot source contains too much to complain about.
#
HPPA_CFLAGS = $(DEFINES) -Aa -D_HPUX_SOURCE +ESlit +w2 -z
#HPPA_OPT = +O3 +OS
HPPA_OPT = -O -L/usr/lib/X11R5
HPPA_DEBUG = -g
HPPA_PROF = -G
HPPA_XLIB = -lX11
HPPA_MLIB = -lm

INSTALLDIR=/mcb/games/xpilot/bin

#
# DEFINES should be used for program specific defines.
# Currently supported flags are:
#
#  LIMIT_ACCESS    - extremely local, cannot be used without modification.
#  LOG             - try to log every server start
#  SCROLL          - scroll a message in the window title, this is intended
#                    for you people who really wanna burn CPU cycles.
#  DRAW_GRAV_VECTORS   - slows the game down to an unbearable speed, you
#                        might try it once, the effect is quite ... er...
#  TURN_THRUST     - makes turning look a bit more, er... stupid actually!
#  CHEAT           - define this for fun, but don't make it a habit... :)
#  SILENT          - makes the server real silent.
#
# You should also set these appropriately (see config.h):
#
#  LOCALGURU           - define to the person in charge of xpilot on this site.
#  LIBDIR              - define to where you want the help-files etc.
#                        (HELPFILE, MOTDFILE, LOGFILE and MAPDIR)
#  XHOST               - Do and xhost +serverhost and xhost -serverhost if
#                        the server couldn't open your display. (see config.h)
#  UPDATES_PR_FRAME=1  - number of 'ticks' per drawing (1 is default).
#
DEFINES = -DLOG

#
# Uncomment this line if your system doesn't have usleep().
# Note that systems that do have usleep may want to use this
# version too, because it may be faster :-)
#
USLEEP_OBJ = usleep.o

#
# Uncomment this line if you don't have strcasecmp() (case insensitive compare)
#
# STRCASECMP_OBJ = strcasecmp.o */

#
# Server program, xpilots...
#
OBJS1 = server.o event.o map.o math.o cmdline.o net.o netserver.o \
        play.o player.o rules.o update.o collision.o error.o frame.o \
        robot.o option.o socklib.o timer.o $(USLEEP_OBJ) $(STRCASECMP_OBJ)
SRCS1 = server.c event.c map.c math.c cmdline.c net.c netserver.c \
        play.c player.c rules.c update.c collision.c error.c frame.c \
        robot.c option.c socklib.c timer.c

#
# Client program, xpilot...
#
OBJS2 = xpilot.o client.o join.o net.o netclient.o paint.o dbuff.o xinit.o \
		default.o math.o xevent.o syslimit.o error.o socklib.o $(USLEEP_OBJ)
SRCS2 = xpilot.c client.c join.c net.c netclient.c paint.c dbuff.c xinit.c \
		default.c math.c xevent.c syslimit.c error.c socklib.c

all:
	@echo "Please specify the system you are building for."

apollo:
	@make targets "CFLAGS=$(APOLLO_CFLAGS) $(APOLLO_OPT)" "MLIB=$(APOLLO_MLIB)" "XLIB=$(APOLLO_XLIB)"

apollo-debug:
	@make targets "CFLAGS=$(APOLLO_CFLAGS) $(APOLLO_DEBUG)" "MLIB=$(APOLLO_MLIB)"

hppa:
	@make targets "CFLAGS=$(HPPA_CFLAGS) $(HPPA_OPT)" "MLIB=$(HPPA_MLIB)" "XLIB=$(HPPA_XLIB)"

hppa-debug:
	@make targets "CFLAGS=$(HPPA_CFLAGS) $(HPPA_DEBUG)" "MLIB=$(HPPA_MLIB)" "XLIB=$(HPPA_XLIB)"

hppa-prof:
	@make targets "CFLAGS=$(HPPA_CFLAGS) $(HPPA_OPT) $(HPPA_PROF)" "MLIB=$(HPPA_MLIB)" "XLIB=$(HPPA_XLIB)"

targets: xpilot xpilots

xpilots: $(OBJS1)
	rm -f xpilots
	$(CC) $(CFLAGS) -o $@ $(OBJS1) $(MLIB)

xpilot: $(OBJS2)
	rm -f xpilot
	$(CC) $(CFLAGS) -o $@ $(OBJS2) $(XLIB) $(MLIB)

install:
	@echo "Specify either install-apollo or install-hppa"

install-apollo: apollo
	cp xpilot $(INSTALLDIR)/xpilot-$(VERSION).apollo
	cp xpilots $(INSTALLDIR)/xpilots-$(VERSION).apollo

install-hppa: hppa
	cp xpilot $(INSTALLDIR)/xpilot-$(VERSION).hppa
	cp xpilots $(INSTALLDIR)/xpilots-$(VERSION).hppa

install-apollo-debug: apollo-debug install-apollo

install-hppa-debug: hppa-debug install-hppa

backup-apollo:
	rm -f ../ap/*.o ../ap/xpilot ../ap/xpilots
	mv *.o xpilot xpilots ../ap/.

backup-hppa:
	rm -f ../hp/*.o ../hp/xpilot ../hp/xpilots
	mv *.o xpilot xpilots ../hp/.

restore-apollo:
	rm -f *.o xpilot xpilots
	mv ../ap/*.o ../ap/xpilot ../ap/xpilots .

restore-hppa:
	rm -f *.o xpilot xpilots
	mv ../hp/*.o ../hp/xpilot ../hp/xpilots .

clean:
	rm -f $(OBJS1) $(OBJS2) xpilot xpilots

ctags:
	ctags *.h *.c

client.o dbuff.o default.o join.o paint.o xevent.o xinit.o: client.h
client.o netclient.o netserver.o paint.o xevent.o: setup.h
