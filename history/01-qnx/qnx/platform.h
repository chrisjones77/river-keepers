/* Native original-ICON backend. Quantum C definitions generated at build time. */
#define GFX_LO 0
#define GFX_DOUBLE 0
#define GFX_DARK_BLUE 4
#define GFX_WHITE 15
#define GFX_YELLOW 11
#define GFX_GREEN 10
#define GFX_KEY_UP 257
#define GFX_KEY_DOWN 258
#define GFX_KEY_RIGHT 259
#define GFX_KEY_LEFT 260
#define GFX_KEY_HELP 272
#define GFX_KEY_ACTION_L 273
#define GFX_KEY_ACTION_R 274
#define GFX_KEY_BALL_L 275
#define GFX_KEY_BALL_R 276
static unsigned qnx_page[2],qnx_mode,qnx_colours;
static unsigned char qnx_saved[19200];
static int qnx_draw, qnx_oldx,qnx_oldy,qnx_live;
static unsigned qnx_vector[2],qnx_tone_count;
/* Position-independent timer-1 ISR: toggle PC3, EOI, preserve registers.
 * CALL/POP locates the private level byte within the ISR's own segment. */
static unsigned char qnx_isr[38]={
 0x50,0x52,0x53,0xe8,0,0,0x5b,
 0x2e,0x80,0x77,31,1,0x2e,0x8a,0x47,31,0x0c,6,
 0xba,0x87,0xf9,0xee,0xb8,8,0,0xba,0x22,0xff,0xef,
 0x5b,0x5a,0x58,0xcf,0,0,0,0,0};
static long qnx_clock(void) {
 static unsigned previous;
 static long elapsed_ms;
 unsigned now=(unsigned)get_ticks(),delta=now-previous;
 previous=now;elapsed_ms=(elapsed_ms+(long)delta*50L)%1000000L;
 return elapsed_ms;
}
#define MUSIC_NOW() qnx_clock()
/* The plain QNX console owns only page 1. Keep the software backbuffer,
 * then copy to that reserved page; do not borrow page 2 from the allocator. */
static void qnx_present(void) {
 memxcpy(qnx_page[0],0,my_ds(),graphics_pixels,19200);
 io_out(0xF983,io_in(0xF983)|1);
}
static void gfx_palette(int index,int value){io_out(0xF900+index*2,value);}
static int gfx_init(int mode) {
 unsigned block,off;
 unsigned pair[2];
 memxcpy(my_ds(),pair,0,0x180,4);off=pair[0];block=pair[1];
 memxcpy(my_ds(),&qnx_page[0],block,off+0x62,2);
 if(qnx_page[0]<0x800 || (io_in(0xF983)&5)!=5)return -1;
 qnx_page[1]=qnx_page[0];
 qnx_mode=io_in(0xF983)&5;qnx_colours=nv_read(11);
 memxcpy(my_ds(),qnx_saved,qnx_page[(qnx_mode&1)?0:1],0,19200);
 io_out(0xF983,io_in(0xF983)&~4);
 track_start();qnx_oldx=track_x();qnx_oldy=track_y();qnx_live=1;
 return 0;
}
static void gfx_ball(int *dx,int *dy){
 int x=track_x(),y=track_y();
 *dx=(x-qnx_oldx)*2;*dy=qnx_oldy-y;qnx_oldx=x;qnx_oldy=y;
}
static int gfx_key(void){
 int c;
 if(!char_waiting(stdin))return -1;
 c=getchar()&255;
 if(c==128||c==251)return GFX_KEY_ACTION_L;
 if(c==141||c==253)return GFX_KEY_ACTION_R;
 if(c==160||c==173||c==252||c==254||c==255)return -1;
 if(c==0xA1||c==0xCC)return GFX_KEY_UP;
 if(c==0xA9||c==0xD0)return GFX_KEY_DOWN;
 if(c==0xA6||c==0xD1)return GFX_KEY_RIGHT;
 if(c==0xA4||c==0xCF)return GFX_KEY_LEFT;
 return c;
}
static void gfx_vsync(void){set_timer(0,1,1);}
static void tone(unsigned hz){
 unsigned count;
 if(hz<20){out_word(0xFF5E,0x4000);io_out(0xF987,6);qnx_tone_count=0;return;}
 count=(unsigned)(894886L/hz);if(count<200)count=200;
 if(count==qnx_tone_count)return;
 out_word(0xFF5E,0x4000);out_word(0xFF58,0);out_word(0xFF5A,count);
 out_word(0xFF5E,0xE001);qnx_tone_count=count;
}
static void nosound(void){tone(0);}
static int sound_open(void){
 unsigned vector[2];
 memxcpy(my_ds(),qnx_vector,0,0x48,4);
 vector[0]=(unsigned)qnx_isr;vector[1]=my_ds();
 irq_disable();memxcpy(0,0x48,my_ds(),vector,4);irq_enable();return 0;
}
static void beep(unsigned hz,unsigned ms){tone(hz);set_timer(0,1,(ms+49)/50);nosound();}
static void gfx_exit(void){
 int i;
 if(!qnx_live)return;
 nosound();track_stop();irq_disable();memxcpy(0,0x48,my_ds(),qnx_vector,4);irq_enable();
 memxcpy(qnx_page[(qnx_mode&1)?0:1],0,my_ds(),qnx_saved,19200);
 for(i=0;i<4;++i)gfx_palette(i,(qnx_colours>>(4*i))&15);
 io_out(0xF983,(io_in(0xF983)&~5)|qnx_mode);qnx_live=0;
}
