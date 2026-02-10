#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include <sys/types.h> 
#include <sys/socket.h> 
#include <netinet/in.h> 
#include <netdb.h> 
#include <fcntl.h> 
#define ERROR

int main(){

int s1,s2,s3,s4,s5,s6,s7,s8,s9,b1,b2;
int longaddr;
struct sockaddr_in grs;
grs.sin_family = AF_INET;
grs.sin_port = htons(2000);
grs.sin_addr.s_addr=0;
longaddr=sizeof(grs);
s1 = socket(AF_UNIX,SOCK_STREAM,IPPROTO_TCP);
printf("s1= %d,\n", s1); 
s2 = socket(AF_UNIX,SOCK_DGRAM,IPPROTO_UDP);
printf("s2= %d,\n", s2);
s3 = socket(AF_UNIX,SOCK_DGRAM,0);
printf("s3= %d,\n", s3); 
s4 = socket(AF_UNIX,SOCK_STREAM,0);
printf("s4= %d,\n", s4); 
s5 = socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
printf("s5= %d,\n", s5); 
s6 = socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);
printf("s6= %d,\n", s6);
s7 = socket(AF_INET,SOCK_STREAM,0);
printf("s7= %d,\n", s7);
s8 = socket(AF_INET,SOCK_DGRAM,0);
printf("s8= %d,\n", s8);
s9 = socket(AF_INET,SOCK_RAW,IPPROTO_IP);
printf("s9= %d,\n", s9);

b1 = bind(s1, (struct sockaddr*)&grs, longaddr);
printf("ErrBind b1 = %d,\n", b1);
b2 = bind(s5, (struct sockaddr*)&grs, longaddr);
printf("ErrBind b2 = %d,\n", b2);
return 0;
}