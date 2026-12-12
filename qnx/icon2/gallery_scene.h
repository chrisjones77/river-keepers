/* A view is a set of packed rectangles. The shared game owns all readings,
 * hitboxes and outcomes. Only artwork and its cursor are native to ICON2. */
static int gallery_state[20],gallery_last=-1,gallery_phase;
static char gallery_notice[80],gallery_hint[56];

static int gallery_view(void){
 static int rooms[4]={-1,G_LAB,G_AIR,G_OFFICE};
 static int games[7]={-1,-1,G_SAMPLE,G_REPAIR,G_ADJUST,G_CALIBRATE,G_VERIFY};
 static int lessons[7]={-1,G_LESSON_INSPECT,G_LESSON_SAMPLE,G_LESSON_REPAIR,
  G_LESSON_ADJUST,G_LESSON_CALIBRATE,G_LESSON_VERIFY};
 switch(page){
 case 1:return G_HELP;
 case 3:return G_INCIDENT;
 case 4:return G_TREND;
 case 5:if(plant.ended)return handoff_ok(&plant)?G_REWARD:G_REVIEW;
 case 8:return G_AUDIT;
 case 6:return rooms[station];
 case 7:return G_COSTS;
 case 9:if(challenge==SAMPLE && level)return G_SAMPLE_HARD;
  if(challenge>=INSPECT && challenge<=VERIFY)return games[challenge];break;
 case 10:if(lesson_action>=INSPECT && lesson_action<=VERIFY)return lessons[lesson_action];break;
 case 12:return G_WATER;
 }
 return -1;
}
static unsigned gallery_open(int id){
 int i;
 if(!gallery_slots){
  for(i=0;i<2;++i){
   gallery_seg[i]=alloc_segment((G_MAX_BYTES+15)/16);
   if(!gallery_seg[i])break;
   ++gallery_slots;
  }
 }
 if(!gallery_slots)return 0;
 for(i=0;i<gallery_slots;++i)if(gallery_id[i]==id)return gallery_seg[i];
 i=gallery_slot;gallery_slot=(gallery_slot+1)%gallery_slots;
 gallery_id[i]=-1;
 if(!art_read_into(gallery_file[id],gallery_seg[i],gallery_size[id]))return 0;
 gallery_id[i]=id;return gallery_seg[i];
}
static void gallery_paint(int id,int phase,int full){
 int i,*r,gate,x,y;
 if(!gallery_current)return;
 for(i=gallery_first[id];i<gallery_first[id+1];++i){
  r=gallery_rect[i];
  if(!full && r[5]==1)continue;
  gate=r[6];x=r[0];y=r[1];
  if(gate==1 && carrying)continue;
  if(gate>=2 && gate<=4 && stage<gate-1)continue;
  if(gate==5)y=172-plant.capacity;
  if(gate>=6 && gate<=8){
   if(stage<=gate-6)continue;
   y=169-(plant.flow>100?100:plant.flow);
  }
  if(gate>=9 && gate<=11 && stage!=gate-9)continue;
  if(gate==12)x=56+slider_value*2;
  art_patch(gallery_current,r[4],x,y,r[2],r[3],r[5]>1?phase:0);
 }
}
/* Keep the original graph and table values as foreground ink on the
 * illustrated panel. Each source byte encodes four two-bit pixels. */
