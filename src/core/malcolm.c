#include "malcolm.h"

#include <pthread.h> // pthread_create(), pthread_join()
#include <stdio.h> // stderr, fprintf()
#include <string.h> // strerror()
#include <unistd.h> // sleep()

int malcolm(t_malcolm *ctx)
{
	int ret;

	if (setup_socket(ctx))
		return (1);
	if (setup_interface(ctx))
		return (1);

	ret = pthread_create(&ctx->sender_tid, NULL, arp_sender, ctx);
	if (ret != 0) {
		fprintf(stderr, "pthread_create(arp_sender): %s\n", strerror(ret));
		return (1);
	}
	// ret = pthread_create(&ctx->listener_tid, NULL, packet_listener, ctx);
	// if (ret != 0) {
	// 	fprintf(stderr, "pthread_create(packet_listener): %s\n", strerror(ret));
	// 	return (1);
	// }

	pthread_join(ctx->sender_tid, NULL);
	// pthread_join(ctx->listener_tid, NULL);

	return (0);
}
