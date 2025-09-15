#include "game.h"

int isPlayerInZone(struct player* player)
{
    if (
        0.f <= player->posX &&
        player->posX <= 5.f &&
        0.f <= player->posY &&
        player->posY <= 5.f
    )
    {
        return 1;  // true
    }
    return 0;  // false
}

void updatePlayerGold(struct player* player)
{
    if (isPlayerInZone(player))
    {
        player->gold += 1;
    }
    else
    {
        player->gold -= 1;
    }
}

struct player* createPlayer(struct game* game, int playerId)
{
    game->players[game->numPlayers].id = playerId;
    game->players[game->numPlayers].posX = 0.f;
    game->players[game->numPlayers].posY = 0.f;
    game->players[game->numPlayers].gold = 0;
    return &(game->players[game->numPlayers++]);
}

void registerPlayerUdpAddr(struct player* player, struct sockaddr_in* udpAddr)
{
    player->udpAddr = *udpAddr;
}

void destroyPlayer(struct game* game, int playerId)
{
    // game
}

int findPlayerById(struct game* game, int playerId)
{
    for (int i = 0; i < game->numPlayers; i++)
    {
        if (game->players[i].id == playerId)
        {
            return i;
        }
    }
    return -1;
}

void movePlayer(struct player* player, float deltaX, float deltaY)
{
    player->posX += deltaX;
    player->posY += deltaY;
}

