/* Native LPC scat: one singer over the independent one-bit accompaniment. */
#include "singing_index.h"
static unsigned char singing_bank[SING_BYTES];
static int singing_ready,singing_active,singing_key;
static unsigned singing_phrases,singing_frames;
static long singing_quiet;
static const int singing_actors[5]={4,2,0,1,3};
static const char *singing_lines[5]={
 "BEAVER: DUM DEE DUM DOO!", "QUACK: QUACK A DOO DAH!",
 "RIBBIT: BOM BA DEE DUM!", "OXY: DOO BEE DEE DOO!",
 "POSTBOT: BEEP BOP BEEP BOOP!"
};
static void singing_init(void)
{
 FILE *f=fopen("/plant/songs","r");
 singing_ready=0;singing_quiet=MUSIC_NOW();
 if(f){singing_ready=fread(singing_bank,1,SING_BYTES,f)==SING_BYTES;fclose(f);}
}
static void singing_start(int singer,int key)
{
 long age=MUSIC_NOW()-singing_quiet;if(age<0)age+=1000000L;
 if(!singing_ready||!voice_present||!voice_enabled||!sound_enabled||!music_enabled||voice_busy||age<4000L)return;
 singing_active=singer+1;singing_key=key;voice_length=81;voice_pos=0;
 voice_started=MUSIC_NOW();voice_last_tick=voice_started;voice_busy=1;
 ++singing_phrases;
}
