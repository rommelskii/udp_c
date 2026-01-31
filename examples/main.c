#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>


int LogBuffer(char* buffer);

int main() 
{
  char buf[4192];
  memset(buf, 0, sizeof(buf));
  int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  
  struct sockaddr_in serv, cli;
  memset(&serv, 0, sizeof(serv));

  serv.sin_family = AF_INET;
  serv.sin_port = htons(8080);
  serv.sin_addr.s_addr = INADDR_ANY;

  bind(sockfd, (const struct sockaddr*)&serv, sizeof(serv));
  socklen_t socklen = sizeof(cli);

  for(;;) 
  {
    int bytes_received = recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr*)&cli , &socklen);

    if (bytes_received < 0) 
    {
      printf("Error: failed to receive bytes");
      return -1;
    }

    if (LogBuffer(buf) < 0) 
    {
      const char* errmsg = "Log error: malformed log message received";
      size_t errmsg_len = strlen(errmsg);

      memcpy(buf, errmsg, errmsg_len+1);

      int bytes_sent = sendto(sockfd, buf, sizeof(buf), 0, (const struct sockaddr*)&cli, socklen);

      if (bytes_sent < 0) 
      {
        printf("Error reply error: failed to send error message to client\n");
        return -1;
      }
    }
  }
  return 0;
}


int LogBuffer(char* buffer) 
{
  char logging_buffer[2048];
  memset(logging_buffer, 0, sizeof(logging_buffer));

  const char* LOG_DATABASE = "/tmp/log.dummy";

  FILE* pfile = fopen(LOG_DATABASE, "a");

  if (pfile < 0) 
  {
    printf("Logging error: cannot open the log database\n");
    return -1;
  }

  if (snprintf(logging_buffer, sizeof(logging_buffer), "%s\n", buffer) < 0)
  {
    printf("Logging error: cannot write to logging buffer\n");
    return -1;
  }

  if (fputs(logging_buffer, pfile) < 0)
  {
    printf("Logging error: cannot write to the log database\n");
    return -1;
  }

  fclose(pfile);

  return 0;


}
