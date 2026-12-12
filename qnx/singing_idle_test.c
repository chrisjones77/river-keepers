#include "shared.h"
main()
{
 long start;int failures=0;
 game_init(&plant,0,1);music_enabled=0;voice_enabled=0;
 if(platform_start()<0)return 1;
 start=qnx_clock();while(qnx_clock()-start<25000L){platform_update();set_timer(0,1,1);}
 voice_enabled=1;voice_request(1,1);
 start=qnx_clock();while(voice_busy && qnx_clock()-start<7000L){platform_update();set_timer(0,1,1);}
 if(voice_busy||voice_faults||voice_played!=1)++failures;
 platform_stop();platform_receipt();
 printf("IDLE voiceplayed=%u failures=%d\n",voice_played,failures);
 return failures||speech_worker_fault||!speech_joined;
}
