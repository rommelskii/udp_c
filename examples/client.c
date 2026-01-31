#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() 
{
  char* message = "dumbo octopus foo bar baz";

  int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  struct sockaddr_in target;

  target.sin_family = AF_INET;
  target.sin_port = htons(8080);
  target.sin_addr.s_addr = inet_addr("127.0.0.1");
  
  sendto(sockfd, message, strlen(message), 0, (struct sockaddr*)&target, sizeof(target));

  return 0;
}
