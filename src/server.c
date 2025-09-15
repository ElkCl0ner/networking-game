#include "server.h"

#include <stdio.h>

void handleUdpPacket(struct game* game, struct sockaddr_in* clientAddr, char* data, const int dataSize)
{
    int playerId;
    if (sscanf(data, "C %d", &playerId) == 1)
    {
        int playerIdx = findPlayerById(game, playerId);
        struct player* player = &(game->players[playerIdx]);
        registerPlayerUdpAddr(player, clientAddr);
        printf("[UDP] Registered player (ID=%d)\n", playerId);
    }
    else
    {
        data[dataSize] = '\0';
        printf("[UDP] %s\n", data);
    }
}

void sendUdpPacket(struct sockaddr_in* clientAddr, const char* data, const int dataSize)
{

}

void handleTcpPacket(struct game* game, int clientSockfd, char* data, const int dataSize)
{
    data[dataSize] = '\0';
    printf("[TCP] %s\n", data);
}

void sendTcpPacket(int clientSockfd, const char* data, const int dataSize)
{

}

