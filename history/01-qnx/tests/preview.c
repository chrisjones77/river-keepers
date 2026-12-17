#include <stdio.h>
#include <string.h>
#include "ui.h"
int main(int argc,char **argv)
{
 Game g; int s,screen,i; char path[256];
 if(argc!=2 || strlen(argv[1])>200) return 2;
 for(s=0;s<3;++s) {
  game_init(&g,s,1);
  for(i=0;i<3;++i) game_action(&g,WAIT);
  for(screen=2;screen<=6;++screen) {
   sprintf(path,"%s/host-preview-%d-%d.ppm",argv[1],s,screen);
   graphics_screen(&g,screen); if(!graphics_save(path)) return 1;
  }
 }
 puts("15 HOST PREVIEWS written; these are not guest captures."); return 0;
}
