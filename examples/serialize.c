#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

#define MAXSIZE 1024

typedef struct LogPayload LogPayload;

struct LogPayload
{
  char type[MAXSIZE];
  char message[MAXSIZE];
};

LogPayload CreateLogPayload(const char* type, const char* message)
{
  LogPayload lp = {0};

  size_t type_len = strnlen(type, MAXSIZE);
  size_t message_len = strnlen(message, MAXSIZE);

  memcpy(lp.type, type, type_len);
  memcpy(lp.message, message, message_len);

  return lp;
}

int main() 
{
  uint8_t buf[4192];
  const char* TYPE = "portdash";
  const char* MESSAGE = "[notification] EX-2 tsukoyomi";
  LogPayload lp = CreateLogPayload(TYPE, MESSAGE);

  memset(buf, 0, sizeof(buf));

  memcpy(buf, &lp, sizeof(LogPayload)); // serialize


  LogPayload lp2 = {0};
  memcpy(&lp2, buf, sizeof(lp2));

  printf("%s %s", lp2.type, lp2.message);
  

  return 0;
}
