#include <assert.h>
#define PLANT_RETAINED_RENDER 1
#define PLANT_SINGING 1
static int singing_active;
static const int singing_actors[5]={4,2,0,1,3};
static const char *singing_lines[5]={"DUM DEE DUM DOO","QUACK A DOO DAH","BOM BA DEE DUM","DOO BEE DEE DOO","BEEP BOP BEEP BOOP"};
#define PLANT_PLATFORM_HEADER "test-platform.h"
#define PLANT_SOUND_HEADER "elks_sound.h"
#define main plant_main
#include "frontend.c"
#undef main
static unsigned checks;
static void compare_frame(void){
 unsigned char saved[19200];int i,ow=walker,old_title;
 Game before=plant;
 render();old_title=title_ready;memcpy(saved,graphics_pixels,19200);
 assert(!memcmp(&plant,&before,sizeof(plant)));
 walker=ow;render_reference=1;render_base=0;title_ready=0;title_grade=-1;
 render_full();pointer_picture();render_reference=0;
 for(i=0;i<19200;++i)if(graphics_pixels[i]!=display[i]){
  fprintf(stderr,"Mismatch page=%d station=%d challenge=%d stage=%d anim=%lu x=%d y=%d got=%02x ref=%02x\n",page,station,challenge,stage,(unsigned long)anim,i%80*4,i/80,display[i],graphics_pixels[i]);
  graphics_save("build/retained-reference.ppm");memcpy(graphics_pixels,display,19200);graphics_save("build/retained-actual.ppm");exit(1);
 }
 memcpy(graphics_pixels,saved,19200);title_ready=old_title;++checks;
}
int main(void){
 int p,s,j,k,a;unsigned long prior;
 assert(sizeof(plant)<=3136);
 game_init(&plant,0,1);motion=1;voice_enabled=0;music_enabled=0;
 lesson_a="HELLO";lesson_b="TEST";
 for(p=0;p<5;++p){page=p==0?2:p==1?6:p==2?9:p==3?10:12;
  for(s=0;s<4;++s){station=s;walker=45+s*76;
   for(a=INSPECT;a<=VERIFY;++a){challenge=a;lesson_action=a;
    for(k=0;k<4;++k){stage=k;revealed=7;plant.sampled=k%2;plant.verified=k==3;carrying=k%2;
     for(j=0;j<27;++j){anim=j;stub_clock=j*100;pointer_x=(j*37)%320;pointer_y=(j*43)%240;compare_frame();
      prior=copied;pointer_x=(pointer_x+12)%320;compare_frame();assert(copied-prior<=512);
     }
    }
   }
  }
 }
 page=6;voice_enabled=1;
 for(s=0;s<4;++s){station=s;voice_id=1+s;voice_started=0;
  for(j=0;j<30;++j){voice_busy=j%5!=0;stub_clock=j*100;anim=j;compare_frame();}
 }
 voice_busy=0;voice_id=-1;voice_enabled=0;
 page=2;station=3;walker=45;
 for(j=0;j<40;++j){++anim;compare_frame();}
 page=0;title_ready=0;render_valid=0;
 for(a=0;a<4;++a){music_title_act=a;for(j=0;j<65;++j){anim=j;pointer_x=j*17%320;pointer_y=j*31%240;stub_clock=j*100;compare_frame();}}
 motion=0;page=6;station=2;compare_frame();prior=copied;
 stub_clock+=1000;assert(!render_animation_due());compare_frame();assert(copied-prior<=512);
 motion=1;assert(render_animation_due());assert(!render_animation_due());
 page=6;station=1;render();
 prior=copied;++anim;pointer_x=300;pointer_y=210;render_pointer_priority=1;render();assert(copied-prior<=512);compare_frame();
 voice_enabled=1;voice_id=-1;page=6;
 for(s=1;s<=5;++s){station=(s+3)%4;singing_active=s;voice_busy=1;
  for(j=0;j<12;++j){++anim;stub_clock+=100;voice_started=stub_clock;compare_frame();}
  singing_active=0;voice_busy=0;compare_frame();
 }
 voice_enabled=0;
 cache_available=0;
 for(p=0;p<5;++p){page=p==0?0:p==1?6:p==2?9:p==3?10:12;
  for(j=0;j<10;++j){++anim;pointer_x=j*31;pointer_y=j*23;compare_frame();}
 }
 cache_available=1;compare_frame();
 assert(render_sprite_hits>0);assert(render_sprite_misses>0);
 printf("PASS %u pixel-exact retained frames; sprite hits=%ld misses=%ld\n",checks,render_sprite_hits,render_sprite_misses);
 return 0;
}
