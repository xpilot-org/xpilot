#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#if defined(__hpux)
#include <time.h>
#else
#include <sys/time.h>
#endif

#include "version.h"
#include "error.h"
#include "client.h"

extern int		scoresChanged;

void Input_loop()
{
    int			rfds,
			tfds,
			max,
			n,
			netfd,
			clientfd;
    struct timeval	tv;

    if (Net_input() == -1) {
	error("Bad server input");
	return;
    }
    Client_flush ();
    if ((clientfd = Client_fd()) == -1) {
	error("Bad client filedescriptor");
	return;
    }
    if ((netfd = Net_fd()) == -1) {
	error("Bad socket filedescriptor");
	return;
    }
    rfds = 0;
    rfds |= (1 << clientfd);
    rfds |= (1 << netfd);
    max = (clientfd > netfd) ? clientfd : netfd;
    for (tfds = rfds; ; rfds = tfds) {
	if (Net_flush() == -1) {
	    error("Bad net flush before select");
	    return;
	}
	if (scoresChanged) {
	    tv.tv_sec = 0;
	    tv.tv_usec = 0;
	} else {
	    tv.tv_sec = 10;
	    tv.tv_usec = 0;
	}
	if ((n = select(max + 1, &rfds, NULL, NULL, &tv)) == -1) {
	    error("Select failed");
	    if (errno == EINTR) {
		continue;
	    }
	    return;
	}
	if (n == 0) {
	    if (scoresChanged) {
		Client_score_table();
		continue;
	    } else {
		errno = 0;
		error("Select timed out");
		continue;
	    }
	}
	if ((rfds & (1 << clientfd)) != 0) {
	    if (Client_input() == -1) {
		return;
	    }
	    if (Net_flush() == -1) {
		error("Bad net flush after X input");
		return;
	    }
	    Client_flush ();
	}
	if ((rfds & (1 << netfd)) != 0) {
	    if (Net_input() == -1) {
		error("Bad net flush after server input");
		return;
	    }
	}
    }
}

int Join(char *server, int port, char *real, char *nick, char *display)
{
    if (Client_init(server) == -1) {
	return -1;
    }
    if (Net_init(server, port) == -1) {
	Client_cleanup();
	return -1;
    }
    if (Net_verify(real, nick, display) == -1) {
	Net_cleanup();
	Client_cleanup();
	return -1;
    }
    if (Net_setup() == -1) {
	Net_cleanup();
	Client_cleanup();
	return -1;
    }
    if (Client_setup() == -1) {
	Net_cleanup();
	Client_cleanup();
	return -1;
    }
    if (Net_start() == -1) {
	errno = 0;
	error("Network start failed");
	Net_cleanup();
	Client_cleanup();
	return -1;
    }
    if (Client_start() == -1) {
	errno = 0;
	error("Window init failed");
	Net_cleanup();
	Client_cleanup();
	return -1;
    }

    Input_loop();

    Net_cleanup();
    Client_cleanup();

    return 0;
}

