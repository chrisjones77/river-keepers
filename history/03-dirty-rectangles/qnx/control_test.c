#include "shared.h"
main()
{
 int failures=0;
 long notes;
 unsigned clips;
 game_init(&plant,0,1);page=2;voice_enabled=0;
 if(platform_start()<0){printf("FAIL task startup\n");return 1;}
 audio_call(2,0,0);set_timer(0,1,10);audio_call(2,0,0);
 if(music_notes_played==0)++failures;
 sound_enabled=0;audio_call(2,0,0);notes=music_notes_played;
 set_timer(0,1,10);audio_call(2,0,0);
 if(music_sounding || music_notes_played!=notes)++failures;
 sound_enabled=1;music_enabled=0;audio_call(2,0,0);
 set_timer(0,1,10);audio_call(2,0,0);
 if(music_sounding || music_notes_played!=notes)++failures;
 music_enabled=1;audio_call(2,0,0);set_timer(0,1,10);audio_call(2,0,0);
 if(music_notes_played<=notes)++failures;
 clips=voice_played;voice_request(1,1);
 if(voice_played!=clips || voice_busy)++failures;
 voice_enabled=1;voice_request(1,1);set_timer(0,1,5);audio_call(2,0,0);
 if(voice_played!=clips+1)++failures;
 voice_stop();if(voice_busy)++failures;
 platform_stop();platform_receipt();
 printf("CONTROLS mute music resume voices cancel failures=%d\n",failures);
 return failures || qnx_task_fault;
}
