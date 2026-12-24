#include "malcolm.h"

#include <arpa/inet.h> // inet_pton()
#include <netinet/in.h> // struct in_addr
#include <sys/socket.h> // AF_INET

#include <stdio.h> // stderr, fprintf()
#include <stdint.h> // uintN_t
#include <stdlib.h> // strtoul()
#include <string.h> // strcmp(), strlen()

static int parse_ip(struct in_addr *ip, const char *str)
{
	if (inet_pton(AF_INET, str, ip) != 1) {
		fprintf(stderr, "malcolm: invalid IP address: '%s'\n", str);
		return (1);
	}
	return (0);
}

static int parse_mac(uint8_t mac[6], const char *str)
{
	size_t i;
	unsigned long value;
	char *end;

	if (strlen(str) != 17) {
		fprintf(stderr, "malcolm: invalid MAC address: '%s'\n", str);
		return (1);
	}

	for (i = 0; i < 6; i++) {
		value = strtoul(str + i * 3, &end, 16);
		if (end != str + i * 3 + 2) {
			fprintf(stderr, "malcolm: invalid MAC address: '%s'\n",
			        str);
			return (1);
		}

		mac[i] = (uint8_t)value;

		if (i < 5 && str[i * 3 + 2] != ':') {
			fprintf(stderr, "malcolm: invalid MAC address: '%s'\n",
			        str);
			return (1);
		}
	}

	return (0);
}

static int parse_flags(long *flags, int argc, char **argv)
{
	int i;

	for (i = 5; i < argc; i++) {
		if (strcmp(argv[i], "-h") == 0
		    || strcmp(argv[i], "--help") == 0)
			*flags |= FLAG_HELP;
		else if (strcmp(argv[i], "-v") == 0
		    || strcmp(argv[i], "--verbose") == 0)
			*flags |= FLAG_VERBOSE;
		else if (strcmp(argv[i], "-b") == 0
		    || strcmp(argv[i], "--bidirectional") == 0)
			*flags |= FLAG_BIDIRECTIONAL;
		else {
			fprintf(stderr, "malcolm: unexpected argument: '%s'\n",
			        argv[i]);
			return (1);
		}
	}

	return (0);
}

static void print_help(void)
{
	fprintf(stderr, "Usage:\n");
	fprintf(stderr,
	        "  malcolm <src_ip> <src_mac> <dest_ip> <dest_mac> "
	        "[-h] [-v] [-b]\n"
	);
	fprintf(stderr, "\n");
	fprintf(stderr, "Options:\n");
	fprintf(stderr, "  -h, --help           show this help message\n");
	fprintf(stderr, "  -v, --verbose        enable verbose output\n");
	fprintf(stderr,
	        "  -b, --bidirectional  enable bidirectional spoofing\n");
}

static int parse_args(t_args *args, int argc, char **argv)
{
	if (argc < 5) {
		fprintf(stderr, "malcolm: not enough arguments\n");
		print_help();
		return (1);
	}

	if (parse_ip(&args->src.ip, argv[1]))
		return (1);
	if (parse_mac(args->src.mac, argv[2]))
		return (1);
	if (parse_ip(&args->dest.ip, argv[3]))
		return (1);
	if (parse_mac(args->dest.mac, argv[4]))
		return (1);

	return (parse_flags(&args->flags, argc, argv));
}

int main(int argc, char **argv)
{
	t_malcolm ctx = {0};

	if (parse_args(&ctx.args, argc, argv))
		return (1);
	if (ctx.args.flags & FLAG_HELP) {
		print_help();
		return (0);
	}

	return (malcolm(&ctx));
}
