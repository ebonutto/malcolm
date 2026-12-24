#include "malcolm.h"

#include <linux/if_ether.h> // ETH_ALEN, ETH_FRAME_LEN
#include <net/if_arp.h> // ARPOP_REQUEST
#include <sys/socket.h> // recvfrom()
#include <sys/types.h> // ssize_t

#include <errno.h> // errno
#include <pthread.h> // pthread_mutex_lock(), pthread_mutex_unlock()
#include <stddef.h> // NULL, size_t
#include <stdint.h> // uintN_t
#include <stdio.h> // printf()
#include <string.h> // memcmp(), memcpy()

static bool is_relevant(t_malcolm *ctx, t_packet *packet)
{
	if (packet->arp.opcode != ARPOP_REQUEST)
		return (false);
	if (memcmp(packet->eth.src_mac, ctx->args.src.mac, ETH_ALEN) == 0)
		return (true);
	if ((ctx->args.flags & FLAG_BIDIRECTIONAL)
	    && memcmp(packet->eth.src_mac, ctx->args.dest.mac, ETH_ALEN) == 0)
		return (true);
	return (false);
}

static void reply_to_request(t_malcolm *ctx, t_packet *packet)
{
	t_host spoof_as_src = {0};
	t_host spoof_as_dest = {0};

	memcpy(spoof_as_src.mac, ctx->ifmac, ETH_ALEN);
	spoof_as_src.ip = ctx->args.src.ip;

	memcpy(spoof_as_dest.mac, ctx->ifmac, ETH_ALEN);
	spoof_as_dest.ip = ctx->args.dest.ip;

	if (memcmp(packet->eth.src_mac, ctx->args.src.mac, ETH_ALEN) == 0)
		send_and_log(ctx, &spoof_as_dest, &ctx->args.src, "Listener");
	else
		send_and_log(ctx, &spoof_as_src, &ctx->args.dest, "Listener");
}

void *arp_listener(void *arg)
{
	t_malcolm *ctx;
	uint8_t buffer[ETH_FRAME_LEN];
	ssize_t len;
	t_packet packet;

	ctx = (t_malcolm *)arg;

	while (g_running) {
		len = recvfrom(ctx->sockfd, buffer, sizeof(buffer), 0, NULL, NULL);
		if (len < 0)
			continue ;

		if ((size_t)len < sizeof(t_packet))
			continue ;

		memcpy(&packet, buffer, sizeof(t_packet));

		if (is_relevant(ctx, &packet))
			reply_to_request(ctx, &packet);
	}

	pthread_mutex_lock(&g_log_mutex);
	printf("Bye bye, Listener!\n");
	pthread_mutex_unlock(&g_log_mutex);
	return (NULL);
}
