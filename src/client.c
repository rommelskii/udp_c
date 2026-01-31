#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAXSIZE 2048
#define PORT 7192

int main(int argc, char* argv[]) 
{
  int sockfd;
  char cmdbuf[MAXSIZE];
  char payloadbuf[MAXSIZE];
  char addrbuf[INET_ADDRSTRLEN];
  struct sockaddr_in cli;

  if (argc < 3)  
  {
    printf("Usage: client (unicast | broadcast) (payload) (destination ip)\n");
    return -1;
  }

  //safely extract contents of arguments
  memset(cmdbuf, 0, sizeof(cmdbuf));
  memset(addrbuf, 0, sizeof(addrbuf));
  memcpy(cmdbuf, argv[1], strnlen(argv[1], sizeof(cmdbuf))+1);
  memcpy(payloadbuf, argv[2], strnlen(argv[2], sizeof(payloadbuf))+1);

  sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) 
  {
    perror("socket failed");
    return -1;
  }

  if (argc >= 4) // copy destination of unicast and set to sockaddr
  {
    memcpy(addrbuf, argv[3], strnlen(argv[3], sizeof(addrbuf))+1);
    cli.sin_addr.s_addr = inet_addr(addrbuf);
  } else { // else broadcast and set socket appropriately
    cli.sin_addr.s_addr = INADDR_BROADCAST;

    int broadcast_enable = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_BROADCAST, &broadcast_enable, sizeof(broadcast_enable));
  }

  cli.sin_family = AF_INET;
  cli.sin_port = htons(PORT);

  int bytes_sent = sendto(sockfd, payloadbuf, strnlen(payloadbuf, sizeof(payloadbuf)), 0, (struct sockaddr*)&cli, sizeof(cli));
  if (bytes_sent < 0) 
  {
    perror("sendto failed");
    return -1;
  }

  close(sockfd);

  return 0;
}

