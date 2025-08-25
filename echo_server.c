#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>

#define SERVER_PORT 1001

int main(void){
    int sock;        //代表信箱
    struct sockaddr_in server_addr;  //代表标签
    
    //1.创建接收方信箱
    sock = socket(AF_INET, SOCK_STREAM, 0);

    //2.清空标签，写上地址和端口号。
    bzero(&server_addr, sizeof(server_addr)); 

    server_addr.sin_family = AF_INET;  //选择协议族IPV4
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);  //监听本机所有IP地址
    server_addr.sin_port = htons(SERVER_PORT); //绑定端口号
    
    //实现标签贴到信箱上
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    
    //把信箱挂载到传达室，这样，就可以接收到信件了
    listen(sock, 128);    //同时允许接收链接数量
    
    //万事俱备，只等来信
    printf("等待客户端连接\n");

    int done = 1;
    while(done){
        struct sockaddr_in client;
        int client_sock;
        char client_ip[64];

        socklen_t client_addr_len;
        client_addr_len = sizeof(client);
        accept(sock, (struct sockaddr *)&client, &client_addr_len);
        
        //打印客户端IP地址k和端口号
        printf("client ip: %s\t port : %d\n",
                inet_ntop(AF_INET, &client.sin_addr.s_addr, client_ip, sizeof(client_ip)), 
                ntohs(client.sin_port)
                    );
    }
    return 0;
}
