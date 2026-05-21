#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#define PORT 8080
int main()
{
int s,n;
struct sockaddr_in a,ca;
socklen_t l=sizeof(ca);
char b[1024]={0};
printf("creating socket\n");
s=socket(AF_INET,SOCK_DGRAM,0);
printf("setting address\n");
a.sin_family=AF_INET;
a.sin_addr.s_addr=INADDR_ANY;
a.sin_port=htons(PORT);
printf("binding socket\n");
bind(s,(struct sockaddr*)&a,sizeof(a));
printf("waiting for message\n");
n=recvfrom(s,b,1024,0,(struct sockaddr*)&ca,&l);
b[n]='\0';
printf("message from client: %s\n",b);
sendto(s,"hello client",12,0,(struct sockaddr*)&ca,l);
printf("message sent\n");
close(s);
printf("socket closed\n");
return 0;
}
