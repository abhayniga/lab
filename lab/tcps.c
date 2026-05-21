#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#define PORT 8080
int main()
{
int s,c;
struct sockaddr_in a,ca;
socklen_t l=sizeof(ca);
char b[1024]={0};
printf("creating socket\n");
s=socket(AF_INET,SOCK_STREAM,0);
printf("setting address\n");
a.sin_family=AF_INET;
a.sin_addr.s_addr=INADDR_ANY;
a.sin_port=htons(PORT);
printf("binding socket\n");
bind(s,(struct sockaddr*)&a,sizeof(a));
printf("listening\n");
listen(s,5);
printf("waiting for client\n");
c=accept(s,(struct sockaddr*)&ca,&l);
printf("client connected\n");
recv(c,b,1024,0);
printf("message from client: %s\n",b);
send(c,"hello",5,0);
printf("message sent\n");
close(c);
close(s);
printf("connection closed\n");
return 0;
}
