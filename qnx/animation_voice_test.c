#include "shared.h"
main()
{
 int id;unsigned frames=0;
 game_init(&plant,0,1);page=6;
 if(platform_start()<0){printf("FAIL task startup\n");return 1;}
 if(!voice_present || voice_fd<0){platform_stop();printf("FAIL no speech service/bank\n");return 1;}
 for(id=0;id<27;++id){
  station=id%4;voice_request(id,1);
  do {++anim;render();++frames;platform_update();} while(voice_busy && !qnx_task_fault);

 }
 platform_stop();platform_receipt();
 printf("ANIMATION frames=%u hits=%ld misses=%ld\n",frames,render_sprite_hits,render_sprite_misses);
 printf("MUSIC notes=%ld skipped=%ld\n",music_notes_played,music_skipped);
 printf("QNX VOICES played=%u faults=%u\n",voice_played,voice_faults);
 return voice_faults || qnx_task_fault;
}
