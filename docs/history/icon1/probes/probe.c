#include <stdio.h>
main()
{
 int t,s,m[4],r[4],i;
 t=fork();
 if(t==0){
  s=receive(0,m,8);r[0]=123;r[1]=my_ds();r[2]=s;r[3]=char_waiting(stdin);
  reply(s,r,8);
  for(i=0;i<4;++i){set_timer(0,1,1);}
  exit(0);
 }
 printf("FORK %d EMPTY %d\n",t,creceive(0,m,8));
 m[0]=7;s=send(t,m,r,8);printf("SEND %d REPLY %d DS %u PARENT %u KEY %d\n",s,r[0],r[1],r[2],r[3]);
 printf("WAIT %d\n",wait());return 0;
}
