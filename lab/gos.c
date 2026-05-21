#include<stdio.h>
#include<string.h>
#include<arpa/inet.h>
#include<unistd.h>
#define PORT 8080
int main()
{
int s,expected=0;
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
int seq=b[0]-'0';
printf("frame %d:%s\n",seq,b+1);
if(seq==expected)
{
printf("ok\n");
expected++;
}
else
{
printf("out of order\n");
}
char ack[10];
sprintf(ack,"%d",expected-1);
sendto(s,ack,strlen(ack),0,(struct sockaddr*)&ca,l);
}
}
