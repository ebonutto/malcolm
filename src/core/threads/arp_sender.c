#include "malcolm.h"

#include <linux/if_ether.h> // ETH_ALEN

#include <stddef.h> // NULL
#include <stdio.h> // printf()
#include <string.h> // memcpy()
#include <unistd.h> // sleep()

#define ARP_SEND_INTERVAL 2

void *arp_sender(void *arg)
{
	t_malcolm *ctx;
	t_host spoof_as_src = {0};
	t_host spoof_as_dest = {0};

	ctx = (t_malcolm *)arg;

	memcpy(spoof_as_src.mac, ctx->ifmac, ETH_ALEN);
	spoof_as_src.ip = ctx->args.src.ip;

	memcpy(spoof_as_dest.mac, ctx->ifmac, ETH_ALEN);
	spoof_as_dest.ip = ctx->args.dest.ip;

	while (g_running) {
		send_and_log(ctx, &spoof_as_src, &ctx->args.dest, "Sender");

		if (ctx->args.flags & FLAG_BIDIRECTIONAL)
			send_and_log(ctx, &spoof_as_dest, &ctx->args.src, "Sender");

		sleep(ARP_SEND_INTERVAL);
	}

	printf("Bye bye, Sender!\n");
	return (NULL);
}
