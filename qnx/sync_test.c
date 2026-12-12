#include "shared.h"
main()
{
 long start,began,ended,notes;int step,failures=0;
 game_init(&plant,0,1);page=6;station=0;
 if(platform_start()<0){printf("FAIL startup\n");return 1;}
 start=qnx_clock();
 while(!singing_active && qnx_clock()-start<15000L){platform_update();set_timer(0,1,1);}
 began=qnx_clock();step=music_step;notes=music_notes_played;
 if(!singing_active)++failures;
 while(singing_active && qnx_clock()-began<6000L){platform_update();set_timer(0,1,1);}
 ended=qnx_clock();
 if(ended-began>2600 || ended-began<1900 || music_notes_played-notes<6 || step%32>1)++failures;
 platform_stop();platform_receipt();
 printf("SYNC duration=%ld onsetstep=%d notes=%ld skipped=%ld failures=%d\n",ended-began,step,music_notes_played-notes,music_skipped,failures);
 return failures||voice_faults||music_skipped||qnx_task_fault;
}
