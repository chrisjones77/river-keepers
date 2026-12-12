/* Retained scene in owned platform memory. Cached sprites carry 2-bit masks,
 * so blue facial details remain opaque without erasing scenery behind them. */
static unsigned char render_compare[128];
static int render_pointer_priority;
static int render_state[24],render_valid,render_cursor_valid,render_reference;
static char render_notice[80],render_hint[56];
static int render_old_anim=-1,render_old_pose=-1,render_last_pick=-1,render_old_singer;
static long render_last_note=-1;
static unsigned char render_cursor_under[256],render_sprite_row[36];
static int render_cx,render_cy,render_cw,render_ch;
static int render_nodes[8][5],render_node_count;
static int render_keys[15][6],render_slots,render_next;
static long render_full_frames,render_partial_frames,render_cursor_frames;
static long render_sprite_hits,render_sprite_misses;
#ifdef PLANT_ICON2
static void actor(int x,int y,int k,int e){actor_draw(x,y,k,e);}
static void actor_face(int x,int y,int k,int e){actor_face_draw(x,y,k,e);}
static void pump(int x,int y,int r){pump_draw(x,y,r);}
static void river_pal(int x,int y,int k,int e){river_pal_draw(x,y,k,e);}
#include "pump_scene.h"
#include "gallery_scene.h"
#else
static void render_bounds(int x,int y,int face,int *left,int *top,int *w,int *h)
{
 int r=x+32,b=y+(face?32:48);
 x-=32;y-=32;if(x<0)x=0;if(y<0)y=0;if(r>320)r=320;if(b>240)b=240;
 *left=x/4*4;*top=y;*w=(r+3)/4*4-*left;*h=b-y;
}
static void render_background(int x,int y,int w,int h)
{
 int row,l=x/4,r=(x+w+3)/4;
 if(x<0)l=0;if(r>80)r=80;if(y<0){h+=y;y=0;}if(y+h>240)h=240-y;
 if(h<=0||r<=l)return;
 if(l==0&&r==80)platform_cache_read(y*80,graphics_pixels+y*80,h*80);
 else for(row=y;row<y+h;++row)platform_cache_read(row*80+l,graphics_pixels+row*80+l,r-l);
 graphics_damage(l*4,y,(r-l)*4,h);
}
static int render_pose(int kind)
{
 int talk=motion&&voice_busy&&(voice_id>=0||platform_singing())&&(platform_singing()?platform_singer():voice_clips[voice_id].actor)==kind;
 return (motion?(int)(anim%3):0)+3*(motion&&anim%24==23)+6*(talk?1+render_mouth_frame:0)+24*motion;
}
static void render_sprite_draw(int x,int y,int kind,int expression,int face)
{
 if(face==3)river_pal_draw(x,y,kind,expression);
 else if(face==2)pump_draw(x,y,kind);
 else if(face)actor_face_draw(x,y,kind,expression);
 else actor_draw(x,y,kind,expression);
}
static void render_actor(int x,int y,int kind,int expression,int face)
{
 int key[6],slot,row,col,l,t,w,h,n;unsigned at;unsigned char *p;
 if(render_base){
  if(render_node_count<8){int *node=render_nodes[render_node_count++];node[0]=x;node[1]=y;node[2]=kind;node[3]=expression;node[4]=face;}
  return;
 }
 if(render_reference){render_sprite_draw(x,y,kind,expression,face);return;}
 key[0]=x;key[1]=y;key[2]=kind;key[3]=expression;key[4]=face;key[5]=face==2?anim%4:face==3?anim%3+3*motion:render_pose(kind);
 render_bounds(x,y,face,&l,&t,&w,&h);
 if(face==2){l=(x-kind-6)/4*4;t=y-kind-6;w=(x+kind+9)/4*4-l;h=kind*2+18;}
 if(face==3){l=(x-12)/4*4;t=y-12;w=(x+15)/4*4-l;h=22;}
 n=w/4;
 for(slot=0;slot<render_slots;++slot)if(!memcmp(key,render_keys[slot],sizeof(key)))break;
 if(slot<render_slots){
  ++render_sprite_hits;at=19200+(unsigned)slot*2880;
#ifdef PLANT_NATIVE_SPRITE_BLEND
  platform_sprite_blend(at,graphics_pixels+t*80+l/4,n,h);
#else
  for(row=0;row<h;++row){
   platform_cache_read(at+row*n,render_sprite_row,n);
   platform_cache_read(at+1440+row*n,render_sprite_row+18,n);
   p=graphics_pixels+(t+row)*80+l/4;
   for(col=0;col<n;++col)p[col]=(p[col]&~render_sprite_row[18+col])|(render_sprite_row[col]&render_sprite_row[18+col]);
  }
 #endif
 }else{
  ++render_sprite_misses;
  if(render_slots<15)slot=render_slots++;else{slot=render_next;render_next=(render_next+1)%15;}memcpy(render_keys[slot],key,sizeof(key));
  graphics_capture_begin(l,t,w,h);
  render_sprite_draw(x,y,kind,expression,face);
  graphics_capture_active=0;at=19200+(unsigned)slot*2880;
  for(row=0;row<h;++row)platform_cache_write(at+row*n,graphics_pixels+(t+row)*80+l/4,n);
  platform_cache_write(at+1440,graphics_sprite_mask,n*h);
 }
 graphics_damage(l,t,w,h);
}
static void pump(int x,int y,int r){if(render_base)pump_draw(x,y,r);else render_actor(x,y,r,0,2);}
static void river_pal(int x,int y,int kind,int cheer){if(!render_base)render_actor(x,y,kind,cheer,3);}
static void actor(int x,int y,int kind,int expression){render_actor(x,y,kind,expression,0);}
static void actor_face(int x,int y,int kind,int expression){render_actor(x,y,kind,expression,1);}
static void render_cursor(int save)
{
 int row;
 if(save){
  render_cx=(pointer_x-12<0?0:pointer_x-12)/4*4;
  render_cy=pointer_y-12<0?0:pointer_y-12;
  render_cw=32;if(render_cx+32>320)render_cw=320-render_cx;
  render_ch=32;if(render_cy+32>240)render_ch=240-render_cy;
 }else if(!render_cursor_valid)return;
 for(row=0;row<render_ch;++row){
  unsigned char *p=graphics_pixels+(render_cy+row)*80+render_cx/4;
  if(save)memcpy(render_cursor_under+row*8,p,render_cw/4);
  else memcpy(p,render_cursor_under+row*8,render_cw/4);
 }
 graphics_damage(render_cx,render_cy,render_cw,render_ch);render_cursor_valid=save;
}
static void render_dynamic(void)
{
 int i,x,y,v,a,l,t,w,h,target;
 for(i=0;i<render_node_count;++i){int *n=render_nodes[i];render_bounds(n[0],n[1],n[4],&l,&t,&w,&h);render_background(l,t,w,h);}
 if(page==2){
  render_background(4,64,162,60);flow_pipe(4,106,23,106);pump(45,93,19);flow_pipe(72,112,166,112);
  render_background(167,78,65,43);basin(167,78,65,43);
  render_background(walker-12,132,34,39);target=45+station*76;
  if(motion){if(walker<target)walker+=walker+8>target?target-walker:8;if(walker>target)walker-=walker-8<target?walker-target:8;}else walker=target;
  render_background(walker-12,132,34,39);keeper(walker,141);
  render_background(0,173,320,31);waves(177,25);fish(16+(int)(anim%100)*2,190,2);fish(278-(int)(anim%80)*2,179,3);
 }else if(page==6){
  if(station==0){render_background(8,60,215,80);flow_pipe(8,96,48,96);flow_pipe(120,96,218,96);pump(84,95,29);}
  if(station==1)for(i=0;i<2;++i)if(!i||plant.sampled){
   x=20+i*115;render_background(x+3,100,46,33);
   for(a=0;a<3;++a)graphics_pixel(x+9+a*12,132-(int)((anim*3+a*9)%32),1);
  }
  if(station==2){render_background(14,61,210,90);basin(14,61,191,90);flow_pipe(205,108,222,108);for(i=0;i<3;++i)river_pal(50+i*53,112,1,1);}
  if(station==3){render_background(33,73,32,39);keeper(45,82);}
 }else if(page==9){
  if(challenge==INSPECT && (revealed&2) && plant.condition<80){
   render_background(147,88,28,29);fill(147,88,28,29,0);y=103+(int)(anim%3)-1;ring(160,y,11,2);graphics_line(153,y,167,y,1);
  }else if(challenge==SAMPLE){
   render_background(35,137,222,26);
   for(i=0;i<4;++i){x=57+i*59;river_pal(x,151,1,1);graphics_box(x+10,151+(motion?(int)(anim%2):0),6,9,2);graphics_pixel(x+12,155,1);graphics_pixel(x+14,158,1);}
  }else if(challenge==REPAIR){
   render_background(90,145,161,38);
   for(i=0;i<stage;++i){x=90+i*58;disk(x+9,178,3,1);disk(x+35,178,3,1);graphics_line(x+7,178,x+11,178+(motion?(int)(anim%3)-1:0),0);graphics_line(x+33,178,x+37,178+(motion?(int)(anim%3)-1:0),0);learning_star(x+22,150);}
  }else if(challenge==ADJUST){render_background(25,66,97,34);basin(25,66,43,34);basin(79,66,43,34);graphics_text(34,80,"50",2);graphics_text(88,80,"50",2);
  }else if(challenge==CALIBRATE){
   render_background(187,94,56,18);x=abs(slider_value-plant.flow)<=(level?1:3)?231:198;y=98+(motion?(int)(anim%2):0);
   graphics_line(x-10,y-2,x,y+2,2);graphics_line(x,y+2,x+10,y-2,2);if(x==231)graphics_line(x,y+2,x,y+11,1);
  }else if(challenge==VERIFY && stage<3){render_background(74,180,180,9);for(i=0;i<3;++i)fish(74+i*80,184,i<stage?2:1);}
 }else if(page==10){
  if(lesson_action!=VERIFY||plant.verified){render_background(137,65,116,15);for(i=0;i<3;++i)learning_star(142+i*53,69+(motion?(int)((anim+i)%3)*3:0));}
  if(lesson_action==ADJUST){render_background(135,117,123,21);for(i=0;i<3;++i)river_pal(146+i*45,127,1,1);}
  if(lesson_action==VERIFY){render_background(143,124,111,9);for(i=0;i<3;++i)fish(143+i*45,128,plant.verified?3:2);}
 }else if(page==12){render_background(171,67,56,62);basin(171,67,56,62);}
 for(i=0;i<render_node_count;++i){int *n=render_nodes[i];render_actor(n[0],n[1],n[2],n[3],n[4]);}
 (void)v;
}
static int render_game_changed(void)
{
 unsigned offset,n;
 for(offset=0;offset<sizeof(plant);offset+=128){
  n=sizeof(plant)-offset;if(n>128)n=128;
  platform_cache_read((unsigned)(62400L+offset),render_compare,n);
  if(memcmp(render_compare,(unsigned char *)&plant+offset,n))return 1;
 }
 return 0;
}
static void render(void)
{
 int state[24],full,dynamic,supported,pose;long note=music_notes_played;
 unsigned snapshot=62400;
 if(!platform_cache_init()){title_ready=0;title_grade=-1;render_cursor_valid=render_valid=0;render_reference=1;render_full();render_reference=0;pointer_picture();graphics_damage(0,0,320,240);platform_present();return;}
 state[0]=page;state[1]=station;state[2]=tool;state[3]=motion;state[4]=level;
 state[5]=challenge;state[6]=stage;state[7]=revealed;state[8]=carrying;state[9]=slider_value;
 state[10]=lesson_action;state[11]=voice_id;state[12]=notice_error;state[13]=sound_enabled;
 state[14]=music_enabled;state[15]=voice_enabled;state[16]=badges;state[17]=title_jam;
 state[18]=0;state[19]=state[20]=state[21]=state[22]=state[23]=0;
 full=!render_valid||memcmp(state,render_state,sizeof(state))||render_game_changed()||strcmp(notice,render_notice)||strcmp(task_hint,render_hint);
 render_mouth_frame=(int)((MUSIC_NOW()/90)%3);pose=voice_busy?render_mouth_frame+1:0;
 dynamic=full || anim!=render_old_anim || pose!=render_old_pose || platform_singing()!=render_old_singer;
 if(page==0 && (note!=render_last_note||title_pick_frame()!=render_last_pick))dynamic=1;
 if(render_pointer_priority && !full)dynamic=0;
 render_pointer_priority=0;
 supported=page==2||page==6||page==9||page==10||page==12;
 render_cursor(0);
 if(full){
  if(!render_valid||page!=render_state[0]){title_ready=0;title_pointer_valid=0;title_grade=-1;}
  render_base=supported;render_reference=!supported;render_node_count=0;
  render_full();render_base=render_reference=0;
  if(supported)platform_cache_write(0,graphics_pixels,19200);
  memcpy(render_state,state,sizeof(state));platform_cache_write(snapshot,(unsigned char *)&plant,sizeof(plant));
  strcpy(render_notice,notice);strcpy(render_hint,task_hint);render_valid=1;++render_full_frames;
  graphics_damage(0,0,320,240);
 }
 if(dynamic){
  if(supported)render_dynamic();
  else if(!full){render_reference=1;render_full();render_reference=0;
   if(page==0){graphics_damage(60,108,250,92);graphics_damage(10,19,300,7);}else graphics_damage(0,0,320,240);
  }
  if(!full)++render_partial_frames;
 }else ++render_cursor_frames;
 if(dynamic && !full && platform_singing()!=render_old_singer){
  fill(10,19,300,7,0);voice_caption();graphics_damage(10,19,300,7);
 }
 render_cursor(1);pointer_picture();platform_present();
 if(dynamic){render_old_singer=platform_singing();render_old_anim=anim;render_old_pose=pose;render_last_note=note;render_last_pick=title_pick_frame();}
}

#endif

/* Animation time does not depend on how many input events arrive. */
static long render_animation_at=-1000L;
static int render_animation_due(void)
{
 long now=MUSIC_NOW(),age=now-render_animation_at;
 if(age<0)age+=1000000L;
 if(!motion || age<150L)return 0;
 render_animation_at=now;anim=(anim+1)%120;
 return page==0||page==2||page==6||page==9||page==10||page==12||(page==5&&plant.ended);
}
