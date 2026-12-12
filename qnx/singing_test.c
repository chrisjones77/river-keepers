#include "shared.h"
main()
{
 int s,failures=0,seen=0,overlap=0;
 unsigned before,per[5];long start,notes;
 game_init(&plant,0,1);page=0;
 if(platform_start()<0){printf("FAIL startup\n");return 1;}
 if(!singing_ready){platform_stop();printf("FAIL missing song bank\n");return 1;}
 for(s=0;s<5;++s){
  page=s?6:0;station=s?s-1:0;
  voice_request(s,1);before=singing_phrases;start=qnx_clock();notes=music_notes_played;
  while(qnx_clock()-start<17000L){
   platform_update();
   if(singing_active){seen|=1<<(singing_active-1);if(music_notes_played>notes)++overlap;}
   notes=music_notes_played;++anim;render();
  }
  platform_update();per[s]=singing_phrases-before;
  if(!per[s])++failures;
 }
 /* Wait for an actual song, then prove instructional speech takes priority. */
 start=qnx_clock();
 while(!singing_active && qnx_clock()-start<15000L){platform_update();set_timer(0,1,1);}
 if(!singing_active)++failures;
 voice_request(5,1);if(singing_active||!voice_busy)++failures;
 notes=music_notes_played;set_timer(0,1,5);platform_update();
 if(music_notes_played!=notes)++failures;
 voice_stop();music_enabled=0;audio_call(2,0,0);
 if(music_sounding||singing_active)++failures;
 music_enabled=1;voice_enabled=0;audio_call(2,0,0);notes=music_notes_played;
 start=qnx_clock();while(qnx_clock()-start<8500L){platform_update();set_timer(0,1,1);if(singing_active)++failures;}
 if(music_notes_played<=notes)++failures;
 platform_stop();platform_receipt();
 for(s=0;s<5;++s)printf("SINGER %d phrases=%u\n",s,per[s]);
 printf("DUET seen=%d overlap=%d failures=%d notes=%ld skipped=%ld voicefaults=%u\n",seen,overlap,failures,music_notes_played,music_skipped,voice_faults);
 return failures || seen!=31 || overlap==0 || music_skipped || voice_faults || qnx_task_fault;
}
