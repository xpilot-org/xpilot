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
	return;
    }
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
	    error("Select");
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
	}
	if ((rfds & (1 << netfd)) != 0) {
	    if (Net_input() == -1) {
		return;
	    }
	}
    }
}

int Join(int	 socket,
    char	*servername,
    int 	 port,
    char	*displayname,
    char	*realname,
    char	*nickname,
    int		 team)
{
    Make_table();
    Make_ships();

    if (Client_init(servername, realname, nickname, displayname, team) == -1) {
	return -1;
    }
    if (Net_init(socket, servername, port) == -1) {
	Client_cleanup();
	return -1;
    }
    if (Net_verify(realname, nickname, displayname) == -1) {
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
    errno = 0;
    error("Play started");
    Input_loop();
    errno = 0;
    error("Play ended");
    Net_cleanup();
    Client_cleanup();
    return 0;
}

