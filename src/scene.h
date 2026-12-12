#ifndef PLANT_SINGING
#define platform_singing() 0
#define platform_singer() (-1)
#endif
#ifndef PLANT_RETAINED_RENDER
#define platform_collecting() 0
#define platform_mouth_phase() ((MUSIC_NOW()/90)%3)
#endif
static void pump(int x,int y,int r);
static void river_pal(int x,int y,int kind,int cheer);
static void actor(int x,int y,int kind,int expression);
static void actor_face(int x,int y,int kind,int expression);
/* Original four-colour scenery. Animation never changes the game model. */
static int station, tool, motion = 1;
static unsigned int anim, idle_frames, badges;
static int walker = 45;
static const char *station_names[] = {"PUMP", "LAB", "AIR", "OFFICE"};
static const int station_tools[4][4] = {
 {INSPECT, REPAIR, VERIFY, WAIT}, {SAMPLE, CALIBRATE, VERIFY, WAIT},
 {ADJUST, SAMPLE, VERIFY, WAIT}, {ESCALATE, DEFER, DOCUMENT, FINISH}
};
static const char *tool_names[] = {"WAIT","LOOK","SAMPLE","REPAIR","BOOST","MATCH","TEST","CALL","NOTE","LATER","FINISH"};
static void fill(int x,int y,int w,int h,int c)
{
 static unsigned calls;
 int row,left,right; unsigned char pattern=(unsigned char)((c&3)*85);
 if(x<0){w+=x;x=0;} if(y<0){h+=y;y=0;}
 if(x+w>320)w=320-x;
 if(y+h>240)h=240-y;
 if(w<=0||h<=0)return;
 if(graphics_capture_active)graphics_capture_fill(x,y,w,h);
 for(row=y;row<y+h;++row) {
  left=x;right=x+w;
  while(left<right && left%4)graphics_pixel(left++,row,c);
  while(right>left && right%4)graphics_pixel(--right,row,c);
  if(right>left)memset(graphics_pixels+row*80+left/4,pattern,(right-left)/4);
 }
 if(++calls>=8){calls=0;music_update();}
}
static void disk(int x,int y,int r,int c)
{
 int a,b;
 for(b=-r;b<=r;++b) {
  a=r;while(a*a+b*b>r*r)--a;
  fill(x-a,y+b,2*a+1,1,c);
 }
}
static void ring(int x,int y,int r,int c)
{
 disk(x,y,r,c);disk(x,y,r-2,0);
}
static void tick(int x,int y,int c)
{
 graphics_line(x,y,x+4,y+4,c);graphics_line(x+4,y+4,x+12,y-6,c);
 graphics_line(x,y+1,x+4,y+5,c);graphics_line(x+4,y+5,x+12,y-5,c);
}
static void fish(int x,int y,int c)
{
 if(platform_collecting())return;
 graphics_line(x,y,x+7,y-4,c);graphics_line(x+7,y-4,x+14,y,c);
 graphics_line(x+14,y,x+7,y+4,c);graphics_line(x+7,y+4,x,y,c);
 graphics_line(x+14,y,x+19,y-4,c);graphics_line(x+14,y,x+19,y+4,c);
 graphics_pixel(x+4,y-1,1);
}
static void keeper(int x,int y)
{
 if(platform_collecting())return;
 disk(x+9,y+18,7,2); /* beaver tail */
 fill(x+6,y+13,2,11,0);fill(x+10,y+13,2,11,0);
 disk(x,y,8,2);fill(x-10,y-6,20,3,2);
 graphics_pixel(x-3,y,0);graphics_pixel(x+3,y,0);
 fill(x-2,y+3,4,5,1);fill(x-6,y+9,12,12,3);
 graphics_line(x-4,y+21,x-7+(int)(anim%3),y+27,1);
 graphics_line(x+4,y+21,x+7-(int)(anim%3),y+27,1);
 graphics_line(x-7,y+12,x-12,y+17,2);
 graphics_line(x+7,y+12,x+12,y+7+(int)(anim%3),2);
}
static void tree(int x,int y)
{
 fill(x-1,y,3,12,2);graphics_line(x,y-12,x-9,y+3,3);
 graphics_line(x-9,y+3,x+9,y+3,3);graphics_line(x+9,y+3,x,y-12,3);
}
static void waves(int y,int height)
{
 int i,j,x;
 if(platform_collecting())return;
 for(j=0;j<height;j+=8)for(i=0;i<11;++i){
  x=i*31+(int)(anim%16)-15;
  graphics_line(x,y+j,x+8,y+j+2,1);graphics_line(x+8,y+j+2,x+18,y+j,1);
 }
}
static void flow_pipe(int x,int y,int x2,int y2)
{
 int i;
 graphics_line(x,y,x2,y2,1);graphics_line(x,y+5,x2,y2+5,1);
 if(!platform_collecting() && y==y2)for(i=x+4;i<x2;i+=15)fill(i+(int)(anim%6),y+2,3,2,3);
}
static void pump_draw(int x,int y,int r)
{
 int d=(int)(anim%4),i;
 fill(x-r-6,y-r-6,r*2+12,r*2+12,1);
 fill(x-r-4,y-r-4,r*2+8,r*2+8,0);
 ring(x,y,r,3);disk(x,y,4,2);
 if(d&1){graphics_line(x-r+5,y-r+5,x+r-5,y+r-5,2);graphics_line(x-r+5,y+r-5,x+r-5,y-r+5,2);}
 else {graphics_line(x-r+3,y,x+r-3,y,2);graphics_line(x,y-r+3,x,y+r-3,2);}
 for(i=-1;i<=1;i+=2){fill(x+i*(r-2)-2,y+r+7,5,5,2);}
}
static void basin(int x,int y,int w,int h)
{
 int i,j,yy;
 graphics_box(x,y,w,h,1);graphics_box(x+2,y+2,w-4,h-4,1);
 fill(x+4,y+h-9,w-8,4,2);
 if(!platform_collecting())for(i=8;i<w-6;i+=11){
  yy=y+10+(int)((anim*3+i)%(h-24));
  graphics_box(x+i,yy,3,3,3);
 }
 for(j=0;j<3;++j)graphics_line(x+5,y+7+j,x+w-6,y+7+j,3);
}
static void action_icon(int a,int x,int y,int c)
{
 if(a==INSPECT){ring(x,y,6,c);graphics_line(x+4,y+4,x+11,y+11,c);}
 else if(a==SAMPLE){graphics_box(x-5,y-7,10,17,c);fill(x-3,y+2,6,6,3);graphics_line(x-7,y-8,x+7,y-8,c);}
 else if(a==REPAIR||a==CALIBRATE){graphics_line(x-7,y+9,x+6,y-4,c);ring(x+6,y-5,5,c);fill(x+5,y-10,3,5,0);}
 else if(a==VERIFY){tick(x-7,y+2,c);}
 else if(a==ADJUST){graphics_line(x-9,y+8,x+9,y+8,c);graphics_line(x,y+5,x,y-8,c);graphics_line(x,y-8,x-5,y-2,c);graphics_line(x,y-8,x+5,y-2,c);}
 else if(a==DOCUMENT){graphics_box(x-7,y-9,15,20,c);graphics_line(x-4,y-4,x+4,y-4,c);graphics_line(x-4,y,x+4,y,c);graphics_line(x-4,y+4,x+2,y+4,c);}
 else if(a==ESCALATE){graphics_box(x-8,y-5,16,10,c);fill(x-11,y-9,5,9,c);fill(x+7,y-9,5,9,c);}
 else if(a==FINISH){graphics_line(x-5,y+10,x-5,y-10,c);fill(x-4,y-10,14,9,c);}
 else {ring(x,y,9,c);graphics_line(x,y,x,y-6,c);graphics_line(x,y,x+5,y+3,c);}
}
static void tool_strip(void)
{
 int i,a,x;
 for(i=0;i<4;++i){
  x=8+i*77;a=station_tools[station][i];
  graphics_box(x,171,72,32,i==tool?2:1);
  action_icon(a,x+15,185,i==tool?2:1);
  graphics_text(x+30,183,tool_names[a],i==tool?2:1);
 }
}
static void map_page(void)
{
 int i,x,target=45+station*76;
 graphics_clear();
 /* A place to explore: hillside, paths, working plant, and river. */
 graphics_line(0,63,58,43,3);graphics_line(58,43,100,60,3);
 graphics_line(100,60,173,40,3);graphics_line(173,40,240,61,3);
 graphics_line(240,61,295,44,3);graphics_line(295,44,319,53,3);
 disk(278,36,7,2);tree(9,83);tree(303,120);
 for(i=0;i<4;++i){
  x=15+i*76;
  if(i==0){flow_pipe(4,106,x+8,106);pump(x+30,93,19);}
  if(i==1){graphics_box(x+7,70,49,45,1);graphics_line(x+2,70,x+31,53,2);graphics_line(x+31,53,x+61,70,2);action_icon(SAMPLE,x+31,92,1);}
  if(i==2){basin(x,78,65,43);}
  if(i==3){graphics_box(x+4,71,55,46,1);graphics_line(x,71,x+32,54,2);graphics_line(x+32,54,x+64,71,2);graphics_box(x+25,94,13,23,2);graphics_box(x+10,80,10,9,3);}
  graphics_text(x+8,126,station_names[i],station==i?2:1);
  if(i==station){graphics_line(x+14,47,x+30,54,2);graphics_line(x+30,54,x+46,47,2);}
 }
 flow_pipe(72,112,166,112);
 graphics_line(0,145,319,145,2);
 for(i=0;i<20;++i)fill(i*17,148,8,1,2);
 if(!platform_collecting()){
 if(motion){if(walker<target)walker+=walker+8>target?target-walker:8;if(walker>target)walker-=walker-8<target?walker-target:8;}
 else walker=target;
 }
 keeper(walker,141);
 waves(177,25);fish(16+(int)(anim%100)*2,190,2);fish(278-(int)(anim%80)*2,179,3);
}
/* Fictional learning companions. Their dance never changes a target or value. */
static void river_pal_draw(int x,int y,int kind,int cheer)
{
 int lift=cheer && motion?(int)(anim%3)*2:2;
 if(platform_collecting())return;
 if(kind==0){ /* Professor Ribbit, keeper of independent evidence. */
  disk(x,y,7,3);disk(x-4,y-5,3,1);disk(x+4,y-5,3,1);
  graphics_pixel(x-4,y-5,0);graphics_pixel(x+4,y-5,0);
  graphics_line(x-3,y+2,x+3,y+2,0);
 }else if(kind==1){ /* A cartoon microbe, not a microscopic scale drawing. */
  disk(x,y,7,1);disk(x,y,6,3);graphics_pixel(x-2,y-2,1);graphics_pixel(x+2,y-2,1);
  graphics_line(x-2,y+2,x+2,y+2,1);
  graphics_line(x-3,y-6,x-5,y-10,2);graphics_line(x+3,y-6,x+5,y-10,2);
 }else if(kind==2){ /* Inspector Quack, with a hardhat and extremely small feet. */
  disk(x,y,6,2);disk(x+3,y-6,4,2);fill(x+6,y-6,5,2,1);
  graphics_pixel(x+4,y-7,0);fill(x-1,y-11,9,2,1);
 }else{ /* The shift-note robot. */
  graphics_box(x-6,y-7,13,14,1);fill(x-4,y-5,3,3,2);fill(x+2,y-5,3,3,2);
  graphics_line(x-3,y+3,x+3,y+3,3);
 }
 graphics_line(x-6,y+2,x-11,y-lift,1);
 graphics_line(x+6,y+2,x+11,y-lift,1);
 graphics_line(x-3,y+6,x-5,y+9,2);graphics_line(x+3,y+6,x+5,y+9,2);
}
static void learning_star(int x,int y)
{
 if(platform_collecting())return;
 graphics_line(x-4,y,x+4,y,2);graphics_line(x,y-4,x,y+4,2);
 graphics_pixel(x-2,y-2,1);graphics_pixel(x+2,y+2,1);
}
/* Large original character portraits, drawn with the four-colour primitives.
 * Expressions: 0 curious, 1 concentrating, 2 pleased; never hidden-state hints. */
