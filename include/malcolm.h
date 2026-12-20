#ifndef MALCOLM_H
#define MALCOLM_H

/* Includes */
#include <linux/if_ether.h> // ETH_ALEN
#include <netinet/in.h> // struct in_addr

#include <pthread.h> // pthread_t
#include <stdint.h> // uintN_t

/* Defines */
#define IP_ALEN 4

/* Enums */
typedef enum e_flag {
	FLAG_HELP = 1 << 0,
	FLAG_VERBOSE = 1 << 1
} t_flag;

/* Structures */
typedef struct __attribute__((packed)) s_arp {
	uint16_t hardware_type;
	uint16_t protocol_type;
	uint8_t hardware_len;
	uint8_t protocol_len;
	uint16_t opcode;
	uint8_t sender_mac[ETH_ALEN];
	uint8_t sender_ip[IP_ALEN];
	uint8_t target_mac[ETH_ALEN];
	uint8_t target_ip[IP_ALEN];
} t_arp;

typedef struct __attribute__((packed)) s_ethernet {
	uint8_t dest_mac[ETH_ALEN];
	uint8_t src_mac[ETH_ALEN];
	uint16_t ether_type;
} t_ethernet;

typedef struct __attribute__((packed)) s_packet {
	t_ethernet eth;
	t_arp arp;
} t_packet;

typedef struct s_target {
	struct in_addr ip;
	uint8_t mac[ETH_ALEN];
} t_target;

typedef struct s_args {
	t_target src;
	t_target dest;
	long flags;
} t_args;

typedef struct s_malcolm {
	t_args args;
	int sockfd;
	unsigned int ifindex;
	uint8_t ifmac[ETH_ALEN];
	pthread_t sender_tid;
	pthread_t listener_tid;
} t_malcolm;

/* Prototypes */
/* parsing */
int parse_args(t_args *args, int argc, char **argv);
void print_help(void);

/* core */
int malcolm(t_malcolm *ctx);
void *arp_sender(void *arg);
void *packet_listener(void *arg);

/* network */
int setup_socket(t_malcolm *ctx);
int setup_interface(t_malcolm *ctx);

/* packet */
t_packet build_packet(t_target *me, t_target *dest);
int send_packet(t_malcolm *ctx, t_packet *packet);

#endif
