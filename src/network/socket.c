#include "malcolm.h"

#include <arpa/inet.h> // htons()
#include <linux/if_ether.h> // ETH_P_ARP
#include <sys/socket.h> // AF_PACKET, SOCK_RAW, socket()

#include <stdio.h> // perror()
#include <unistd.h> // close()

int setup_socket(t_malcolm *ctx)
{
	int fd;

	fd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ARP));
	if (fd < 0) {
		perror("socket()");
		return (1);
	}

	ctx->sockfd = fd;
	return (0);
}

void cleanup_socket(t_malcolm *ctx)
{
	close(ctx->sockfd);
}
