/* Quack's station renders straight into the packed ICON2 page. The cursor
 * saves the composed pixels underneath it, including any moving parts. */
static int art_page,art_phase=-1,art_marks,art_level,art_tune,art_sound,art_tool;
static int art_voice,art_old_x,art_old_y,art_left,art_top,art_w,art_h;
static unsigned char art_under[14][6],art_row[6];
static char art_hint[56],art_notice[80];

static void art_patch(unsigned segment,unsigned src,int x,int y,int w,int h,int frame){
 int row;
 unsigned dst=(unsigned)y*160+x/2;
 src+=(unsigned)(w/2*h)*frame;
 if(w==320){memxcpy(icon2_pixels,dst,segment,src,(unsigned)160*h);return;}
 for(row=0;row<h;++row){
  memxcpy(icon2_pixels,dst,segment,src,w/2);
  dst+=160;src+=w/2;
 }
}
static void art_cursor_restore(void){
 int y;
 unsigned dst=(unsigned)art_top*160+art_left;
 for(y=0;y<art_h;++y){
  memxcpy(icon2_pixels,dst,my_ds(),art_under[y],art_w);
  dst+=160;
 }
}
static void art_cursor_draw(void){
 int y,i,at;
 unsigned dst;
 art_old_x=pointer_x;art_old_y=pointer_y;
 art_left=(pointer_x>0?pointer_x-1:0)/2;art_top=pointer_y-1;
 art_w=6;if(art_left+art_w>160)art_w=160-art_left;
 art_h=14;if(art_top+art_h>240)art_h=240-art_top;
 dst=(unsigned)art_top*160+art_left;
 at=(pointer_x-art_left*2)*84;
 for(y=0;y<art_h;++y){
  memxcpy(my_ds(),art_under[y],icon2_pixels,dst,art_w);
  for(i=0;i<art_w;++i)
   art_row[i]=(art_under[y][i]&pointer_mask[at+i])|
    (pointer_ink[at+i]*((page==9 && carrying)?6:1));
  at+=6;
  memxcpy(icon2_pixels,dst,my_ds(),art_row,art_w);dst+=160;
 }
}
static void art_controls(void){
 int i;
 erase_rows(162,78);
 if(page==6){
  tool_strip();
  graphics_text(10,207,notice_error?notice:"QUACK'S WORKSHOP / CHOOSE A TOOL",2);
 }else{
  button(112,164,96,"ALL OK");
  for(i=0;i<3;++i){
   graphics_box(235+i*24,165,16,15,1);
   if(revealed&(1<<i))tick(237+i*24,170,3);
   else graphics_text(240+i*24,169,"?",2);
  }
  graphics_text(10,187,"SWEEP ALL 3 MOUNTS. LOOSE OR ALL OK?",1);
  if(revealed==7 && !strcmp(task_hint,"Move the lens over all three bolts first."))
   graphics_text(10,206,"ALL THREE CHECKED. CHOOSE YOUR ANSWER.",2);
  else graphics_text(10,206,task_hint,2);
 }
 button(2,220,48,"MAP");button(54,220,48,"HELP");
 button(106,220,78,level?"GR 6-8":"GR 4-5");
 button(188,220,76,music_enabled?"TUNE ON":"TUNE OFF");button(268,220,50,"QUIT");
 graphics_damage(0,162,320,78);
}
static int art_touches(int x,int y,int w,int h){
 return pointer_x+9>=x && pointer_x-1<x+w && pointer_y+12>=y && pointer_y-1<y+h;
}
static void art_render(void){
 int entry=page!=art_page;
 int phase=motion?(int)(anim%4):0;
 int changed=entry || strcmp(art_notice,notice_error?notice:"") || revealed!=art_marks || level!=art_level ||
  music_enabled!=art_tune || sound_enabled!=art_sound || tool!=art_tool || strcmp(task_hint,art_hint);
 int animate=entry || phase!=art_phase || revealed!=art_marks;
 int header=entry || voice_id!=art_voice;
 int cursor=entry || pointer_x!=art_old_x || pointer_y!=art_old_y;
 if(changed && art_touches(0,162,320,78))cursor=1;
 if(header && art_touches(0,0,320,18))cursor=1;
 if(animate){
  if(art_touches(124,58,60,52)||art_touches(50,51,30,17))cursor=1;
  if(page==9 && (revealed&2) && art_touches(174,139,50,20))cursor=1;
 }
 if(!cursor && !changed && !header && !animate)return;
 if(!entry && cursor)art_cursor_restore();
 if(entry){
  graphics_damage_reset();
  memxcpy(icon2_pixels,2880,art_segment,0,23040);
  ++render_full_frames;
 }
 if(header){
  erase_rows(0,18);
  graphics_text(5,1,page==6?"PUMP HOUSE / QUACK":"QUACK / MOUNT INSPECTION",1);
  if(voice_id>=0)graphics_text(5,10,voice_clips[voice_id].caption,3);
  graphics_damage(0,0,320,18);art_voice=voice_id;
 }
 if(changed){
  strcpy(art_notice,notice_error?notice:"");
  art_controls();strcpy(art_hint,task_hint);art_level=level;art_tune=music_enabled;
  art_sound=sound_enabled;art_tool=tool;
 }
 if(changed || header)qnx_present();
 if(animate){
  art_patch(art_segment,ART_WHEEL,124,58,60,52,phase);
  art_patch(art_segment,ART_BROW,50,51,30,17,phase);
  if(page==9 && (revealed&2) && plant.condition<80)
   art_patch(art_segment,ART_BOLT,174,139,50,20,phase);
  art_phase=phase;art_marks=revealed;
  ++render_partial_frames;
 }else ++render_cursor_frames;
 if(cursor)art_cursor_draw();art_page=page;render_pointer_priority=0;
}
static int art_map_target(void){
 if(in_rect(17,24,118,78))return 0;
 if(in_rect(8,112,120,65))return 1;
 if(in_rect(151,34,155,65))return 2;
 if(in_rect(180,108,129,64))return 3;
 return -1;
}
static int tour_target=-2,tour_jam=-1;
static void art_tour(void){
 int title=page==0,tag=title?1:2;
 int entry=art_page!=tag;
 int target=station;
 int phase=motion?(title?(music_enabled && sound_enabled && music_sounding?(music_step&3):0):anim%4):0;
 int controls=entry || level!=art_level || music_enabled!=art_tune ||
  title_jam!=tour_jam || sound_enabled!=art_sound;
 int label=!title && target!=tour_target;
 if(title){title_drawn_pick=title_pick_frame();title_drawn_note=music_notes_played;}
 if(!entry && !label && !controls && phase==art_phase && pointer_x==art_old_x && pointer_y==art_old_y)return;
 if(!entry)art_cursor_restore();
 if(entry){
  graphics_damage_reset();
  if(title){
   memxcpy(icon2_pixels,2240,title_segment,0,30720);
  }else memxcpy(icon2_pixels,2880,map_segment,0,29120);
 }
 if(controls){
  if(title){
   erase_rows(0,14);graphics_text(10,3,"WASI RIVER BLUEGRASS",1);
   graphics_damage(0,0,320,14);
   erase_rows(206,34);
   button(10,207,72,"HELP");button(110,207,102,"PLAY");
   button(230,207,80,level?"GR 6-8":"GR 4-5");
   graphics_text(18,229,"J JAM    B SOUND    T MUSIC    Q QUIT",2);
   graphics_damage(0,206,320,34);
  }else{
   erase_rows(0,18);graphics_text(6,5,"RIVER KEEPERS / CHOOSE A STATION",1);
   graphics_damage(0,0,320,18);
   erase_rows(200,40);graphics_text(9,206,"VISIT",1);
   button(2,220,48,"MAP");button(54,220,48,"HELP");button(106,220,78,level?"GR 6-8":"GR 4-5");
   button(188,220,76,music_enabled?"TUNE ON":"TUNE OFF");button(268,220,50,"QUIT");
   graphics_damage(0,200,320,40);
  }
  tour_jam=title_jam;art_level=level;
  art_tune=music_enabled;art_sound=sound_enabled;
 }
 if(!title && (controls || label)){
  fill(45,205,64,9,0);graphics_text(45,206,station_names[target],2);
  graphics_damage(44,205,68,9);tour_target=target;
 }
 if(controls || label)qnx_present();
 if(entry || phase!=art_phase){
  if(title)art_patch(title_segment,TITLE_PICK,164,128,34,24,phase);
  else art_patch(map_segment,MAP_FOAM,170,63,42,16,phase);
 }
 art_cursor_draw();art_page=tag;art_phase=phase;render_pointer_priority=0;
 if(title)++title_frames;
}
