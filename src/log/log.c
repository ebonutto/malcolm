#include "malcolm.h"

#include <arpa/inet.h> // INET_ADDRSTRLEN, inet_ntop()
#include <sys/socket.h> // AF_INET

#include <stdio.h> // printf()
#include <time.h> // CLOCK_REALTIME, struct timespec, struct tm, clock_gettime(), gmtime(), strftime()

void print_host(t_host *host)
{
	char ip_str[INET_ADDRSTRLEN];

	inet_ntop(AF_INET, &host->ip, ip_str, sizeof(ip_str));

	printf("%s (%02x:%02x:%02x:%02x:%02x:%02x)", ip_str, host->mac[0],
	       host->mac[1], host->mac[2], host->mac[3], host->mac[4],
	       host->mac[5]);
}

void print_timestamp(void)
{
	struct timespec ts;
	struct tm *tm_info;
	char date[32];

	clock_gettime(CLOCK_REALTIME, &ts);
	tm_info = gmtime(&ts.tv_sec);

	strftime(date, sizeof(date), "%Y-%m-%dT%H:%M:%S", tm_info);
	printf("[%s.%03ldZ] ", date, ts.tv_nsec / 1000000);
}
