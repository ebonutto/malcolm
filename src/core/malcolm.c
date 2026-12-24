#include "malcolm.h"

#include <errno.h> // errno
#include <pthread.h> // PTHREAD_MUTEX_INITIALIZER, pthread_mutex_t, pthread_create(), pthread_join()
#include <signal.h> // SIGINT, SIGTERM, sig_atomic_t, struct sigaction, sigaction(), sigemptyset()
#include <stddef.h> // NULL
#include <stdio.h> // stderr, fprintf(), printf()
#include <string.h> // strerror()

volatile sig_atomic_t g_running = 1;

pthread_mutex_t g_log_mutex = PTHREAD_MUTEX_INITIALIZER;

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

	if (sigaction(SIGTERM, &sa, NULL) == -1) {
		perror("sigaction(SIGTERM)");
		return (1);
	}
	if (sigaction(SIGINT, &sa, NULL) == -1) {
		perror("sigaction(SIGINT)");
		return (1);
	}

	return (0);
}

int malcolm(t_malcolm *ctx)
{
	int status;
	int ret;
	pthread_t sender_tid;
	pthread_t listener_tid;

	if (setup_signal())
		return (1);
	if (setup_socket(ctx))
		return (1);

	status = 1;
	if (setup_interface(ctx))
		goto cleanup_socket;

	printf("Starting malcolm with src ");
	print_host(&ctx->args.src);
	printf(" and dest ");
	print_host(&ctx->args.dest);
	printf("\n");

	ret = pthread_create(&sender_tid, NULL, arp_sender, ctx);
	if (ret) {
		fprintf(stderr, "pthread_create(arp_sender): %s\n",
		        strerror(ret));
		goto cleanup_socket;
	}
	ret = pthread_create(&listener_tid, NULL, arp_listener, ctx);
	if (ret) {
		fprintf(stderr, "pthread_create(arp_listener): %s\n",
		        strerror(ret));
		g_running = 0;
		goto join_sender;
	}

	status = 0;
	pthread_join(listener_tid, NULL);

join_sender:
	pthread_join(sender_tid, NULL);

cleanup_socket:
	cleanup_socket(ctx);
	return (status);
}
