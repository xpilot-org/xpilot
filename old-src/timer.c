#include <sys/time.h>
#include <signal.h>
#include <setjmp.h>

extern int  framesPerSecond;
int         error(const char *, ...);

#undef BUSYLOOP
#ifdef BUSYLOOP
void Loop_delay(void)
{
    static long		adj_sec = 0;
    static long		last_msec = 0;
    long		msec;
    struct timeval	tval;
    struct timezone	tzone;

    if (adj_sec == 0) {
	if (gettimeofday(&tval, &tzone) != 0)
	    return;

	adj_sec = tval.tv_sec;
	last_msec = (tval.tv_sec - adj_sec)*1000 + (tval.tv_usec)/1000;
	return;
    }

    do {
	if (gettimeofday(&tval, &tzone) != 0)
	    return;

	msec = (tval.tv_sec - adj_sec)*1000 + (tval.tv_usec)/1000;

    } while (msec < last_msec + 1000/framesPerSecond);

    last_msec = msec;
}
#else


static sigjmp_buf	timer_sigjmp_buf;
static volatile int	timer_wanted;


/*
 * Block or unblock a signal.
 */
static void sig_ok(int signo, int ok)
{
    sigset_t    sigset;

    sigemptyset(&sigset);
    sigaddset(&sigset, signo);
    if (sigprocmask((ok) ? SIG_UNBLOCK : SIG_BLOCK, &sigset, NULL) == -1) {
	error("sigprocmask(%d,%d)", signo, ok);
	exit(1);
    }
}

/*
 * Catch the SIGALRM signal.
 */
static void catch_timer(int signo)
{
    if (timer_wanted) {
	timer_wanted = 0;
	siglongjmp(timer_sigjmp_buf, 1);
    }
}

static void setup_delay_timer(void)
{
    long        delay_sec,
                delay_usec;
    struct itimerval itv;
    struct sigaction act;

    if (framesPerSecond <= 0) {
	error("illegal framesPerSecond value %d", framesPerSecond);
	exit(1);
    }
    delay_sec = 0;
    delay_usec = 1000000 / framesPerSecond;
    itv.it_interval.tv_sec = delay_sec;
    itv.it_interval.tv_usec = delay_usec;
    itv.it_value = itv.it_interval;
    sig_ok(SIGALRM, 0);
    act.sa_handler = catch_timer;
    act.sa_flags = 0;
    sigemptyset(&act.sa_mask);
    sigaddset(&act.sa_mask, SIGALRM);
    if (sigaction(SIGALRM, &act, (struct sigaction *)NULL) == -1) {
	error("sigaction SIGALRM");
	exit(1);
    }
    if (setitimer(ITIMER_REAL, &itv, NULL) == -1) {
	error("setitimer");
	exit(1);
    }
}


void Loop_delay(void)
{
    static int  delay_initialised = 0;

    if (delay_initialised == 0) {
	timer_wanted = 0;
	setup_delay_timer();
	delay_initialised = 1;
    }
    if (sigsetjmp(timer_sigjmp_buf, 1) == 0) {
	timer_wanted = 1;
	sig_ok(SIGALRM, 1);
	for (;;) {
	    pause();
	}
    }
}
#endif
