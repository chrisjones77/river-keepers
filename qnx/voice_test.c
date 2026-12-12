#include "shared.h"
main()
{
 int id;
 game_init(&plant,0,1);
 if(platform_start()<0){printf("FAIL task startup\n");return 1;}
 if(!voice_present || voice_fd<0){platform_stop();printf("FAIL no speech service/bank\n");return 1;}
 for(id=0;id<27;++id){
  voice_request(id,1);
  do {set_timer(0,1,1);platform_update();} while(voice_busy && !qnx_task_fault);
  printf("VOICE %d faults=%u\n",id,voice_faults);
 }
 platform_stop();platform_receipt();
 printf("QNX VOICES played=%u faults=%u\n",voice_played,voice_faults);
 return voice_faults || qnx_task_fault;
}
