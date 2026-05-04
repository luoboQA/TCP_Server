#include <arpa/inet.h>
#include <stdio.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>

#define MAX_MESSAGE_SIZE 256

int main()
{
  struct sockaddr_in server_sockaddr_in;
  memset(&server_sockaddr_in, 0, sizeof(server_sockaddr_in));
  
  server_sockaddr_in.sin_family = AF_INET;
  server_sockaddr_in.sin_addr.s_addr = inet_addr("127.0.0.1");
  server_sockaddr_in.sin_port = htons(8080);  
  
  int socket_file_descriptor = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_file_descriptor < 0) {
    perror("socket failed");
    return 1;
  }
  
  if (connect(socket_file_descriptor, (struct sockaddr *)&server_sockaddr_in, sizeof(server_sockaddr_in)) < 0) {
    perror("connect failed");
    return 1;
  }
  
  char buffer[MAX_MESSAGE_SIZE] = {};
  printf("Enter a message:\n");
  
  fgets(buffer, MAX_MESSAGE_SIZE, stdin);
  
  // 发送实际输入的长度，而不是整个缓冲区
  int len = strlen(buffer);
  write(socket_file_descriptor, buffer, len);
  
  int num_read = read(socket_file_descriptor, buffer, sizeof(buffer));
  if (num_read > 0) {
    printf("Status: %d\n", buffer[0]);
  }
  
  close(socket_file_descriptor);
  return 0;
}