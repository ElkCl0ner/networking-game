#include <arpa/inet.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#include "timestep_utils.h"
#include "server.h"
#include "game.h"

#define PORT 8888
#define MAX_SOCKETS 1024
#define BUFFER_SIZE 1024
#define TCP_QUEUE_SIZE 5
#define TICK_DURATION_MS 100

int main(int argc, char* argv[])
{
    // Setup server sockets
    int udpSockfd = socket(AF_INET, SOCK_DGRAM, 0);
    int tcpSockfd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    bind(udpSockfd, (struct sockaddr*) &serverAddr, sizeof(serverAddr));
    bind(tcpSockfd, (struct sockaddr*) &serverAddr, sizeof(serverAddr));

    listen(tcpSockfd, TCP_QUEUE_SIZE);

    printf("Server running on port %d...\n", PORT);

    // Listen
    struct pollfd fds[MAX_SOCKETS];
    fds[0].fd = udpSockfd;
    fds[0].events = POLLIN;
    fds[1].fd = tcpSockfd;
    fds[1].events = POLLIN;
    int numSockets = 2;
    char buffer[BUFFER_SIZE];

    struct game game;
    game.numPlayers = 0;
    game.players = (struct player*) malloc(MAX_SOCKETS * sizeof(struct player));

    struct timespec tickStart;
    clock_gettime(CLOCK_MONOTONIC, &tickStart);

    while (1)
    {
        int numEvents = poll(fds, numSockets, 0);
        if (numEvents < 0)
        {
            perror("poll\n");
            return 1;
            break;
        }

        if (fds[0].revents & POLLIN)
        {
            numEvents--;
            struct sockaddr_in clientAddr;
            socklen_t len = sizeof(clientAddr);
            int bytesReceived = recvfrom(udpSockfd, buffer, BUFFER_SIZE - 1, 0, (struct sockaddr*) &clientAddr, &len);
            handleUdpPacket(&game, &clientAddr, buffer, bytesReceived);
        }
        if (fds[1].revents & POLLIN)
        {
            numEvents--;
            int clientSockfd = accept(tcpSockfd, NULL, NULL);
            if (numSockets >= MAX_SOCKETS)
            {
                close(clientSockfd);
            }
            else
            {
                fds[numSockets].fd = clientSockfd;
                fds[numSockets++].events = POLLIN;
                struct player* player = createPlayer(&game, clientSockfd);
                printf("[TCP] New connection\n");
            }
        }
        for (int i = 2; i < numSockets; i++)
        {
            if (numEvents <= 0)
            {
                break;
            }

            if (!(fds[i].revents & (POLLIN | POLLOUT)))
            {
                continue;
            }

            numEvents--;

            if (fds[i].revents & POLLIN)
            {
                int bytesReceived = recv(fds[i].fd, buffer, BUFFER_SIZE - 1, 0);

                if (bytesReceived <= 0)
                {
                    close(fds[i].fd);
                    fds[i--] = fds[--numSockets];
                    destroyPlayer(&game, fds[i].fd);
                    printf("[TCP] Connection closed\n");
                    continue;
                }

                handleTcpPacket(&game, fds[i].fd, buffer, bytesReceived);
            }
            if (fds[i].revents & POLLOUT)
            {
                // TODO
            }
        }

        // Sleep until next tick
        struct timespec tickEnd;
        clock_gettime(CLOCK_MONOTONIC, &tickEnd);

        struct timespec temp;
        temp.tv_sec = 0;
        temp.tv_nsec = TICK_DURATION_MS * 1000000;
        tickStart = timespecAdd(&tickStart, &temp);

        temp = timespecSub(&tickStart, &tickEnd);

        nanosleep(&temp, NULL);
    }

    return 0;
}

