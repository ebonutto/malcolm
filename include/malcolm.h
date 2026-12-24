#ifndef MALCOLM_H
#define MALCOLM_H

/* Includes */
#include <linux/if_ether.h> // ETH_ALEN
#include <netinet/in.h> // struct in_addr

#include <pthread.h> // pthread_mutex_t, pthread_t
#include <signal.h> // sig_atomic_t
#include <stdint.h> // uintN_t

/* Defines */
#define IP_ALEN 4

/* Enums */
typedef enum e_flag {
	FLAG_HELP = 1 << 0,
	FLAG_VERBOSE = 1 << 1,
	FLAG_BIDIRECTIONAL = 1 << 2,
} t_flag;

/* Structures */
/* Packet */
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

/* Context */
typedef struct s_host {
	struct in_addr ip;
	uint8_t mac[ETH_ALEN];
} t_host;

typedef struct s_args {
	t_host src;
	t_host dest;
	long flags;
} t_args;

typedef struct s_malcolm {
	t_args args;
	int sockfd;
	unsigned int ifindex;
	uint8_t ifmac[ETH_ALEN];
} t_malcolm;

/* Global variables */
extern volatile sig_atomic_t g_running;

extern pthread_mutex_t g_log_mutex;

/* Prototypes */
/* Log */
void print_host(t_host *host);
void print_timestamp(void);

/* Network */
int setup_socket(t_malcolm *ctx);
void cleanup_socket(t_malcolm *ctx);
int setup_interface(t_malcolm *ctx);

/* Packet */
t_packet build_packet(t_host *spoofer, t_host *target);
void send_and_log(t_malcolm *ctx, t_host *spoofer, t_host *target,
                  const char *who);

/* Core */
int malcolm(t_malcolm *ctx);
void *arp_sender(void *arg);
void *arp_listener(void *arg);

#endif
