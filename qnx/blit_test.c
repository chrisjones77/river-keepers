#include "shared.h"
main()
{
 unsigned char p[1440];
 unsigned at=59520,snapshot=62400;
 int w,h=80,i,row,col,ix,mask,source,expected,failures=0;
 long checks=0;
 game_init(&plant,0,1);voice_enabled=0;music_enabled=0;
 if(platform_start()<0){printf("FAIL startup\n");return 1;}
 if(!platform_cache_init()){platform_stop();printf("FAIL cache allocation\n");return 1;}
 for(i=0;i<1440;++i)p[i]=(i*13+7)&255;
 platform_cache_write(at,p,1440);
 for(i=0;i<1440;++i)p[i]=i%4==0?0:i%4==1?255:i%4==2?85:170;
 platform_cache_write(at+1440,p,1440);
 for(w=1;w<=18;++w){
  platform_update();memset(graphics_pixels,60,19200);
  platform_sprite_blend(at,graphics_pixels+83,w,h);
  for(i=0;i<19200;++i){
   row=i/80-1;col=i%80-3;expected=60;
   if(row>=0&&row<h&&col>=0&&col<w){ix=row*w+col;source=(ix*13+7)&255;mask=ix%4==0?0:ix%4==1?255:ix%4==2?85:170;expected=(60&~mask)|(source&mask);}
   if(graphics_pixels[i]!=expected)++failures;
   ++checks;
  }
 }
 platform_cache_write(snapshot,(unsigned char *)&plant,sizeof(plant));
 if(render_game_changed())++failures;
 ++plant.anon3_tick;if(!render_game_changed())++failures;
 platform_stop();platform_receipt();
 printf("BLITTER checks=%ld failures=%d\n",checks,failures);
 return failures!=0 || qnx_task_fault;
}
