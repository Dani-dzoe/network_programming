/** 
 * send() recv() - For communicating over stream sockets or connected datagram sockets. 
 * These are blocking calls: recv() will block until there is some data ready to receive. send() will also block when data you are trying to send it somehow jambled up, but that is rarer.
 */

int send(int sockfd, const void *msg, int len, int flags);

/* Sample code for msg */
char *msg = "Daniel was here";
int len, bytes_sent;
...

len = strlen(msg);

bytes_sent = send(sockfd, msg, len(msg), 0);
/* send() returns the number of bytes actually sent out */

int recv(int sockfd, void *buf, int len, int flags);

/**
 * sendto() and recvfrom() - Talk to me DGRAM-style
 * where does this leave me with unconnected datagram sockets?
 * Since datagram sockets aren't connected to a remote host, we need to send the "destination address"
 */

int sendto(int sockfd, const void *msg, int len, unsigned int flags, const struct sockaddr *to, socklen_t tolen);

int recvfrom(int sockfd, void *buf, int len, unsigned int flags, struct sockaddr *from, int *fromlen);




