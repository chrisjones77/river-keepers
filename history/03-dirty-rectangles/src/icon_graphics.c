/* Portable 320x240, four-colour renderer. The packed layout matches upstream
 * ICON video notes: 80 bytes per row, lowest pair is leftmost pixel.
 * Host PPM output is a preview, never evidence of guest execution. */
#include <stdio.h>
#include <string.h>
#include "ui.h"
#include "icon_graphics.h"
unsigned char graphics_pixels[19200];
void (*graphics_yield)(void);
static unsigned int graphics_work;
/* Hand-drawn 5x7 uppercase pixel glyphs. */
static const char glyph_keys[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-/:.!?*+[]()=<>'";
static const unsigned char glyphs[][7]={
 {14,17,17,31,17,17,17},
 {30,17,17,30,17,17,30},
 {14,17,16,16,16,17,14},
 {30,17,17,17,17,17,30},
 {31,16,16,30,16,16,31},
 {31,16,16,30,16,16,16},
 {14,17,16,23,17,17,15},
 {17,17,17,31,17,17,17},
 {14,4,4,4,4,4,14},
 {7,2,2,2,18,18,12},
 {17,18,20,24,20,18,17},
 {16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},
 {17,25,21,19,17,17,17},
 {14,17,17,17,17,17,14},
 {30,17,17,30,16,16,16},
 {14,17,17,17,21,18,13},
 {30,17,17,30,20,18,17},
 {15,16,16,14,1,1,30},
 {31,4,4,4,4,4,4},
 {17,17,17,17,17,17,14},
 {17,17,17,17,17,10,4},
 {17,17,17,21,21,21,10},
 {17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},
 {31,1,2,4,8,16,31},
 {14,17,19,21,25,17,14},
 {4,12,4,4,4,4,14},
 {14,17,1,2,4,8,31},
 {30,1,1,14,1,1,30},
 {2,6,10,18,31,2,2},
 {31,16,16,30,1,1,30},
 {14,16,16,30,17,17,14},
 {31,1,2,4,8,8,8},
 {14,17,17,14,17,17,14},
 {14,17,17,15,1,1,14},
 {0,0,0,31,0,0,0},
 {1,2,2,4,8,8,16},
 {0,4,4,0,4,4,0},
 {0,0,0,0,0,4,4},
 {4,4,4,4,4,0,4},
 {14,17,1,2,4,0,4},
 {0,21,14,31,14,21,0},
 {0,4,4,31,4,4,0},
 {14,8,8,8,8,8,14},
 {14,2,2,2,2,2,14},
 {2,4,8,8,8,4,2},
 {8,4,2,2,2,4,8},
 {0,0,31,0,31,0,0},
 {1,2,4,8,4,2,1},
 {16,8,4,2,4,8,16},
 {4,4,8,0,0,0,0}
};
void graphics_clear(void)
{
 unsigned offset;
 /* Large libc clears can starve the workstation's 16-byte speech FIFO. */
 for(offset=0;offset<sizeof(graphics_pixels);offset+=1920){
  memset(graphics_pixels+offset,0,1920);
  if(graphics_yield)graphics_yield();
 }
}
void graphics_pixel(int x,int y,int colour)
{
 unsigned char *p; int shift;
 if(graphics_yield && ++graphics_work>=128) { graphics_work=0; graphics_yield(); }
 if(x<0 || y<0 || x>=320 || y>=240) return;
 if(graphics_capture_active)graphics_capture_fill(x,y,1,1);
 p=&graphics_pixels[y*80+x/4]; shift=(x%4)*2;
 *p=(unsigned char)((*p & ~(3<<shift)) | ((colour&3)<<shift));
}
void graphics_line(int x,int y,int x2,int y2,int c)
{
 int dx,dy,sx,sy,err,e;
 dx=x2>x?x2-x:x-x2; dy=y2>y?y2-y:y-y2;
 sx=x<x2?1:-1; sy=y<y2?1:-1; err=dx-dy;
 for(;;) { graphics_pixel(x,y,c); if(x==x2 && y==y2) break;
  e=2*err; if(e>-dy) {err-=dy; x+=sx;} if(e<dx) {err+=dx; y+=sy;}}
}
void graphics_box(int x,int y,int w,int h,int c)
{
 graphics_line(x,y,x+w-1,y,c); graphics_line(x,y+h-1,x+w-1,y+h-1,c);
 graphics_line(x,y,x,y+h-1,c); graphics_line(x+w-1,y,x+w-1,y+h-1,c);
}
void graphics_text(int x,int y,const char *s,int c)
{
 int row,col; const unsigned char *bits; const char *p; char ch;
 while(*s && x+4<320) {
  ch=*s++; if(ch>='a' && ch<='z') ch=(char)(ch-'a'+'A');
  p=strchr(glyph_keys,ch); bits=p?glyphs[p-glyph_keys]:0;
  if(bits) for(row=0;row<7;++row) for(col=0;col<5;++col)
   if(bits[row] & (1U<<(4-col))) graphics_pixel(x+col,y+row,c);
  x+=6;
 }
}
static void label(int y,const char *s) { graphics_text(10,y,s,1); }
void graphics_screen(const Game *g,int screen)
{
 char b[80]; int i,x,y,prevx,prevy; const Trend *t;
 graphics_clear(); graphics_box(2,2,316,236,1);
 graphics_text(10,8,"WRBG PLANT / FICTION",1);
 sprintf(b,"T%02d A%02d S%d C%02d",g->tick,g->attention,g->supplies,g->crew);
 graphics_text(215,8,b,2); graphics_line(3,24,316,24,1);
 label(30,scenario_get(g->scenario)->name);
 if(screen==2) {
  /* Six schematic stations share a deliberately simplified game model. */
  graphics_box(12,59,84,36,1); graphics_text(18,64,"SCREEN",1);
  for(i=0;i<6;++i) graphics_line(24+i*10,76,24+i*10,88,2);
  graphics_box(118,59,84,36,1); graphics_text(124,64,"PRIMARY",1);
  graphics_line(126,80,194,80,3); graphics_line(126,86,194,86,3);
  graphics_box(224,59,84,36,1); graphics_text(230,64,"AERATION",1);
  for(i=0;i<6;++i) graphics_box(232+i*11,80,3,3,3);
  graphics_box(224,116,84,36,1); graphics_text(230,121,"CLARIFIER",1);
  graphics_line(234,135,266,146,3); graphics_line(266,146,298,135,3);
  graphics_box(118,116,84,36,1); graphics_text(124,121,"DISINFECT",1);
  graphics_line(128,137,192,137,2); graphics_line(128,143,192,143,2);
  graphics_box(12,116,84,36,1); graphics_text(18,121,"OUTLET",1);
  sprintf(b,"Q %d",g->quality); graphics_text(20,137,b,3);
  graphics_line(96,80,118,80,3); graphics_line(202,80,224,80,3);
  graphics_line(266,95,266,116,3); graphics_line(224,135,202,135,3);
  graphics_line(118,135,96,135,3);
  sprintf(b,"FLOW %d  CAP %d  MOUNT %s",g->flow,g->capacity,g->inspected?"SEEN":"?");label(163,b);
  label(178,g->board?"BOARD GREEN*":"BOARD WARNING !");
  graphics_text(170,178,g->alarm?"INCIDENT OPEN !":"VERIFIED",2);
  label(195,"*INDICATION IS NOT PROOF");
 } else if(screen==4) {
  label(48,"TREND: FLOW +  QUALITY .");
  graphics_line(20,70,20,188,1);graphics_line(20,188,302,188,1);
  prevx=prevy=0;
  for(i=0;i<g->trend_count;++i) {
   t=trend_get(g,i);x=24+i*11;y=184-t->flow;
   if(i) graphics_line(prevx,prevy,x,y,3);
   graphics_pixel(x,184-t->quality,1);
   if(t->marker) graphics_line(x,190,x,195,2);
   prevx=x;prevy=y;
  }
  label(202,"TICKS ->   YELLOW MARKS ACTIONS");
 } else if(screen==6) {
  label(50,"UNIT: PUMP / TREATMENT");
  if(g->inspected) sprintf(b,"OBSERVED MOUNT %d / 100",g->condition);
  else strcpy(b,"MOUNT UNKNOWN: INSPECT");
  label(72,b);
  label(92,g->sampled?"INDEPENDENT SAMPLE TAKEN":"SAMPLE MISSING");
  label(112,"I INSPECT 1T 1A 0S 1C");label(128,"S SAMPLE  2T 1A 1S 1C");
  label(144,"P REPAIR  3T 2A 2S 2C");label(160,"V VERIFY  2T 1A 0S 1C");
  label(190,"REPAIR ALONE DOES NOT CLOSE INCIDENT");
 } else {
  label(50,screen==5?"HANDOFF / AUDIT":"INCIDENT / EVIDENCE");
  label(72,g->inspected?"INSPECTION RECORDED":"INSPECTION MISSING");
  label(88,g->sampled?"SAMPLE RECORDED":"SAMPLE MISSING");
  label(104,g->changed?"CONDITION CHANGED":"NO CHANGE RECORDED");
  label(120,g->verified?"CHANGE VERIFIED":"UNVERIFIED / OPEN !");
  label(136,g->deferred?"DEFERRED TO NEXT SHIFT":"NO DEFERRAL");
  label(152,g->documented?"HANDOFF NOTE RECORDED":"HANDOFF NOTE MISSING");
  label(176,handoff_ok(g)?"DEFENSIBLE HANDOFF":"INCOMPLETE HANDOFF");
  label(194,g->verified?"NEXT: CONTINUE OBSERVING":"NEXT: FOLLOW UP OPEN INCIDENT");
 }
 graphics_line(3,218,316,218,1);
 graphics_text(8,224,"2 PLANT 3 INCIDENT 4 TREND 5 LOG 6 UNIT",1);
}
#ifndef PLANT_GUEST_BUILD
int graphics_save(const char *path)
{
 FILE *f; int x,y,c; static const unsigned char rgb[4][3]={{0,0,100},{255,255,255},{255,220,0},{40,230,100}};
 f=fopen(path,"wb"); if(!f) return 0;
 fprintf(f,"P6\n320 240\n255\n");
 for(y=0;y<240;++y) for(x=0;x<320;++x) {
  c=(graphics_pixels[y*80+x/4]>>((x%4)*2))&3;
  if(fwrite((const char *)rgb[c],1,3,f)!=3) {fclose(f);return 0;}
 }
 return fclose(f)==0;
}

/* Scaled original bitmap lettering for the title, without new font assets. */
void graphics_scaled_text(int x,int y,const char *s,int scale,int c)
{
 int row,col,dx,dy;const char *p;
 while(*s){
  p=strchr(glyph_keys,*s++);
  if(p)for(row=0;row<7;++row)for(col=0;col<5;++col)
   if(glyphs[p-glyph_keys][row]&(1U<<(4-col)))
    for(dy=0;dy<scale;++dy)for(dx=0;dx<scale;++dx)
     graphics_pixel(x+col*scale+dx,y+row*scale+dy,c);
  x+=6*scale;
 }
}

 #endif

/* Byte-aligned bounded damage list; merging preserves all changed pixels. */
struct dirty_rect graphics_dirty[16];
int graphics_dirty_count;
void graphics_damage_reset(void){graphics_dirty_count=0;}
void graphics_damage(int x,int y,int w,int h)
{
 int i,l,t,r,b;
 if(w<=0||h<=0||x>=320||y>=240||x+w<=0||y+h<=0)return;
 l=x<0?0:x/4*4;t=y<0?0:y;r=x+w>320?320:(x+w+3)/4*4;b=y+h>240?240:y+h;
 for(i=0;i<graphics_dirty_count;){
  struct dirty_rect *d=&graphics_dirty[i];
  if(l<=d->x+d->w && r>=d->x && t<=d->y+d->h && b>=d->y){
   if(d->x<l)l=d->x;
   if(d->y<t)t=d->y;
   if(d->x+d->w>r)r=d->x+d->w;
   if(d->y+d->h>b)b=d->y+d->h;
   --graphics_dirty_count;memcpy(d,&graphics_dirty[graphics_dirty_count],sizeof(*d));i=0;
  }else ++i;
 }
 if(graphics_dirty_count==16){graphics_dirty_count=0;l=t=0;r=320;b=240;}
 i=graphics_dirty_count++;graphics_dirty[i].x=l;graphics_dirty[i].y=t;
 graphics_dirty[i].w=r-l;graphics_dirty[i].h=b-t;
}

unsigned char graphics_sprite_mask[1440];
int graphics_capture_active;
static int capture_x,capture_y,capture_w,capture_h;
void graphics_capture_begin(int x,int y,int w,int h)
{
 capture_x=x;capture_y=y;capture_w=w/4;capture_h=h;
 memset(graphics_sprite_mask,0,capture_w*h);graphics_capture_active=1;
}
void graphics_capture_fill(int x,int y,int w,int h)
{
 int row,l,r,xx;
 if(!graphics_capture_active)return;
 if(x<capture_x){w-=capture_x-x;x=capture_x;}
 if(y<capture_y){h-=capture_y-y;y=capture_y;}
 if(x+w>capture_x+capture_w*4)w=capture_x+capture_w*4-x;
 if(y+h>capture_y+capture_h)h=capture_y+capture_h-y;
 if(w<=0||h<=0)return;
 for(row=y;row<y+h;++row){
  l=x-capture_x;r=l+w;
  while(l<r && l%4){graphics_sprite_mask[(row-capture_y)*capture_w+l/4]|=3<<((l%4)*2);++l;}
  while(r>l && r%4){--r;graphics_sprite_mask[(row-capture_y)*capture_w+r/4]|=3<<((r%4)*2);}
  xx=(row-capture_y)*capture_w+l/4;
  if(r>l)memset(graphics_sprite_mask+xx,255,(r-l)/4);
 }
}
