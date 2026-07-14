#include <sys/types.h>
#include <sys/socket.h>

// Now we want to connect to "www.google.com" on Port "3490"

struct addrinfo hints, *res;
int sockfd;

// First, load up address structs with getaddrinfo();


memset(&hints, 0, sizeof hints);
hints->ai_family = AF_UNSPEC;
hints->ai_socktype = SOCK_STREAM;
hints->ai_flags = AI_PASSIVE;

getaddrinfo("www.google.com", "3490", &hints, &res);

// Make a socket

sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);

// Connect


connect(sockfd, res->ai_addr, res->ai_addrlen);