static void actor_face_draw(int x,int y,int kind,int expression)
{
 int blink=motion && anim%24==23,look=motion?(int)(anim%3)-1:0;
 disk(x,y,19,1);disk(x,y,17,kind==3?0:kind==2?2:3);
 if(kind==0){
  disk(x-10,y-11,10,2);disk(x+10,y-11,10,2);
  disk(x-10,y-11,8,1);disk(x+10,y-11,8,1);
 }else if(kind==1){
  graphics_line(x-10,y-16,x-15,y-23,2);disk(x-15,y-23,3,1);
  graphics_line(x+10,y-16,x+15,y-23,2);disk(x+15,y-23,3,1);
 }else if(kind==2){
  fill(x-17,y-21,34,6,1);fill(x-11,y-27,22,8,2);
  fill(x-1,y-26,3,9,0);
 }else{
  graphics_box(x-20,y-20,41,40,1);fill(x-23,y-7,4,12,2);fill(x+20,y-7,4,12,2);
  graphics_line(x,y-21,x,y-28,1);disk(x,y-29,2,2);
 }
 if(kind!=0){disk(x-8,y-5,6,1);disk(x+8,y-5,6,1);}
 if(blink){graphics_line(x-13,y-6,x-4,y-6,0);graphics_line(x+4,y-6,x+13,y-6,0);}
 else{fill(x-10+look,y-9,4,7,0);fill(x+6+look,y-9,4,7,0);}
 if(expression==1){graphics_line(x-13,y-13,x-4,y-10,0);graphics_line(x+4,y-10,x+13,y-13,0);}
 if(kind==2){fill(x-11,y+4,26,7,1);graphics_line(x-8,y+8,x+12,y+8,0);}
 else if(expression==2){
  disk(x,y+8,7,0);fill(x-6,y+2,13,4,kind==3?0:3);fill(x-3,y+9,7,3,1);
 }else if(expression==1)graphics_line(x-7,y+8,x+7,y+8,1);
 else{ring(x+1,y+8,4,1);}
 if(motion && voice_busy && (voice_id>=0||platform_singing()) && (platform_singing()?platform_singer():voice_clips[voice_id].actor)==kind){
  fill(x-7,y+5,15,3+(int)platform_mouth_phase()*2,0);
  if(kind==3)fill(x-5,y+7,11,2,2);
  else fill(x-3,y+7,7,2,1);
 }
}
static void actor_draw(int x,int y,int kind,int expression)
{
 int lift=expression==2 && motion?(int)(anim%3)*3:3;
 /* Coat/vest and large gesturing hands are behind the face. */
 fill(x-14,y+14,29,29,kind==0?1:2);fill(x-2,y+17,4,25,0);
 graphics_line(x-14,y+20,x-25,y+26-lift,1);disk(x-25,y+26-lift,4,1);
 graphics_line(x+14,y+20,x+25,y+20-lift,1);disk(x+25,y+20-lift,4,1);
 fill(x-15,y+42,12,5,1);fill(x+4,y+42,12,5,1);
 if(kind==3){graphics_box(x-8,y+18,17,18,1);graphics_line(x-5,y+24,x+5,y+24,0);}
 actor_face_draw(x,y,kind,expression);
}
#ifndef PLANT_RETAINED_RENDER
static void pump(int x,int y,int r){pump_draw(x,y,r);}
static void river_pal(int x,int y,int kind,int cheer){river_pal_draw(x,y,kind,cheer);}
static void actor(int x,int y,int kind,int expression){actor_draw(x,y,kind,expression);}
static void actor_face(int x,int y,int kind,int expression){actor_face_draw(x,y,kind,expression);}
#endif
static void work_page(void)
{
 int i,j,a,v,expression;char b[48];
 graphics_clear();graphics_text(10,30,station_names[station],2);
#ifdef PLANT_ICON2
 if(gallery_current && station>0){
  graphics_text(228,30,station==1?"RIBBIT":station==2?"OXY":"POST-BOT",1);
 }else
#endif
 if(station==0){
  graphics_text(231,30,"QUACK",1);
  flow_pipe(8,96,48,96);flow_pipe(120,96,218,96);pump(84,95,29);
  if(!plant.inspected)graphics_text(75,143,"?",2);
  else if(plant.condition<80)graphics_text(65,143,"LOOSE",2);else tick(76,146,3);
  ring(181,67,18,1);graphics_line(181,67,plant.inspected?181+(plant.condition-50)/4:181,51,2);
  graphics_text(165,112,plant.verified?"PASS":plant.inspected?"SEEN":"?",plant.verified?3:1);
  expression=plant.verified?2:plant.inspected?1:0;actor(276,95,2,expression);
  action_icon(INSPECT,238,131,1);
  graphics_text(10,160,"LOOK FIRST. FIX. THEN TEST.",1);
 }else if(station==1){
  graphics_text(228,30,"RIBBIT",1);
  for(i=0;i<2;++i){
   j=20+i*115;v=i?plant.flow:plant.flow+plant.bias;
   graphics_box(j,61,52,77,1);graphics_box(j+15,51,22,11,1);
   if(!i||plant.sampled){
    if(v>100)v=100;
    if(v<0)v=0;
    fill(j+3,134-v*65/100,46,v*65/100,3);
    if(!platform_collecting())for(a=0;a<3;++a)graphics_pixel(j+9+a*12,132-(int)((anim*3+a*9)%32),1);
    sprintf(b,"%d",i?plant.flow:plant.flow+plant.bias);graphics_text(j+16,145,b,2);
   }else graphics_text(j+22,96,"?",2);
  }
  graphics_text(24,43,"PANEL",1);graphics_text(137,43,"SAMPLE",1);
  graphics_text(98,95,plant.sampled?(plant.bias?"!":"="):"?",2);
  actor(276,95,0,plant.sampled?1:0);action_icon(SAMPLE,238,134,1);
  graphics_text(10,160,"COMPARE SAMPLE AND GAUGE",1);
 }else if(station==2){
  graphics_text(246,30,"OXY",1);
  sprintf(b,"CAPACITY %d",plant.capacity);graphics_text(104,45,b,2);
  basin(14,61,191,90);flow_pipe(205,108,222,108);
  for(i=0;i<3;++i)river_pal(50+i*53,112,1,1);
  actor(276,95,1,plant.changed?2:0);
  graphics_text(10,160,"TINY MICROBES USE OXYGEN",1);
 }else{
  graphics_text(226,30,"POST-BOT",1);
  keeper(45,82);fill(17,118,90,7,2);fill(29,125,7,29,1);fill(91,125,7,29,1);
  action_icon(ESCALATE,83,102,1);
  graphics_box(123,51,88,104,1);fill(145,45,40,10,2);
  for(i=0;i<3;++i){graphics_box(133,70+i*25,13,13,1);graphics_line(155,75+i*25,200,75+i*25,1);}
  if(plant.inspected)tick(133,77,3);
  if(plant.verified)tick(133,102,3);
  if(plant.documented)tick(133,127,3);
  actor(276,95,3,plant.documented?2:0);
  if(plant.escalated)graphics_text(15,45,"CALLED",2);
  if(plant.deferred)graphics_text(15,58,"NEXT SHIFT",2);
  graphics_text(10,160,"PASS YOUR CLUES TO THE NEXT TEAM",1);
 }
 tool_strip();a=station_tools[station][tool];
 sprintf(b,"%s  T%d A%d S%d C%d",tool_names[a],actions[a].time,actions[a].attention,actions[a].supplies,actions[a].crew);
 graphics_text(10,207,b,2);
}
static void reward_page(void)
{
 int i,x,y;const char *title=plant.verified?"VERIFIED!":handoff_ok(&plant)?"ASKED FOR HELP":"KEEP INVESTIGATING";
 graphics_clear();graphics_text(95,32,title,handoff_ok(&plant)?3:2);
 if(handoff_ok(&plant))for(i=0;i<30;++i){x=(i*73+17)%312;y=45+(int)((anim*5+i*17)%108);graphics_line(x,y,x+2,y+3,(i%2)+2);}
 keeper(43,111);
 for(i=0;i<3;++i){
  x=112+i*76;ring(x,98,26,(badges&(1U<<i))?2:1);
  if(badges&(1U<<i)){fill(x-10,84,21,20,2);fill(x-3,104,7,11,2);fill(x-14,116,29,4,2);tick(x-6,95,0);}
  else graphics_text(x-2,94,"?",1);
  graphics_text(x-14,136,i==0?"PUMP":i==1?"FLOOD":"GAUGE",1);
 }
 graphics_box(51,174,82,23,1);graphics_text(67,182,"NEXT",2);
 graphics_box(145,174,82,23,1);graphics_text(157,182,"RETRY",2);
 graphics_box(243,174,70,23,1);graphics_text(261,182,"LOG",2);
}
