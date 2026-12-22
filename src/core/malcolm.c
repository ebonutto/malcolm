#include "malcolm.h"

#include <errno.h> // errno
#include <pthread.h> // pthread_create(), pthread_join()
#include <signal.h> // SIGINT, SIGTERM, struct sigaction, sigaction(), sigemptyset()
#include <stddef.h> // NULL
#include <stdio.h> // stderr, fprintf()
#include <string.h> // strerror()

static void signal_handler(int signum)
{
	(void)signum;
	g_running = 0;
}

static int setup_signal(void)
{
	struct sigaction sa = {0};

	sa.sa_handler = signal_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;

	if (sigaction(SIGINT, &sa, NULL) == -1) {
		fprintf(stderr, "sigaction(SIGINT): %s\n", strerror(errno));
		return (1);
	}
	if (sigaction(SIGTERM, &sa, NULL) == -1) {
		fprintf(stderr, "sigaction(SIGTERM): %s\n", strerror(errno));
		return (1);
	}

	return (0);
}

int malcolm(t_malcolm *ctx)
{
	int status;
	int ret;

	if (setup_signal())
		return (1);
	if (setup_socket(ctx))
		return (1);

	status = 1;
	if (setup_interface(ctx))
		goto cleanup_socket;

	ret = pthread_create(&ctx->sender_tid, NULL, arp_sender, ctx);
	if (ret) {
		fprintf(stderr, "pthread_create(arp_sender): %s\n",
		        strerror(ret));
		goto cleanup_socket;
	}
	ret = pthread_create(&ctx->listener_tid, NULL, arp_listener, ctx);
	if (ret) {
		fprintf(stderr, "pthread_create(arp_listener): %s\n",
		        strerror(ret));
		g_running = 0;
		goto join_sender;
	}

	status = 0;
	pthread_join(ctx->listener_tid, NULL);

join_sender:
	pthread_join(ctx->sender_tid, NULL);

cleanup_socket:
	cleanup_socket(ctx);
	return (status);
}
