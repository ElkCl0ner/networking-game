#pragma once

#include <arpa/inet.h>

struct player
{
    int id;  // sockfd
    struct sockaddr_in udpAddr;
    float posX;
    float posY;
    int gold;
};

struct game
{
    int numPlayers;
    struct player* players;
};

int isPlayerInZone(struct player* player);
void updatePlayerGold(struct player* player);

struct player* createPlayer(struct game* game, int playerId);
void registerPlayerUdpAddr(struct player* player, struct sockaddr_in* udpAddr);
void destroyPlayer(struct game* game, int playerIdx);
int findPlayerById(struct game* game, int playerId);
void movePlayer(struct player* player, float deltaX, float deltaY);

