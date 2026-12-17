#include "shared.h"
main()
{
 int id;
 voice_init();
 if(!voice_present || voice_fd<0){printf("FAIL no speech service/bank\n");return 1;}
 for(id=0;id<27;++id){
  voice_request(id,1);
  while(voice_busy){voice_update();set_timer(0,1,1);}
  printf("VOICE %d faults=%u\n",id,voice_faults);
 }
 printf("QNX VOICES played=%u faults=%u\n",voice_played,voice_faults);
 return voice_faults?1:0;
}
