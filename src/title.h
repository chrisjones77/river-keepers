/* Original Print Shop-style stamp art, packed for a software-only ICON. */
#include "title_art.h"
static int title_ready, title_drawn_pick=-1;
static unsigned long title_frames, title_drawn_note;
static int title_visual_act;
/* Cache only the small rectangles which animate (1,240 bytes). */
static const unsigned short title_regions[6][4]={
 {60,156,40,28},{64,126,28,16},{112,142,12,10},
 {128,108,32,28},{140,172,96,18},{268,183,20,16}
};
static unsigned char title_patches[1240],title_pointer_under[70];
static int title_pointer_valid,title_px,title_py,title_pw,title_ph,title_grade=-1;
static void title_patch(int save)
{
 int r,y,w;unsigned at=0,off;
 for(r=0;r<6;++r){
  w=title_regions[r][2]/4;
  for(y=0;y<(int)title_regions[r][3];++y){
   off=(title_regions[r][1]+y)*80+title_regions[r][0]/4;
   if(save)memcpy(title_patches+at,graphics_pixels+off,w);
   else memcpy(graphics_pixels+off,title_patches+at,w);
   at+=w;
  }
 }
}
static void title_pointer(int save)
{
 int y;
 if(save){
  title_px=pointer_x>0?(pointer_x-1)/4:0;
  title_py=pointer_y>0?pointer_y-1:0;
  title_pw=4;if(title_px+title_pw>80)title_pw=80-title_px;
  title_ph=14;if(title_py+title_ph>240)title_ph=240-title_py;
 }else if(!title_pointer_valid)return;
 for(y=0;y<title_ph;++y){
  unsigned off=(title_py+y)*80+title_px;
  if(save)memcpy(title_pointer_under+y*4,graphics_pixels+off,title_pw);
  else memcpy(graphics_pixels+off,title_pointer_under+y*4,title_pw);
 }
 title_pointer_valid=save;
}
static int title_pick_frame(void)
{
 long age;
 if(!motion || !music_enabled || !sound_enabled || !music_sounding)return 3;
 age=MUSIC_NOW()-music_started;if(age<0)age+=1000000L;
 return age<55?0:age<110?1:age<165?2:3;
}
static int title_y(int y) { return 108+(y-96)*88/100; }
/* Tiny travelling revue on the bridge: microbes, frog, duck and jug band. */
static void title_revue(int act)
{
 int j,x,y,bounce=motion?(int)(anim%4):0;
 fill(163,108,99,24,0);
 for(j=0;j<3;++j){
  x=178+j*32;y=120-((bounce+j)%3);
  if(act==0){ /* Microbes with jazz hands. */
   disk(x,y,4,3);graphics_pixel(x-1,y-1,1);graphics_pixel(x+2,y-1,1);
   graphics_line(x-5,y,x-8,y-4+(bounce%2)*4,2);
   graphics_line(x+5,y,x+8,y-4+(bounce%2)*4,2);
  }else if(act==1){ /* Frog percussion section. */
   disk(x,y,5,3);disk(x-3,y-4,2,1);disk(x+3,y-4,2,1);
   graphics_pixel(x-3,y-4,0);graphics_pixel(x+3,y-4,0);
   graphics_line(x-3,y+1,x+3,y+1,0);fill(x-6,y+5,12,3,2);
  }else if(act==2){ /* Ducks playing imaginary kazoos. */
   disk(x,y,4,2);disk(x+3,y-4,3,2);fill(x+5,y-3,5,2,1);
   graphics_line(x-4,y,x-8,y-3+(bounce%2)*4,1);
  }else{ /* Washboard robots: perfectly unnecessary. */
   graphics_box(x-5,y-5,10,12,1);
   graphics_line(x-3,y-2,x+3,y-2,2);graphics_line(x-3,y+1,x+3,y+1,2);
   graphics_line(x-7,y+3,x+6,y-3+(bounce%3),3);
  }
 }
}
static void title_page(void)
{
 unsigned i,offset=0;
 int j,x,y,pick=title_pick_frame(),beat=(int)(music_notes_played%3);
 #ifndef PLANT_RETAINED_RENDER
 title_pointer(0);
 #endif
 if(!title_ready){
 /* Decode LZ scan-line/glyph reuse once into the existing framebuffer. */
 i=0;
 while(i<sizeof(title_art_rle)){
  unsigned n=title_art_rle[i++],distance;
  if(n&128){
   n=(n&127)+3;distance=title_art_rle[i]+((unsigned)title_art_rle[i+1]<<8);i+=2;
   while(n--){graphics_pixels[offset]=graphics_pixels[offset-distance];++offset;}
  }else{memcpy(graphics_pixels+offset,title_art_rle+i,n);i+=n;offset+=n;}
  if((offset&511)<130)music_update();
 }
 title_patch(1);title_ready=1;
 button(110,207,102,"LET'S PLAY");button(10,207,72,"HELP");
 graphics_text(49,226,"J JAM  B SOUND  T MUSIC  Q QUIT",1);
 }
 title_patch(0);
 if(motion)title_visual_act=music_title_act;
 title_revue(title_visual_act);
 /* A short picking stroke for each actual played note, not a free-running loop. */
 y=pick==0?168:pick==1?175:pick==2?172:169;
 for(j=0;j<7;++j){
  graphics_line(60,title_y(154+j),72,title_y(165+j),1);
  graphics_line(72,title_y(165+j),88,title_y(y+j-3),1);
 }
 disk(88,title_y(y),4,1);graphics_line(87,title_y(y+1),92,title_y(y+1),0);
 if(pick<2){
  graphics_line(91,title_y(163),92+(pick==0),title_y(177),2);
  graphics_pixel(94,title_y(167),2);graphics_pixel(95,title_y(174),2);
 }
 /* Fretting fingers move with the played pitch; remain still on mute. */
 x=114+(music_last_hz%3);
 if(!motion || !music_enabled || !sound_enabled)x=115;
 graphics_line(x,title_y(137),x+3,title_y(141),0);
 /* Breath and blink are slow, never strobing the palette. */
 if(motion && anim%60==58){fill(64,title_y(119),7,8,1);fill(84,title_y(118),7,8,1);
  graphics_line(64,title_y(125),70,title_y(125),0);graphics_line(84,title_y(124),90,title_y(124),0);}
 if(title_visual_act==1){ /* Ridiculous stage sunglasses. */
  fill(64,129,9,5,0);fill(82,128,10,5,0);graphics_line(73,130,82,130,0);
  graphics_line(65,129,68,129,2);graphics_line(84,128,87,128,2);
 }else if(title_visual_act==2){
  disk(67,132,3,1);disk(87,131,3,1);
  graphics_pixel(67+(motion?(int)(anim%3)-1:0),132,0);
  graphics_pixel(87+(motion?(int)(anim%3)-1:0),131,0);
 }
 for(j=0;j<4;++j){
  x=143+j*23+(int)(anim%8);y=174+(j%2)*12;
  graphics_line(x,y,x+5,y+1,1);graphics_line(x+5,y+1,x+11,y-1,1);
 }
 if(title_visual_act){
  for(j=0;j<3;++j){
   x=146+j*29;y=180+(motion?((int)(anim+j)%5)-2:0);
   fish(x,y,j==1?2:3);
   if(title_visual_act==3)graphics_line(x+5,y-5,x+5,y-6,1);
  }
 }
 for(j=0;j<3;++j){x=270+j*6;y=194-(int)((anim+j*4)%10);
  graphics_box(x,y,3,3,1);}
 if(motion && music_enabled && sound_enabled && music_sounding){
  x=132+beat*7;y=124-beat*3-pick;
  disk(x,y,2,2);graphics_line(x+2,y,x+2,y-7,2);graphics_line(x+2,y-7,x+5,y-5,2);
 }
 if(title_grade!=level){
  fill(230,207,80,16,0);button(230,207,80,level?"GR 6-8":"GR 4-5");title_grade=level;
 }
 title_drawn_pick=pick;title_drawn_note=music_notes_played;++title_frames;
}
