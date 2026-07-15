#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

#define PACKET_SIZE 164

typedef struct {
    unsigned int seq;
    char payload[160];
} __attribute__((packed)) FramePacket;

int main() {
    int sock_in = socket(AF_INET, SOCK_DGRAM, 0);
    int sock_out = socket(AF_INET, SOCK_DGRAM, 0);

    // SO_REUSEADDR to instantly clear locked ports
    int opt = 1;
    setsockopt(sock_in, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr_in = {.sin_family = AF_INET, .sin_port = htons(47002), .sin_addr.s_addr = inet_addr("127.0.0.1")};
    struct sockaddr_in addr_out = {.sin_family = AF_INET, .sin_port = htons(47020), .sin_addr.s_addr = inet_addr("127.0.0.1")};

    if (bind(sock_in, (struct sockaddr*)&addr_in, sizeof(addr_in)) < 0) { 
        perror("bind sock_in"); 
        exit(1); 
    }

    while (1) {
        fd_set read_fds;
        FD_ZERO(&read_fds);
        FD_SET(sock_in, &read_fds);

        struct timeval tv = {.tv_sec = 0, .tv_usec = 1000}; 
        int ret = select(sock_in + 1, &read_fds, NULL, NULL, &tv);

        if (ret > 0 && FD_ISSET(sock_in, &read_fds)) {
            FramePacket pkt;
            int len = recvfrom(sock_in, &pkt, sizeof(pkt), 0, NULL, NULL);
            if (len == PACKET_SIZE) {
                // Forward directly to player at zero-latency
                sendto(sock_out, &pkt, PACKET_SIZE, 0, (struct sockaddr*)&addr_out, sizeof(addr_out));
            }
        }
    } // End of while(1) loop

    close(sock_in);
    close(sock_out);
    return 0;
}