/*
 * rplay audio driver
 */

#include <string.h>
#include <sys/param.h>
#include "rplay.h"
#include "audio.h"

static int      fd;

int
audioDeviceInit(char *display)
{
    char            host[MAXHOSTNAMELEN],
                   *p;

    strcpy(host, display);

    if (p = strrchr(host, ':'))
	*p = 0;

    if (!*host)
	strcat(host, "localhost");

    printf("Directing sound to: %s\n", host);

    if ((fd = rplay_open(host)) < 0)
    {
	rplay_perror(host);
	return -1;
    }

    return 0;
}

void
audioDevicePlay(char *filename, int type, int volume, void **private)
{
    RPLAY         **p = (RPLAY **) private;

    if (!*p)
    {
	*p = rplay_create(RPLAY_PLAY);
	rplay_set(*p, RPLAY_INSERT, 0, RPLAY_SOUND, strdup(filename), NULL);
    }

    rplay_set(*p, RPLAY_CHANGE, 0, RPLAY_VOLUME, volume, NULL);
    rplay(fd, *p);
}

void
audioDeviceEvents()
{
}
