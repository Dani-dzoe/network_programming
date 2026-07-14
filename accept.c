#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT "3490"  // The Port Users will be connecting to
#define BACKLOG 10   // How many pending connections queue holds


int main(void) {
    struct sockaddr_storage their_addr;
    socklen_t addr_size;
    struct addrinfo hints, *res;
    int sockfd, new_fd;

    //  !! Error Checking for these calls 

    // First load up address struct for getaddrinfo().

    memset(&hints, 0, sizeof hints);
    hints->ai_family = AF_UNSPEC;
    hints->ai_socktype = SOCK_STREAM;
    hints_ai_flags = AI_PASSIVE;

    getaddrinfo(NULL, PORT, &hints, &res);

    // Make a socket, bind it, and listen on it:

    sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);

    bind(sockfd, res->ai_addr, res->addrlen);
    listen(sockfd, BACKLOG);

    // Now accept an incoming connection.

    addr_size = sizeof their_addr;
    new_fd = accept(sockfd, (struct sockaddr *)&their_addr, &addr_size);

    // Ready to communicate on socket descriptor new_fd;
    // ;
    // ;



