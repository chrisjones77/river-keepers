/* Nonblocking TMS5220 Speak External driver. No chip on fileserver/Solo.
 * Protocol follows icon-elks apps/speech/icon-speech.h (MIT).
 * One short clip at a time; scene changes cancel, retries never build a queue. */
#include <fcntl.h>
#include <unistd.h>
#include "voice_clips.h"
#ifndef VOICE_STATUS
#ifdef WRBG_ELKS
static unsigned char voice_status(void)
{
 unsigned short v;
 asm volatile("inb %%dx,%%al" : "=a"(v) : "d"(0xFA01));
 return v&255;
}
static void voice_write(unsigned char v)
{
 unsigned short w=v;
 asm volatile("outb %%al,%%dx" : : "a"(w),"d"(0xFA01));
}
#define VOICE_STATUS() voice_status()
#define VOICE_WRITE(v) voice_write(v)
#else
#define VOICE_STATUS() 255
#define VOICE_WRITE(v) ((void)(v))
#endif
#endif
static int voice_enabled=1,voice_present,voice_busy,voice_id=-1;
static int voice_fd=-1,voice_dirty,voice_seen_page=-1,voice_seen_station=-1;
static unsigned voice_pos,voice_length,voice_played,voice_faults;
static unsigned char voice_buffer[576];
static long voice_started,voice_retry_at=-10000L,voice_last_tick,voice_max_gap;
static unsigned long voice_failed_mask;
static void voice_stop(void)
{
 /* A reset byte during Speak External would be interpreted as LPC data!
  * Stop via a short FIFO underrun: no more bytes, at most 16 bytes drain.
  * Hardware RESET is an external pin, not an escape from external mode. */
 voice_busy=0;voice_pos=voice_length=0;
}
static void voice_update(void)
{
 unsigned char status;
 unsigned i;
 long elapsed,now,gap;
 if(!voice_busy)return;
 if(!sound_enabled || !voice_enabled){voice_stop();return;}
 status=VOICE_STATUS();
 now=MUSIC_NOW();gap=now-voice_last_tick;if(gap<0)gap+=1000000L;
 if(gap>voice_max_gap)voice_max_gap=gap;
 voice_last_tick=now;
 elapsed=now-voice_started;if(elapsed<0)elapsed+=1000000L;
 if(elapsed>6000L){++voice_faults;voice_stop();return;}
 if(!voice_pos){
  if(status&0x80)return;
  VOICE_WRITE(0x60);
  while(voice_pos<16 && voice_pos<voice_length)VOICE_WRITE(voice_buffer[voice_pos++]);
  ++voice_played;return;
 }
 if(!(status&0x80)){if(voice_pos<voice_length){++voice_faults;voice_failed_mask|=1UL<<voice_id;}voice_stop();return;}
 if((status&0x40) && voice_pos<voice_length)
  for(i=0;i<8 && voice_pos<voice_length;++i)VOICE_WRITE(voice_buffer[voice_pos++]);
}
static void voice_init(void)
{
 unsigned char s=VOICE_STATUS();
 voice_present=s!=255 && (s&31)==0;
 if(voice_present)voice_fd=open("/root/plant.vox",O_RDONLY);
}
static void voice_request(int id,int replace)
{
 const struct VoiceClip *clip;
 long elapsed;
 if(id<0 || id>=VOICE_COUNT)return;
 elapsed=MUSIC_NOW()-voice_retry_at;if(elapsed<0)elapsed+=1000000L;
 if(!replace && (voice_busy || elapsed<8000L))return;
 if(!replace)voice_retry_at=MUSIC_NOW();
 voice_id=id;voice_dirty=1;
 voice_stop();
 if(!voice_present || !voice_enabled || !sound_enabled || voice_fd<0)return;
 /* A replacement waits for the old FIFO to drain, never queues dialogue. */
 clip=&voice_clips[id];
 if(clip->length>sizeof(voice_buffer) ||
    lseek(voice_fd,(long)clip->offset,SEEK_SET)<0 ||
    read(voice_fd,voice_buffer,clip->length)!=(int)clip->length){++voice_faults;return;}
 voice_length=clip->length;voice_pos=0;voice_started=MUSIC_NOW();voice_last_tick=voice_started;
 voice_busy=1;
}