static void gallery_document_ink(void){
 unsigned row[80],dst;
 int x,y,b,g,v;
 for(y=45;y<204;++y){
  dst=(unsigned)y*160;
  memxcpy(my_ds(),row,gallery_current,(unsigned)(y-27)*160,160);
  for(x=1;x<79;++x){
   b=graphics_pixels[y*80+x];if(!b)continue;
   g=icon2_ink[y/60][b];v=icon2_mask[b];
   row[x]=(row[x]&~v)|(g&v);
  }
  memxcpy(icon2_pixels,dst,my_ds(),row,160);
 }
}
static void gallery_details(int id){
 char b[56];int i;
 if(id>=G_HELP && id<=G_COSTS)gallery_document_ink();
 if(id==G_LAB || id==G_AIR || id==G_OFFICE){
  erase_rows(152,17);
  if(id==G_LAB){
   if(plant.sampled)sprintf(b,"PANEL %d   SAMPLE %d",plant.flow+plant.bias,plant.flow);
   else sprintf(b,"PANEL %d   SAMPLE UNKNOWN",plant.flow+plant.bias);
  }else if(id==G_AIR)sprintf(b,"BLOWERS / CAPACITY %d",plant.capacity);
  else sprintf(b,"INSPECT %s  VERIFY %s  NOTE %s",yes_no(plant.inspected),yes_no(plant.verified),yes_no(plant.documented));
  graphics_text(9,157,b,1);graphics_damage(0,152,320,17);
 }else if(id==G_ADJUST || id==G_CALIBRATE){
  fill(160,86,148,18,0);
  if(id==G_ADJUST)sprintf(b,"50 + 50    SET %d",slider_value);
  else sprintf(b,"REF %d    SET %d",plant.flow,slider_value);
  graphics_text(164,92,b,2);graphics_damage(160,86,148,18);
 }else if(id==G_REWARD || id==G_REVIEW){
  erase_rows(135,31);
  for(i=0;i<3;++i){
   if(badges&(1U<<i))tick(23+i*102,148,3);
   else graphics_box(23+i*102,142,10,10,1);
   graphics_text(43+i*102,144,i==0?"PUMP":i==1?"FLOOD":"GAUGE",1);
  }
  graphics_damage(0,135,320,31);
 }
 qnx_present();
}
static void gallery_present(int id){
 int *r=gallery_rect[gallery_first[id]];
 graphics_damage_reset();
 if(r[2]==320){
  if(r[1]>0)graphics_damage(0,0,320,r[1]);
  graphics_damage(0,r[1]+r[3],320,240-r[1]-r[3]);
 }else graphics_damage(0,0,320,240);
 qnx_present();
}
/* Pose 0 is a resting downbeat. Poses 4 and 5 are the cheer and double take. */
static int player_last=-1;
static unsigned player_seen[3],player_missing;
static int player_id(int id){
 if(id==G_LAB || id==G_AIR || id==G_OFFICE)return id-G_LAB;
 if(id==G_ADJUST || id==G_LESSON_ADJUST)return 1;
 if(id==G_VERIFY || id==G_LESSON_VERIFY || id==G_REVIEW || id==G_REWARD)return 2;
 if(id==G_SAMPLE || id==G_SAMPLE_HARD || id==G_CALIBRATE ||
    id==G_LESSON_CALIBRATE || id==G_LESSON_SAMPLE)return 0;
 return -1;
}
static void player_paint(int who,int id,int pose){
 static char *file[3]={"/plant/bandlab","/plant/bandair","/plant/bandoffice"};
 FILE *fp;unsigned segment,*r=player_layout[who];
 int x=2,y=167;
 if(player_loaded!=who){
  if(!art_segment || !title_segment || (player_missing&(1U<<who)))return;
  fp=fopen(file[who],"r");if(!fp){player_missing|=1U<<who;return;}
  /* These two stages are off screen. Keep the map and audio banks resident. */
  player_loaded=-1;player_dirty=3;
  if(!art_read_stream(fp,art_segment,r[4]/2) ||
     !art_read_stream(fp,title_segment,r[5]-r[4]/2)){player_missing|=1U<<who;fclose(fp);return;}
  fclose(fp);
  player_loaded=who;
 }
 player_seen[who]|=1U<<pose;
 segment=pose<3?art_segment:title_segment;
 if(page==6){art_patch(segment,0,r[0],r[1],r[2],r[3],pose%3);return;}
 if(page==10 || id==G_ADJUST || id==G_CALIBRATE){
  /* Centre a life-size cut of the performance between the lesson and its diagram. */
  unsigned offset=(unsigned)(r[2]/2)*(r[3]*(pose%3)+12);
  int lesson=page==10;
  x=((lesson?184:150)-r[2])/2;
  art_patch(segment,offset,x&~1,lesson?66:61,r[2],lesson?75:50,0);
  return;
 }
 else if(id==G_VERIFY){x=276;y=94;}
 else if(page==5){x=2;y=93;}

 art_patch(title_segment,r[4]/2,x,y,44,34,pose);
}
static void render(void){
 int id,entry,full,phase,move_cursor,animate,state[20],who,pose,reaction;
 if(page==0 && (player_dirty&2)){
  if(!art_read_into("/plant/titleart",title_segment,TITLE_BYTES)){free_segment(title_segment);title_segment=0;}
  player_dirty&=~2;player_loaded=-1;
 }
 if((page==0 && title_segment)||(page==2 && map_segment)){art_tour();return;}
 if(art_segment && ((page==6 && station==0)||(page==9 && challenge==INSPECT))){
  if(player_dirty&1){
   if(!art_read_into("/plant/pumpart",art_segment,ART_BYTES)){free_segment(art_segment);art_segment=0;}
   player_dirty&=~1;player_loaded=-1;
  }
  if(art_segment){art_render();return;}
 }
 id=gallery_view();
 entry=art_page!=32+page || id!=gallery_last;
 if(entry){gallery_last=id;gallery_current=id>=0?gallery_open(id):0;}
 state[0]=plant.tick;state[1]=plant.event_count;state[2]=plant.version;
 state[3]=plant.scenario;state[4]=voice_id;state[5]=tool;state[6]=stage;
 state[7]=carrying;state[8]=level;state[9]=slider_value;state[10]=music_enabled;
 state[11]=voice_enabled;state[12]=sound_enabled;state[13]=motion;state[14]=badges;
 state[15]=revealed;state[16]=station;state[17]=plant.ended;state[18]=plant.verified;state[19]=title_jam;
 full=entry || memcmp(state,gallery_state,sizeof(state)) || strcmp(notice,gallery_notice) || strcmp(task_hint,gallery_hint);
 phase=motion?anim%4:0;who=player_id(id);
 pose=motion && music_enabled && sound_enabled && music_sounding?(music_step&3):0;
 reaction=0;
 if(page==10)reaction=id==G_LESSON_VERIFY && !plant.verified?5:4;
 else if(page==5)reaction=id==G_REVIEW?5:4;
 else if(crew_actor==who && crew_event && (unsigned)((unsigned)get_ticks()-crew_at)<48)reaction=crew_event;
 if(reaction && (!motion || pose!=3))pose=reaction;
 animate=phase!=gallery_phase || (who>=0 && pose!=player_last);
 move_cursor=pointer_x!=art_old_x || pointer_y!=art_old_y;
 if(!full && !move_cursor && !animate)return;
 if(!entry)art_cursor_restore();
 if(full){
  graphics_damage_reset();title_ready=0;
  render_full();
  if(gallery_current){gallery_present(id);gallery_paint(id,phase,1);gallery_details(id);}
  else{graphics_damage(0,0,320,240);qnx_present();}
  memcpy(gallery_state,state,sizeof(state));strcpy(gallery_notice,notice);strcpy(gallery_hint,task_hint);
  ++render_full_frames;
 }else if(animate && id>=0)gallery_paint(id,phase,0);
 if(gallery_current && who>=0 && (full || animate)){
  player_paint(who,id,pose);player_last=pose;
 }
 art_cursor_draw();art_page=32+page;gallery_phase=phase;render_pointer_priority=0;
}
