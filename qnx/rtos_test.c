#include "shared.h"
main()
{
 long start,notes_before;
 unsigned before,frames=0,events=0,moves=0,keys=0;
 int dx,dy,k,sumx=0,sumy=0,polled;
 game_init(&plant,0,1);page=2;voice_enabled=0;
 if(platform_start()<0){printf("FAIL native task startup\n");return 1;}
 gfx_palette(0,4);gfx_palette(1,15);gfx_palette(2,11);gfx_palette(3,10);
 audio_call(2,0,0);notes_before=music_notes_played;before=audio_cycles;
 printf("RTOS READY\n");
 set_timer(0,1,4);
 start=qnx_clock();
 /* Intentionally redraw without polling either child for three seconds. */
 while(qnx_clock()-start<3000L){++anim;render();++frames;}
 audio_call(2,0,0);
 for(polled=0;polled<160;++polled){
  platform_update();platform_ball(&dx,&dy);k=gfx_key();
  if(dx||dy||k>=0){++events;if(dx||dy)++moves;if(k>=0)++keys;sumx+=dx;sumy+=dy;}
  if(!platform_pending() && input_reply.input_packet_count==0)break;
 }
 /* Native task continues music across CPU-heavy drawing; mute is explicit. */
 sound_enabled=0;audio_call(2,0,0);
 platform_stop();platform_receipt();
 printf("REDRAW frames=%u audio_cycles=%u notes=%ld\n",frames,audio_cycles-before,music_notes_played-notes_before);
 printf("REPLAY events=%u moves=%u keys=%u dx=%d dy=%d\n",events,moves,keys,sumx,sumy);
 printf("MUTED sounding=%d\n",music_sounding);
 return qnx_task_fault || qnx_children_joined!=2 || frames<2 || music_notes_played==notes_before || music_sounding;
}
