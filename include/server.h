#pragma once

#include <arpa/inet.h>
#include <poll.h>

#include "game.h"

void handleUdpPacket(struct game* game, struct sockaddr_in* clientAddr, char* data, const int dataSize);
void sendUdpPacket(struct sockaddr_in* clientAddr, const char* data, const int dataSize);
void handleTcpPacket(struct game* game, int clientSockfd, char* data, const int dataSize);
void sendTcpPacket(int clientSockfd, const char* data, const int dataSize);

