#include "shared.h"
main()
{
 long start,total,maximum,duration,totals[12],maxima[12];
 int i,phase,s;
 game_init(&plant,0,1);voice_enabled=0;page=6;
 if(platform_start()<0){printf("FAIL startup\n");return 1;}
 graphics_yield=music_update;
 for(s=0;s<4;++s){
  station=s;render();
  for(phase=0;phase<3;++phase){
   total=maximum=0;
   for(i=0;i<6;++i){
    platform_update();pointer_x=150+(i%2)*12;
    if(phase)anim=(anim+1)%120;
    start=qnx_clock();render();duration=qnx_clock()-start;
    total+=duration;if(duration>maximum)maximum=duration;
   }
   totals[s*3+phase]=total;maxima[s*3+phase]=maximum;
  }
 }
 platform_stop();platform_receipt();
 for(s=0;s<4;++s)for(phase=0;phase<3;++phase)printf("BENCH station=%d phase=%d frames=6 total=%ld max=%ld\n",s,phase,totals[s*3+phase],maxima[s*3+phase]);
 printf("CACHE hits=%ld misses=%ld bytes=%ld rects=%ld presents=%ld\n",render_sprite_hits,render_sprite_misses,qnx_blit_bytes,qnx_blit_rects,qnx_presents);
 printf("BENCH DONE music=%ld skipped=%ld voices=%u faults=%u\n",music_notes_played,music_skipped,voice_played,voice_faults);
 return qnx_task_fault;
}
