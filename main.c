#define _POSIX_C_SOURCE 200112L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

#ifndef NI_MAXHOST
#define NI_MAXHOST 1025
#endif

void resolve_hostname(const char *hostname) {
    struct addrinfo hints, *res, *p;
    int status;
	//string of chars for ip address with the longest possible ipv6
    char ipstr[INET6_ADDRSTRLEN];

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
	//tcp connection for dublicate filtering
    hints.ai_socktype = SOCK_STREAM;
	//allocates heap memory in res , needs to be freed later
    if ((status = getaddrinfo(hostname, NULL, &hints, &res)) != 0) {
        fprintf(stderr, "error couldn`t find ip`s for  %s (%s)\n", hostname, gai_strerror(status));
        return;
    }

    printf("Found Ip`s for  %s:\n", hostname);
    
    for (p = res; p != NULL; p = p->ai_next) {
        void *addr;
        char *ipver;

        if (p->ai_family == AF_INET) { // IPv4
            struct sockaddr_in *ipv4 = (struct sockaddr_in *)p->ai_addr;
            addr = &(ipv4->sin_addr);
            ipver = "IPv4";
        } else { // IPv6
            struct sockaddr_in6 *ipv6 = (struct sockaddr_in6 *)p->ai_addr;
            addr = &(ipv6->sin6_addr);
            ipver = "IPv6";
        }

        inet_ntop(p->ai_family, addr, ipstr, sizeof ipstr);
        printf("  [%s] %s\n", ipver, ipstr);
    }

    freeaddrinfo(res);
}

void resolve_ip(int family, const void *addr, const char *ip_str) {
	//universal structure for storing ipv4 and ipv6
    struct sockaddr_storage sa;
	//size of structure unsigned int 4 bytes on all systems
    socklen_t sa_len;
	//max 1025 bytes
    char host[NI_MAXHOST];
    int status;

    memset(&sa, 0, sizeof sa);
    if (family == AF_INET) {
		//ipv4
        struct sockaddr_in *sa4 = (struct sockaddr_in *)&sa;
        sa4->sin_family = AF_INET;
        sa4->sin_addr = *(struct in_addr *)addr;
        sa_len = sizeof(struct sockaddr_in);
    } else {
		//ipv6
        struct sockaddr_in6 *sa6 = (struct sockaddr_in6 *)&sa;
        sa6->sin6_family = AF_INET6;
        sa6->sin6_addr = *(struct in6_addr *)addr;
        sa_len = sizeof(struct sockaddr_in6);
    }

    if ((status = getnameinfo((struct sockaddr *)&sa, sa_len, host, sizeof host, NULL, 0, 0)) != 0) {
        fprintf(stderr, "couldnt find hostname for %s (%s)\n", ip_str, gai_strerror(status));
        return;
    }

    printf("Hostname для %s:\n  %s\n", ip_str, host);
}

int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <hostname_or_IP>\n", argv[0]);
        return 1;
    }

    const char *input = argv[1];
    struct in_addr ipv4_addr;
    struct in6_addr ipv6_addr;
	//try to parse it as ipv4 address
    if (inet_pton(AF_INET, input, &ipv4_addr) == 1) {
        printf("IPv4 address detected\n");
        resolve_ip(AF_INET, &ipv4_addr, input);
    }
	//try to parse it as ipv6 address
    else if (inet_pton(AF_INET6, input, &ipv6_addr) == 1) {
        printf("IPv6 address detected\n");
        resolve_ip(AF_INET6, &ipv6_addr, input);
    }

    else {
        printf("no IP address detected, trying to resolve input as hostname\n");
        resolve_hostname(input);
    }

    return 0;
}