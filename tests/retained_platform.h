#include "icon-gfx.h"
static unsigned char cache[65536],display[19200];
static int render_base,render_mouth_frame,cache_available=1;
static unsigned long copied;
#define platform_collecting() render_base
#define platform_mouth_phase() render_mouth_frame
static int platform_cache_init(void){return cache_available;}
static void platform_cache_read(unsigned at,unsigned char *p,unsigned n){assert(at+n<=65536);memcpy(p,cache+at,n);}
static void platform_cache_write(unsigned at,unsigned char *p,unsigned n){assert(at+n<=65536);memcpy(cache+at,p,n);}
static void platform_present(void){int i,y;for(i=0;i<graphics_dirty_count;++i){struct dirty_rect *r=&graphics_dirty[i];for(y=r->y;y<r->y+r->h;++y)memcpy(display+y*80+r->x/4,graphics_pixels+y*80+r->x/4,r->w/4);copied+=r->w/4*r->h;}graphics_damage_reset();}
#define platform_start() gfx_init(0)
#define platform_stop() gfx_exit()
#define platform_update() ((void)0)
#define platform_pending() 0
#define platform_music_context(v,m) 0
#define platform_receipt() ((void)0)
#define platform_failed() 0
#define platform_lost() 0
#define platform_ball(x,y) gfx_ball(x,y)

#ifdef PLANT_SINGING
#define platform_singing() singing_active
#define platform_singer() singing_actors[singing_active-1]
#endif
