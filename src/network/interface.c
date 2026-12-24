#include "malcolm.h"

#include <ifaddrs.h> // struct ifaddrs, freeifaddrs(), getifaddrs()
#include <linux/if_ether.h> // ETH_ALEN
#include <linux/if_packet.h> // struct sockaddr_ll
#include <net/if.h> // IFF_UP, IFF_LOOPBACK, IF_NAMESIZE, if_nametoindex()
#include <sys/socket.h> // AF_INET, AF_PACKET

#include <string.h> // memcpy(), strcmp(), strncpy()
#include <stdint.h> // uintN_t
#include <stdio.h> // stderr, fprintf(), perror(), printf()

static int find_ifname(char *ifname)
{
	struct ifaddrs *list;
	struct ifaddrs *cur;

	if (getifaddrs(&list) < 0) {
		perror("getifaddrs()");
		return (1);
	}

	for (cur = list; cur; cur = cur->ifa_next) {
		if (cur->ifa_addr
		    && cur->ifa_addr->sa_family == AF_INET
		    && (cur->ifa_flags & IFF_UP)
		    && !(cur->ifa_flags & IFF_LOOPBACK)) {
			strncpy(ifname, cur->ifa_name, IF_NAMESIZE);
			ifname[IF_NAMESIZE - 1] = '\0';
			freeifaddrs(list);
			return (0);
		}
	}

	freeifaddrs(list);
	fprintf(stderr, "malcolm: no usable network interface found\n");
	return (1);
}

static int find_ifmac(uint8_t *ifmac, const char *ifname)
{
	struct ifaddrs *list;
	struct ifaddrs *cur;
	struct sockaddr_ll *addr;

	if (getifaddrs(&list) < 0) {
		perror("getifaddrs()");
		return (1);
	}

	for (cur = list; cur; cur = cur->ifa_next) {
		if (cur->ifa_addr
		    && cur->ifa_addr->sa_family == AF_PACKET
		    && strcmp(cur->ifa_name, ifname) == 0) {
			addr = (struct sockaddr_ll *)cur->ifa_addr;
			memcpy(ifmac, addr->sll_addr, ETH_ALEN);
			freeifaddrs(list);
			return (0);
		}
	}

	freeifaddrs(list);
	fprintf(stderr, "malcolm: no MAC address found for interface '%s'\n",
	        ifname);
	return (1);
}

int setup_interface(t_malcolm *ctx)
{
	char ifname[IF_NAMESIZE];

	if (find_ifname(ifname))
		return (1);

	ctx->ifindex = if_nametoindex(ifname);
	if (ctx->ifindex == 0) {
		perror("if_nametoindex()");
		return (1);
	}

	if (find_ifmac(ctx->ifmac, ifname))
		return (1);

	printf("Interface: %s, MAC: %02x:%02x:%02x:%02x:%02x:%02x\n", ifname,
	       ctx->ifmac[0], ctx->ifmac[1], ctx->ifmac[2], ctx->ifmac[3],
	       ctx->ifmac[4], ctx->ifmac[5]);

	return (0);
}
