#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<sys/select.h>
#define PORT 8080
int main()
{
int s,n;
char b[1024],ack[1024];
struct sockaddr_in a;
socklen_t l=sizeof(a);
s=socket(AF_INET,SOCK_DGRAM,0);
a.sin_family=AF_INET;
a.sin_port=htons(PORT);
inet_pton(AF_INET,"127.0.0.1",&a.sin_addr);
while(1)
{
printf("enter msg: ");
fgets(b,sizeof(b),stdin);
sendto(s,b,strlen(b),0,(struct sockaddr*)&a,sizeof(a));
fd_set fds;
FD_ZERO(&fds);
FD_SET(s,&fds);
struct timeval t;
t.tv_sec=3;
t.tv_usec=0;
int r=select(s+1,&fds,NULL,NULL,&t);
if(r>0)
{
n=recvfrom(s,ack,sizeof(ack),0,NULL,NULL);
ack[n]='\0';
printf("got: %s\n",ack);
}
else
{
printf("timeout resend required\n");
}
}
}
