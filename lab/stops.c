#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#define PORT 8080
int main()
{
int s;
char b[1024];
struct sockaddr_in a,ca;
socklen_t l=sizeof(ca);
s=socket(AF_INET,SOCK_DGRAM,0);
a.sin_family=AF_INET;
a.sin_addr.s_addr=INADDR_ANY;
a.sin_port=htons(PORT);
bind(s,(struct sockaddr*)&a,sizeof(a));
while(1)
{
recvfrom(s,b,sizeof(b),0,(struct sockaddr*)&ca,&l);
printf("received: %s\n",b);
sendto(s,"ACK",3,0,(struct sockaddr*)&ca,l);
}
}
