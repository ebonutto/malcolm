#include "malcolm.h"

#include <arpa/inet.h> // htons()
#include <linux/if_ether.h> // ETH_P_ARP
#include <sys/socket.h> // AF_PACKET, SOCK_RAW, SOL_SOCKET, SO_RCVTIMEO, setsockopt(), socket()
#include <sys/time.h> // struct timeval

#include <stdio.h> // perror()
#include <unistd.h> // close()

int setup_socket(t_malcolm *ctx)
{
	int fd;
	struct timeval tv;

	fd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ARP));
	if (fd < 0) {
		perror("socket()");
		return (1);
	}

	tv.tv_sec = 1;
	tv.tv_usec = 0;

	if (setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) == -1) {
		perror("setsockopt()");
		close(fd);
		return (1);
	}

	ctx->sockfd = fd;
	return (0);
}

void cleanup_socket(t_malcolm *ctx)
{
	close(ctx->sockfd);
}
