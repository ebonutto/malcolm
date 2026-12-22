#include "malcolm.h"

#include <arpa/inet.h> // htons()
#include <linux/if_ether.h> // ETH_ALEN, ETH_P_ARP, ETH_P_IP
#include <net/if_arp.h> // ARPHRD_ETHER, ARPOP_REPLY

#include <string.h> // memcpy()

static t_ethernet build_ethernet(t_target *dest, t_target *me)
{
	t_ethernet eth;

	memcpy(eth.dest_mac, dest->mac, ETH_ALEN);
	memcpy(eth.src_mac, me->mac, ETH_ALEN);
	eth.ether_type = htons(ETH_P_ARP);

	return (eth);
}

static t_arp build_arp(t_target *dest, t_target *me)
{
	t_arp arp;

	arp.hardware_type = htons(ARPHRD_ETHER);
	arp.protocol_type = htons(ETH_P_IP);
	arp.hardware_len = ETH_ALEN;
	arp.protocol_len = IP_ALEN;
	arp.opcode = htons(ARPOP_REPLY);

	memcpy(arp.sender_mac, me->mac, ETH_ALEN);
	memcpy(arp.sender_ip, &me->ip, IP_ALEN);
	memcpy(arp.target_mac, dest->mac, ETH_ALEN);
	memcpy(arp.target_ip, &dest->ip, IP_ALEN);

	return (arp);
}

t_packet build_packet(t_target *dest, t_target *me)
{
	t_packet packet;

	packet.eth = build_ethernet(dest, me);
	packet.arp = build_arp(dest, me);

	return (packet);
}
