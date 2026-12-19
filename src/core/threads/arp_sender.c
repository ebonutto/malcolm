#include "malcolm.h"

#include <linux/if_ether.h> // ETH_ALEN

#include <stddef.h> // NULL
#include <string.h> // memcpy()
#include <unistd.h> // sleep()

void *arp_sender(void *arg)
{
	t_malcolm *ctx;
	t_packet packet;
	t_target me;

	ctx = (t_malcolm *)arg;
	memcpy(me.mac, ctx->ifmac, ETH_ALEN);

	while (1) {
		me.ip = ctx->args.dest.ip;
		packet = build_packet(&me, &ctx->args.src);
		send_packet(ctx, &packet);

		me.ip = ctx->args.src.ip;
		packet = build_packet(&me, &ctx->args.dest);
		send_packet(ctx, &packet);

		sleep(2);
	}
	return (NULL);
}
