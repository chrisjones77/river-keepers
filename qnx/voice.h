/* Native QNX Speech Administrator owns the hardware; original 27 game clips. */
#include "voice_clips.h"
#include "voice_index.h"
static int voice_enabled=1,voice_present,voice_busy,voice_id=-1;
static int voice_fd=-1,voice_dirty,voice_seen_page=-1,voice_seen_station=-1;
static unsigned voice_played,voice_faults,voice_pos,voice_length;
static long voice_started,voice_retry_at=-10000L,voice_last_tick,voice_max_gap;
static unsigned long voice_failed_mask;
static int voice_admin;
static FILE *voice_file;
static struct {int command,count;unsigned char frames[480];} voice_msg,voice_reply;
#include "speech_worker.h"
#include "singing.h"
static void voice_stop(void){
 if(!qnx_audio_owner){audio_call(4,0,0);return;}
 if(voice_busy && speech_worker_tid){speech_reset=1;speech_done=0;}
 voice_busy=0;singing_active=0;voice_pos=voice_length=0;
}
static void voice_init(void){
 if(!qnx_audio_owner)return;
#ifndef PLANT_ICON2
 voice_admin=speech_tid(19);voice_present=voice_admin>0;
 voice_file=fopen("/plant/voices","r");voice_fd=voice_file?1:-1;singing_init();
#endif
}
static void voice_update(void){
 unsigned n,i,at;int completed;long now,gap,elapsed;
 if(!qnx_audio_owner)return;
 speech_poll();if(!voice_busy)return;
 if(!sound_enabled||!voice_enabled){voice_stop();return;}
 now=MUSIC_NOW();gap=now-voice_last_tick;if(gap<0)gap+=1000000L;
 if(gap>voice_max_gap)voice_max_gap=gap;voice_last_tick=now;
 elapsed=now-voice_started;if(elapsed<0)elapsed+=1000000L;
 if(elapsed>6000L){++voice_faults;if(!singing_active&&voice_id>=0)voice_failed_mask|=1UL<<voice_id;voice_stop();return;}
 if(voice_pos<voice_length){
  n=voice_length-voice_pos;if(n>40)n=40;

  if(!speech_inflight && !speech_done && !speech_reset){
  voice_msg.command=1;voice_msg.count=n;
  if(singing_active){
   at=(singing_active-1)*972+voice_pos*12;
   memcpy(voice_msg.frames,singing_bank+at,n*12);
   for(i=0;i<n;++i)if(voice_msg.frames[i*12+1])
    voice_msg.frames[i*12+1]=singing_pitch[singing_active-1][singing_key][(voice_pos+i)/20];
  }else{
  fseek(voice_file,(long)qnx_voice_offset[voice_id]+voice_pos*12L,0);
  if(fread(voice_msg.frames,12,n,voice_file)!=n){++voice_faults;voice_stop();return;}
  }
  }
  completed=speech_transfer();if(!completed)return;
  if(completed<0){++voice_faults;voice_stop();return;}
  if(voice_reply.command!=1){voice_pos+=n;if(singing_active)singing_frames+=n;}
 }else {
  /* Server reply 3 means idle (status byte zero), not still speaking.
     Allow the queued final frame to reach the device before checking idle. */
  if(elapsed<(long)voice_length*25L+150L)return;
  voice_msg.command=1;voice_msg.count=0;
  completed=speech_transfer();
  if(completed<0){++voice_faults;voice_stop();return;}
  if(completed>0 && voice_reply.command==3){voice_busy=0;singing_active=0;}
 }
}
static void voice_request(int id,int replace){
 long elapsed;
 if(!qnx_audio_owner){voice_id=id;voice_dirty=1;audio_call(3,id,replace);return;}
#ifdef PLANT_ICON2
 if(qnx_context_voice==1 && id==1 && voice_enabled && sound_enabled)pump_reaction=2;
 return;
#endif
 if(id<0 || id>=VOICE_COUNT)return;
 elapsed=MUSIC_NOW()-voice_retry_at;if(elapsed<0)elapsed+=1000000L;
 if(!replace && (voice_busy||elapsed<8000L))return;
 if(!replace)voice_retry_at=MUSIC_NOW();
 music_pause();voice_stop();singing_quiet=MUSIC_NOW();voice_id=id;voice_dirty=1;
 if(!voice_present||!voice_enabled||!sound_enabled||voice_fd<0)return;
 voice_length=qnx_voice_frames[id];voice_pos=0;voice_started=MUSIC_NOW();voice_last_tick=voice_started;
 voice_busy=1;++voice_played;
}
