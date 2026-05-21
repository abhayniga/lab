#include<stdio.h>
int main()
{
int n,cap,rate,i,in[20],store=0,out;
printf("enter bucket capacity and output rate\n");
scanf("%d%d",&cap,&rate);
printf("enter number of inputs\n");
scanf("%d",&n);
printf("enter input packets\n");
for(i=0;i<n;i++)
{
scanf("%d",&in[i]);
}
printf("time\tinput\tstored\toutput\tstatus\n");
for(i=0;i<n;i++)
{
store+=in[i];
if(store>cap)
{
printf("%d\t%d\t%d\t%d\tdropped\n",i+1,in[i],store-rate,rate);
store=cap;
}
else
{
if(store>=rate)
{
out=rate;
store-=rate;
}
else
{
out=store;
store=0;
}
printf("%d\t%d\t%d\t%d\tsent\n",i+1,in[i],store,out);
}
}
return 0;
}
