

struct addrinfo {
    int    ai_flags;  // AI_PASSIVE, AI_CANONNAME, ETC
    int    ai_family; /* AF_INET, AF_INET6, AF_UNSPEC */
    int    ai_socktype; /* SOCK_STREAM, SOCK_DGRAM */
    int    ai_protocol: /* USE 0 FOR "any" */
    size_t ai_addrlen;  /* size of ai_addr in bytes */
    struct sockaddr *ai_addr; /* struct sockaddr_in or _in6 */
    char   *ai_canonname; /* full canonical hostname */

    struct addrinfo *ai_next; /* linked list, next node */
};

// This are one of the first things you'll call when making a connection.
// You'll load this struct up a bit, and then call getaddrinfo(). It'll return a pointer to a new linked list of these structures filled out with all the goodies you need.
// You can force it to use IPv4 or IPv6 in the ai_family field, or leave it as AF_UNSPEC to use whatever,
// Note that this is a linked list: ai_next points at the next element - there could be several results for you to choose from.
// You'll see that the ai_addr field in the struct addrinfo is a pointer to a struct sockaddr. This is where we start getting into the nitty-gritty details of what's inside an IP address structure.
// You'll have to peer inside these structs to get the values out. 



/* Anyway, the struct sockaddr holds socket address information for many types of sockets.
 */
struct sockaddr {
    unsigned short  sa_family;  /* Address family, AF_xxx */
    char            sa_data[14]; /* 14 bytes of protocol address */
};


// sa_family can be a variety of things, but it'll be AF_INET (IPv4) or AF_INET6 (IPv6) for everything we do in this document.
// sa_data contains a destination address and port number for the socket. 
//
//
// To deal with struct sockaddr, Programmers created a parallel structure: struct sockaddr_in ("in" for "internet") to be used with IPv4.
//
// This is the important bit: A pointer to a struct sockaddr_in can be cast to a pointer to a struct sockaddr and vice-versa. So even though connect() wants a struct sockaddr*, you can still use a struct sockaddr_in and cast it at the last minute!
//
// (IPv4 only--see struct sockaddr_in6 for IPv6)


struct sockaddr_in {
    short int       sin_family;  /* Address family */
    unsigned short int sin_port; /* Port number */
    struct in_addr  sin_addr;  /* Internet address */
    unsigned char   sin_zero[8]; /* Same size as struct sockaddr */
};


// This structure makes it easy to reference elements of the socket address.
// Note that sin_zero (which is included to pad the structure to the length of a struct sockaddr) should be set to all zeros with the function memset().
// Also, notice that sin_family corresponds to sa_family in a struct sockaddr and should be set to "AF_INET".
// Finally, the sin_port must be in Network Byte Order (by using htons()!).
//
//


// Internet address (a structure for historical reasons)
struct in_addr {
    uint32_t s_addr; /* that's a 32-bit int (4 bytes) */
};

// IPv6 structs
struct sockaddr_in6 {
    u_int16_t        sin6_family;  /* Address family, AF_INET6 */
    u_int16_t        sin6_port;   /* port, Network Byte Order */
    u_int32_t        sin6_flowinfo; /* IPv6 flow information */
    struct in6_addr sin6_addr; /* IPv6 address */
    u_int32_t        sin6_scope_id;  /* Scope ID */
};


struct in6_addr {
    unsigned char   s6_addr[16]; /* IPv6 address */
};

/* struct sockaddr_address that is designed to be large enough to hold both IPv4 and IPv6 structures. 
 * See, for some calls, sometimes you don't know in advance if it's going to fill out your struct sockaddr with an IPv4 or IPv6 address. 
 * So you pass in this parallel structure, very similar to struct sockaddr except larger, and then cast it to the type you need.
 */

struct sockaddr_storage {
    sa_family_t ss_family;  /* Address family */
};


struct sockaddr_in sa;  /* IPv4 */
struct sockaddr_in6 sa6; /* IPv6 */

inet_pton(AF_INET, "10.12.110.57", &(sa.sin_addr));
inet_pton(AF_INET6, "2001:db8:63b3:1;;3490", &(sa6.sin6_addr));

/* getaddrinfo() - Prepare to launch!
 * A tiny bit of history: it used to be that you would use a function called "gethostbyname()" to do DNS Lookups. Then you'd load that information by hand into a struct sockaddr_in, and use that in your calls.
 */

#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

int getaddrinfo(const char *node,  /* e.g "www.google.com" or IP */
        const char *service, /* e.g "http" or port number */
        const struct addrinfo *hints,
        struct addrinfo **res);

/* 
 * node parameter is the hostname to connect to, or an IP address.
 * service parameter which can be a port number like "80", or the name of a particular service (found in the IANA Port List or the /etc/services file on your Unix machine) like "http" or "ftp" ro "telnet" or "smtp" or whatever.
 * Finally, the hints parameter points to a struct addrinfo that you've already filled out with relevant information
 */

/* Sample call if you're a server who wants to listen on your host's IP address, port 3490.
 * This doesn't actually do any listening or network setup: it merely sets up structures we'll use later;
 */

int status;
struct addrinfo hints;
struct addrinfo *servinfo;  /* Will point to the results */

memset(&hints, 0, sizeof hints);  /* make sure the struct is empty */
hints.ai_family = AF_UNSPEC; /* don't care IPv4 or IPv6 */
hints.ai_socktype = SOCK_STREAM; /* TCP stream sockets */
hints.ai_flags = AI_PASSIVE; /* fill in my IP for me */

if ((status = getaddrinfo(NULL, "3490", &hints, &servinfo)) != 0 ) {
    fprintf(stderr, "gal_error: %s\n", gai_strerror(status));
    exit(1);
}


/* servinfo now points to a linked list of 1 or more
 * struct addrinfos
 * ... do everything until you don't need servinfo anymore  ...
 */

freeaddrinfo(servinfo); /* Free the linked list */

/* Notice that I set ai_family to AF_UNSPEC, thereby saying I don't care if we use IPv4 or IPv6, You can set it to AF_INET or AF_INET6 if you want one or the specifically
 * Also you'll see AI_PASSIVE flag there; this tells getaddrinfo() to assign the address of my local host to the socket structures. This is nice then you don't have to hardcode it.
 * Then we make the call. If there's an error (getaddrinfo() returns non-zero), we can print it out using the function gai_strerror(), as you see. If everything works properly, though, servinfo will point to a linked list of struct addrinfos, each of which contains a struct sockaddr of some kind that we can use later.
 * lastly, we free it all up with a call to freeaddrinfo().
 */



