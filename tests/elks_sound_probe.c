/* Solo ICON speaker-driver check. Electrical activity, not listening evidence. */
#include <stdio.h>
#include <sys/time.h>
#include "icon-sound.h"
static unsigned speaker(void)
{
 unsigned v;
 asm volatile ("inb %%dx,%%al" : "=a"(v) : "d"(0xf985));
 return v & 8;
}
static long now(void)
{
 struct timeval t;
 gettimeofday(&t,0);
 return (t.tv_sec%1000L)*1000L+t.tv_usec/1000L;
}
static unsigned edges(int ms)
{
 long start=now(),elapsed;
 unsigned last=speaker(),v,n=0;
 do {
  v=speaker(); if(v!=last) {++n;last=v;}
  elapsed=now()-start; if(elapsed<0)elapsed+=1000000L;
 } while(elapsed<ms);
 return n;
}
int main(void)
{
 unsigned quiet,playing,stopped;
 sound_open();nosound();quiet=edges(250);
 tone(220);playing=edges(1000);nosound();stopped=edges(250);
 printf("speaker edges: quiet=%u playing=%u stopped=%u\n",quiet,playing,stopped);
 if(quiet || stopped || playing<300 || playing>550) return 1;
 puts("PASS ICON speaker starts and stops");return 0;
}
