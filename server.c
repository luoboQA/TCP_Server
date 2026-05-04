#include <stdio.h>      
#include <netinet/in.h> 
#include <sys/socket.h>
#include <sys/types.h>  
#include <unistd.h>    
#include <string.h>     

#define MAX_MESSAGE_SIZE 256

int main(void)
{
  //IPv4 地址结构体
  struct sockaddr_in server_sockaddr_in;
  
  //初始化结构体
  memset(&server_sockaddr_in, 0, sizeof(server_sockaddr_in));
  
  server_sockaddr_in.sin_family = AF_INET; //IPv4 协议族
  server_sockaddr_in.sin_addr.s_addr = htonl(INADDR_ANY); //监听所有网卡
  //监听端口
  const int port = 8080; 
  server_sockaddr_in.sin_port = htons(port);
  // 创建 TCP socket，返回文件描述符
  int socket_file_descriptor = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_file_descriptor < 0) {
    perror("socket failed");
    return 1;
  }
  
  // 设置端口复用，SO_REUSEADDR 允许立即重用端口，避免 "Address already in use" 错误
  int opt = 1;
  setsockopt(socket_file_descriptor, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
  
  if (bind(socket_file_descriptor, (struct sockaddr *)&server_sockaddr_in, sizeof(server_sockaddr_in)) < 0) {
    perror("bind failed");
    return 1;
  }
  
  if (listen(socket_file_descriptor, 5) < 0) {
    perror("listen failed");
    return 1;
  }
  
  printf("Server listening on port %d...\n", port);
  
  while (1) {  // 添加循环，持续接受连接
    struct sockaddr_in client_sockaddr_in;
    socklen_t len = sizeof(client_sockaddr_in);
    
    int connection_file_descriptor = accept(socket_file_descriptor, (struct sockaddr *)&client_sockaddr_in, &len);
    if (connection_file_descriptor < 0) {
      perror("accept failed");
      continue;
    }
    
    printf("Client connected!\n");
    
    char buffer[MAX_MESSAGE_SIZE] = {};
    int num_read = read(connection_file_descriptor, buffer, sizeof(buffer));
    if (num_read > 0) {
      printf("Received message: %s", buffer);
    }
    
    char status = 0;
    write(connection_file_descriptor, &status, 1);
    
    close(connection_file_descriptor);
    printf("Connection closed\n");
  }
  
  close(socket_file_descriptor);
  return 0;
}