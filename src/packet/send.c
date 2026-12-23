#include "malcolm.h"

#include <linux/if_ether.h> // ETH_ALEN
#include <linux/if_packet.h> // struct sockaddr_ll
#include <sys/socket.h> // AF_PACKET, struct sockaddr, sendto()

#include <stdio.h> // perror(), printf()
#include <string.h> // memcpy()

int send_packet(t_malcolm *ctx, t_packet *packet)
{
	struct sockaddr_ll addr = {0};

	addr.sll_family = AF_PACKET;
	addr.sll_ifindex = ctx->ifindex;
	addr.sll_halen = ETH_ALEN;
	memcpy(addr.sll_addr, ctx->args.dest.mac, ETH_ALEN);

	if (sendto(ctx->sockfd, packet, sizeof(*packet), 0,
	           (struct sockaddr *)&addr, sizeof(addr)) < 0) {
		perror("sendto()");
		return (1);
	}

	return (0);
}

void send_and_log(t_malcolm *ctx, t_host *spoofer, t_host *target)
{
	t_packet packet;

	packet = build_packet(spoofer, target);
	if (send_packet(ctx, &packet))
		printf("Failed to send ARP reply\n");
	else
		printf("ARP reply sent\n");
}
