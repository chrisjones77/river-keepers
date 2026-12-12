#include "pump_layout.h"
static unsigned art_segment,title_segment,map_segment;
/* The shared sprite cache uses four ink indices. Expand to four banks of
 * four colours at presentation, keeping dirty regions and hitboxes intact. */
static unsigned old_header, old_mode;
static unsigned icon2_pixels, icon2_ink[4][256],icon2_row[80];
static unsigned icon2_palette[16]={
 0x3100,0xefa0,0x4cf0,0x9d30, 0x4210,0xffd0,0x5af0,0x6c30,
 0x5320,0xfed0,0x38e0,0x7e50, 0x2100,0xcfe0,0x6df0,0xac30
};
static int gfx_init(int mode){
 int bank,i;
 qnx_page=alloc_segment(2402);
 if(!qnx_page)return -1;
 icon2_pixels=qnx_page+2;
 old_header=in_word(0xf708);old_mode=io_in(0xf700);
 memxcpy(qnx_page,0,my_ds(),icon2_palette,32);
 out_word(0xf708,qnx_page);io_out(0xf700,(old_mode&0x70)|5);
 for(bank=0;bank<4;++bank)for(i=0;i<256;++i)
  icon2_ink[bank][i]=(bank*0x4444)|(i&3)|((i&12)<<2)|((i&48)<<4)|((unsigned)(i&192)<<6);
 qnx_live=1;return 0;
}
static void gfx_palette(int index,int value){ /* Palette installed with the mode. */ }
static void qnx_present(void){
 int i,y,x,start,count;unsigned *ink;
 for(i=0;i<graphics_dirty_count;++i){
  struct dirty_rect *r=&graphics_dirty[i];
  start=r->x/4;count=r->w/4;
  for(y=r->y;y<r->y+r->h;++y){
   ink=icon2_ink[y/60];
   for(x=0;x<count;++x)icon2_row[x]=ink[graphics_pixels[y*80+start+x]];
   memxcpy(icon2_pixels,(unsigned)y*160+start*2,my_ds(),icon2_row,count*2);
  }
  qnx_blit_bytes+=(long)count*2*r->h;++qnx_blit_rects;
 }
 if(graphics_dirty_count)++qnx_presents;
 graphics_damage_reset();
}
static unsigned art_read(char *path,unsigned size){
 FILE *fp;unsigned char buf[512];unsigned off,n,seg;
 fp=fopen(path,"r");if(!fp)return 0;
 seg=alloc_segment((size+15)/16);
 if(seg){
  for(off=0;off<size;off+=n){
   n=size-off;if(n>512)n=512;
   if(fread(buf,1,n,fp)!=n){free_segment(seg);seg=0;break;}
   memxcpy(seg,off,my_ds(),buf,n);
  }
 }
 fclose(fp);return seg;
}
static void art_load(void){
 art_segment=art_read("/plant/pumpart",ART_BYTES);
 title_segment=art_read("/plant/titleart",TITLE_BYTES);
 map_segment=art_read("/plant/mapart",MAP_BYTES);
}
static void gfx_exit(void){
 if(title_segment){free_segment(title_segment);title_segment=0;}
 if(map_segment){free_segment(map_segment);map_segment=0;}
 if(art_segment){free_segment(art_segment);art_segment=0;}
 if(qnx_cache){free_segment(qnx_cache);qnx_cache=0;}
 if(qnx_live){out_word(0xf708,old_header);io_out(0xf700,old_mode&127);free_segment(qnx_page);qnx_live=0;}
}
