#include "pump_layout.h"
#include "gallery_index.h"
#include "player_layout.h"
static int player_dirty;
static int player_loaded=-1;
/* Reuse fixed-capacity segments so visiting a large page after a small one
 * cannot fail because the heap has been split into differently sized holes. */
static unsigned gallery_seg[2];
static int gallery_id[2]={-1,-1},gallery_slot,gallery_slots;
static unsigned art_segment,title_segment,map_segment,gallery_current;
/* The shared sprite cache uses four ink indices. Expand to four banks of
 * four colours at presentation, keeping dirty regions and hitboxes intact. */
static unsigned icon2_mask[256];
static unsigned old_header, old_mode;
static unsigned icon2_pixels, icon2_ink[4][256],icon2_row[80];
static unsigned icon2_palette[16]={
 0x3100,0xefa0,0x4cf0,0x9d30, 0x4210,0xffd0,0x5af0,0x6c30,
 0x5320,0xfed0,0x38e0,0x7e50, 0x2100,0xcfe0,0x6df0,0xac30
};
static int gfx_init(int mode){
 int bank,i,k;
 qnx_page=alloc_segment(2402);
 if(!qnx_page)return -1;
 icon2_pixels=qnx_page+2;
 old_header=in_word(0xf708);old_mode=io_in(0xf700);
 memxcpy(qnx_page,0,my_ds(),icon2_palette,32);
 out_word(0xf708,qnx_page);io_out(0xf700,(old_mode&0x70)|5);
 for(bank=0;bank<4;++bank)for(i=0;i<256;++i)
  icon2_ink[bank][i]=(bank*0x4444)|(i&3)|((i&12)<<2)|((i&48)<<4)|((unsigned)(i&192)<<6);
 for(i=0;i<256;++i)for(k=0;k<4;++k)
  if((i>>(k*2))&3)icon2_mask[i]|=15U<<(k*4);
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
static int art_read_stream(FILE *fp,unsigned seg,unsigned size){
 unsigned char buf[1024];unsigned off,n;
 for(off=0;off<size;off+=n){
  n=size-off;if(n>sizeof(buf))n=sizeof(buf);
  if(fread(buf,1,n,fp)!=n)break;
  memxcpy(seg,off,my_ds(),buf,n);
 }
 return off==size;
}
static int art_read_into(char *path,unsigned seg,unsigned size){
 FILE *fp;int ok;
 fp=fopen(path,"r");if(!fp)return 0;
 ok=art_read_stream(fp,seg,size);fclose(fp);return ok;
}
static unsigned art_read(char *path,unsigned size){
 unsigned seg=alloc_segment((size+15)/16);
 if(seg && !art_read_into(path,seg,size)){free_segment(seg);seg=0;}
 return seg;
}
static void art_load(void){
 art_segment=art_read("/plant/pumpart",ART_BYTES);
 title_segment=art_read("/plant/titleart",TITLE_BYTES);
 map_segment=art_read("/plant/mapart",MAP_BYTES);
}
static void gfx_exit(void){
 int i;
 for(i=0;i<2;++i)if(gallery_seg[i]){free_segment(gallery_seg[i]);gallery_seg[i]=0;}
 if(title_segment){free_segment(title_segment);title_segment=0;}
 if(map_segment){free_segment(map_segment);map_segment=0;}
 if(art_segment){free_segment(art_segment);art_segment=0;}
 if(qnx_cache){free_segment(qnx_cache);qnx_cache=0;}
 if(qnx_live){out_word(0xf708,old_header);io_out(0xf700,old_mode&127);free_segment(qnx_page);qnx_live=0;}
}
