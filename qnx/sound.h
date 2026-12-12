/* Short, original speaker cues. No sound is required to solve a mission. */
static int sound_enabled = 1;
static unsigned int sound_cues;
#include "bluegrass.h"
#include "station_music.h"
static void music_context(int *voice,int *mood);
static int music_voice=-1,music_mood=-1,music_interval=MUSIC_STEP_MS;
static unsigned music_voices_seen,music_moods_seen,music_transitions;
static void music_pause(void);
static int music_enabled=1;
#include "voice.h"
static int music_step = -1, music_sounding, music_resume;
static long music_started;
static unsigned long music_notes_played, music_skipped;
static long music_late_ms;
static unsigned music_last_hz;
static int music_attack,music_title_act;
static unsigned title_arrange(unsigned hz,int step)
{
 static const unsigned short duck_roll[8]={392,466,494,587,698,659,587,392};
 music_title_act=(step/32+title_jam)%4;
 if(music_title_act==1 && step%4==3)return hz?hz*2:784;
 if(music_title_act==2)return duck_roll[step%8];
 if(music_title_act==3){
  if(step%4==0)return 98;
  if(step%4==2)return 147;
  return hz?hz:392;
 }
 return hz;
}
static void music_pause(void)
{
 if(!qnx_audio_owner){audio_call(5,0,0);return;}
#ifdef PLANT_ICON2
 pump_stop();
#endif
 nosound(); music_sounding = 0; music_attack=0;
 if(music_step>=0) music_resume=(music_step+1)%MUSIC_LENGTH;
 music_step = -1;
}
#include "band.h"
static void music_update(void)
{
 long now,elapsed,steps;
 unsigned hz;
 int voice,mood,fresh=0,phase;
 if(!qnx_audio_owner)return;
 voice_update();
 if(voice_busy && !singing_active){if(music_step>=0)music_pause();return;}
#ifdef PLANT_ICON2
 music_context(&voice,&mood);
 if(!sound_enabled)return;
 if(music_voice!=voice || music_mood!=mood)++music_transitions;
 music_voice=voice;music_mood=mood;music_voices_seen|=1U<<voice;music_moods_seen|=1U<<mood;
 pump_update(voice,mood,music_enabled,voice_enabled,title_jam);
 music_sounding=pump_running;
 if(pump_running){
  music_step=(pump_next*4+(unsigned)((unsigned)get_ticks()-pump_tick)/5)%MUSIC_LENGTH;
  music_title_act=(pump_next/2+title_jam)%4;
 }else music_step=-1;
#else
 if(!sound_enabled||!music_enabled)return;
 now=MUSIC_NOW();elapsed=now-music_started;if(elapsed<0)elapsed+=1000000L;
 if(music_step<0||elapsed>=music_interval){
  if(music_step<0){music_step=music_resume;music_started=now;}
  else{
   steps=elapsed/music_interval;
   if(elapsed-music_interval>music_late_ms)music_late_ms=elapsed-music_interval;
   music_skipped+=steps-1;music_step=(music_step+(int)steps)%MUSIC_LENGTH;
   music_started=(music_started+steps*music_interval)%1000000L;
  }
  music_context(&voice,&mood);
  if(music_voice<0||music_step%8==0){
   if(music_voice!=voice||music_mood!=mood)++music_transitions;
   music_voice=voice;music_mood=mood;
   music_interval=mood==6||mood==4?300:mood==5?350:250;
  }
  music_voices_seen|=1U<<music_voice;music_moods_seen|=1U<<music_mood;
  music_last_hz=score_note(music_voice,music_mood,music_step);
  if(page==0)music_last_hz=title_arrange(music_last_hz,music_step);
  if(music_step%32==0 && (music_mood==0||music_mood==2||music_mood==3)){
   singing_start(music_voice,band_key(music_voice,music_step));voice_update();
  }
  fresh=1;
 }
 elapsed=MUSIC_NOW()-music_started;if(elapsed<0)elapsed+=1000000L;
 phase=(int)(elapsed/50);if(phase>4)phase=4;
 hz=band_hz(music_voice,music_mood,music_step,phase);
 if(page==0 && !singing_active && phase==2)hz=music_last_hz;
 tone(hz);music_sounding=hz!=0;music_attack=0;
 if(fresh && music_last_hz)++music_notes_played;
#endif
}
static void sound_start(void) {}
/* Short cues run in the audio task, quantized to native 50 ms ticks. */
static void sound_effect(int kind)
{
 if(!qnx_audio_owner){audio_call(6,kind,0);return;}
 /* Avoid starving the tiny speech FIFO during a blocking speaker cue. */
 if (!sound_enabled || voice_busy) return;
#ifdef PLANT_ICON2
 ++sound_cues;
 if(qnx_context_voice==1){
  if(voice_enabled && (kind==2||kind==3||kind==4||kind==12))
   pump_reaction=kind==2?1:2;
 }else station_accent=(kind==2||kind==7)?STRUM_DOWN:STRUM_UP;
#else
 music_pause();
 ++sound_cues;
 switch(kind) {
 case 10: beep(392,45); break; /* first observed/placed step */
 case 11: beep(494,45); break; /* second step */
 case 12: beep(587,70); break; /* third step, not proof of plant safety */
 case 0: beep(392,60); beep(494,60); beep(587,100); break; /* welcome */
 case 1: beep(660,40); break;                           /* selection */
 case 2: beep(180,100); break;                          /* refused */
 case 3: beep(440,50); beep(660,70); break;              /* evidence */
 case 4: beep(220,50); beep(330,50); beep(440,60); break; /* machinery */
 case 5: beep(523,60); beep(659,60); beep(784,120); break;/* verified */
 case 6: beep(392,80); beep(523,120); break;             /* deferral */
 case 7: beep(294,80); beep(196,120); break;             /* incomplete */
 default: beep(440,60); break;
 }
#endif
}
static void sound_action(int a)
{
 if (plant.ended) sound_effect(handoff_ok(&plant)?(plant.verified?5:6):7);
 else if (a==VERIFY) sound_effect(plant.verified?5:7);
 else if (a==INSPECT || a==SAMPLE) sound_effect(3);
 else if (a==REPAIR || a==ADJUST || a==CALIBRATE) sound_effect(4);
 else sound_effect(8);
}

#include "tasks.h"
