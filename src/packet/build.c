#include "malcolm.h"

#include <arpa/inet.h> // htons()
#include <linux/if_ether.h> // ETH_ALEN, ETH_P_ARP, ETH_P_IP
#include <net/if_arp.h> // ARPHRD_ETHER, ARPOP_REPLY

#include <string.h> // memcpy()

static t_ethernet build_ethernet(t_target *spoofer, t_target *target)
{
	t_ethernet eth;

	memcpy(eth.target_mac, target->mac, ETH_ALEN);
	memcpy(eth.src_mac, spoofer->mac, ETH_ALEN);
	eth.ether_type = htons(ETH_P_ARP);

	return (eth);
}

static t_arp build_arp(t_target *spoofer, t_target *target)
{
	t_arp arp;

	arp.hardware_type = htons(ARPHRD_ETHER);
	arp.protocol_type = htons(ETH_P_IP);
	arp.hardware_len = ETH_ALEN;
	arp.protocol_len = IP_ALEN;
	arp.opcode = htons(ARPOP_REPLY);

	memcpy(arp.sender_mac, spoofer->mac, ETH_ALEN);
	memcpy(arp.sender_ip, &spoofer->ip, IP_ALEN);
	memcpy(arp.target_mac, target->mac, ETH_ALEN);
	memcpy(arp.target_ip, &target->ip, IP_ALEN);

	return (arp);
}

t_packet build_packet(t_target *spoofer, t_target *target)
{
	t_packet packet;

	packet.eth = build_ethernet(spoofer, target);
	packet.arp = build_arp(spoofer, target);

	return (packet);
}
