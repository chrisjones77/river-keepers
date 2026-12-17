#include "icon-gfx.h"
static void music_update(void);
static void voice_update(void);
static int voice_busy;
static void platform_present(void) {
 unsigned int i;
 /* GFX_LO uses the same packed LSB-first pixels as our host renderer.
  * The upstream header keeps gfx_fb private to this translation unit. */
#ifdef WRBG_ELKS
 {
  unsigned offset;
  /* A full blit can outlast the speech FIFO at dense voiced frames. */
  for(offset=0;offset<19200;offset+=1920){
   unsigned src=(unsigned)graphics_pixels+offset,dst=offset;
   unsigned words=960,seg=gfx_seg[gfx_drawpg];
   asm volatile("push %%es; movw %3,%%es; cld; rep movsw; pop %%es"
     : "+S"(src), "+D"(dst), "+c"(words) : "r"(seg) : "memory", "cc");
   voice_update();
  }
 }
 (void)i;
#else
 for(i=0;i<sizeof(graphics_pixels);++i)gfx_fb[i]=graphics_pixels[i];
#endif
 music_update();
#ifdef WRBG_ELKS
 if(voice_busy){
  unsigned n=0;
  gfx_showpg=gfx_drawpg;gfx_drawpg^=1;gfx_fb=gfx_page(gfx_drawpg);
  /* Keep feeding the real chip during vertical blank waits, too. */
  while((gfx_in(0xF985)&0x80) && --n)if(!(n&63))voice_update();
  n=0;
  while(!(gfx_in(0xF985)&0x80) && --n)if(!(n&63))voice_update();
  gfx_show();
 }else gfx_flip();
#else
 gfx_flip();
#endif
}
static void platform_ball(int *dx,int *dy) {
 static int half;int raw;
 gfx_ball(&raw,dy);raw+=half;half=raw%2;*dx=raw/2;
}
#define platform_start() gfx_init(GFX_LO | GFX_DOUBLE)
#define platform_stop() gfx_exit()
#define platform_update() ((void)0)
#define platform_pending() 0
#define platform_music_context(v,m) 0
#define platform_receipt() ((void)0)

#define platform_failed() 0
#define platform_lost() 0
