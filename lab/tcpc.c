#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#define PORT 8080
int main()
{
int s;
struct sockaddr_in a;
char b[1024]={0};
printf("creating socket\n");
s=socket(AF_INET,SOCK_STREAM,0);
printf("setting address\n");
a.sin_family=AF_INET;
a.sin_port=htons(PORT);
inet_pton(AF_INET,"127.0.0.1",&a.sin_addr);
printf("connecting to server\n");
connect(s,(struct sockaddr*)&a,sizeof(a));
printf("sending message\n");
send(s,"hello server",12,0);
recv(s,b,1024,0);
printf("message from server: %s\n",b);
close(s);
printf("connection closed\n");
return 0;
}
