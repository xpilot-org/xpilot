/* $Id: caudio.c,v 3.2 1993/06/28 16:24:52 bjoerns Exp $
 *
 *	This file is part of the XPilot project, written by
 *
 *	    Bjørn Stabell (bjoerns@staff.cs.uit.no)
 *	    Ken Ronny Schouten (kenrsc@stud.cs.uit.no)
 *	    Bert Gijsbers (bert@mc.bio.uva.nl)
 *
 *	Copylefts are explained in the LICENSE file.
 *
 *	This piece of code was provided by Greg Renda (greg@ncd.com).
 */
/*
 * client audio
 */

#ifdef SOUND

#define SOUNDDIR LIBDIR "sound/"

#define _CAUDIO_C_

#include <stdio.h>
#include <string.h>
#include "config.h"
#include "types.h"
#include "audio.h"
#include "client.h"

static int	audioEnabled;

static struct {
    char	*filename;
    void	*private;
} table[MAX_SOUNDS];


void audioInit(char *display)
{
    FILE           *fp;
    char            buf[256], *file, *sound;
    int             i;

    if (!maxVolume || !(fp = fopen(sounds, "r")))
	return;

    while (fgets(buf, sizeof(buf), fp)) {
	/* ignore comments */
	if (*buf == '\n' || *buf == '#')
	    continue;

	sound = strtok(buf, " \t");
	file = strtok(NULL, " \t\n");

	for (i = 0; i < MAX_SOUNDS; i++)
	    if (!strcmp(sound, soundNames[i])) {
		if (*file == '/')
		    table[i].filename = strdup(file);
		else if (table[i].filename =
			 (char *)malloc(strlen(SOUNDDIR) + strlen(file) + 1)) {
		    strcpy(table[i].filename, SOUNDDIR);
		    strcat(table[i].filename, file);
		}
		break;
	    }

	if (i == MAX_SOUNDS)
	    fprintf(stderr, "Unknown sound '%s' (ignored)\n", sound);
    }

    fclose(fp);

    audioEnabled = !audioDeviceInit(display);
}

void audioEvents()
{
    if (audioEnabled)
	audioDeviceEvents();
}

int Handle_audio(int type, int volume)
{
    if (!audioEnabled || !table[type].filename)
	return 0;

    if (!table[type].private) {
	int i;

	/* eliminate duplicate sounds */
	for (i = 0; i < MAX_SOUNDS; i++)
	    if (i != type && table[i].filename && table[i].private
		&& strcmp(table[type].filename, table[i].filename) == 0) {
		table[type].private = table[i].private;
		break;
	    }
    }

    audioDevicePlay(table[type].filename, type, MIN(volume, maxVolume),
		    &table[type].private);

    return 0;
}

#endif /* SOUND */
