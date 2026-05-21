#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<sys/select.h>
#define PORT 8080
#define WIN 3
int main()
{
int s,base=0,next=0,n;
char b[1024],ack[10];
struct sockaddr_in a;
socklen_t l=sizeof(a);
s=socket(AF_INET,SOCK_DGRAM,0);
a.sin_family=AF_INET;
a.sin_port=htons(PORT);
inet_pton(AF_INET,"127.0.0.1",&a.sin_addr);
while(1)
{
while(next<base+WIN)
{
printf("frame%d:",next);
fgets(b,sizeof(b),stdin);
char pkt[1100];
pkt[0]=next+'0';
strcpy(pkt+1,b);
sendto(s,pkt,strlen(pkt),0,(struct sockaddr*)&a,sizeof(a));
printf("sent%d\n",next);
next++;
}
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
int acks=atoi(ack);
printf("ack%d\n",acks);
base=acks+1;
}
else
{
printf("timeout resend\n");
next=base;
}
}
}
