/* Pointer games: fictional lab tasks, not instructions for real equipment. */
static int pointer_x=160,pointer_y=120;
static int challenge=-1,stage,revealed,carrying,level;
static int slider_value,lesson_action;
static unsigned challenges_won,challenge_misses;
#ifdef PLANT_ICON2
static unsigned crew_at;
static int crew_event,crew_actor;
static void crew_react(int who,int pose){crew_actor=who;crew_event=pose;crew_at=(unsigned)get_ticks();}
#endif
static char task_hint[56];
static const char *lesson_a,*lesson_b;
static void complete_action(int a);
static int near_point(int x,int y,int r)
{
 long dx=pointer_x-x,dy=pointer_y-y;
 return dx*dx+dy*dy<=(long)r*r;
}
static int in_rect(int x,int y,int w,int h)
{
 return pointer_x>=x && pointer_x<x+w && pointer_y>=y && pointer_y<y+h;
}
static void button(int x,int y,int w,const char *text)
{
 graphics_box(x,y,w,16,1);graphics_text(x+4,y+5,text,1);
}
static void miss(const char *hint)
{
#ifdef PLANT_ICON2
 if(challenge==ADJUST)crew_react(1,5);
 else if(challenge==VERIFY)crew_react(2,5);
 else if(challenge==SAMPLE || challenge==CALIBRATE)crew_react(0,5);
#endif
 ++challenge_misses;strcpy(task_hint,hint);sound_effect(2);
 if(challenge>=INSPECT && challenge<=VERIFY)voice_request(18+challenge-INSPECT,0);
}
static int sample_lane(int x,int y)
{
 int r=level?9:15;
 return (x>=38-r && x<=110+r && y>=120-r && y<=120+r) ||
  (x>=110-r && x<=110+r && y>=80-r && y<=120+r) ||
  (x>=110-r && x<=215+r && y>=80-r && y<=80+r) ||
  (x>=215-r && x<=215+r && y>=80-r && y<=120+r) ||
  (x>=215-r && x<=279+r && y>=120-r && y<=120+r);
}
static int inspect_x(int i){
#ifdef PLANT_ICON2
 if(art_segment)return 124+72*i;
#endif
 return 80+i*80;
}
static int inspect_y(void){
#ifdef PLANT_ICON2
 if(art_segment)return 152;
#endif
 return 103;
}
static void challenge_motion(int oldx,int oldy)
{
 int i,x,y,n,dx,dy,r=level?13:20;
 if(challenge==INSPECT){
  for(i=0;i<3;++i)if(near_point(inspect_x(i),inspect_y(),r))revealed|=1<<i;
 }
 if(challenge!=SAMPLE || !carrying)return;
 dx=pointer_x-oldx;dy=pointer_y-oldy;n=abs(dx)>abs(dy)?abs(dx):abs(dy);
 for(i=1;i<=n;++i){
  x=oldx+(int)((long)dx*i/n);y=oldy+(int)((long)dy*i/n);
  if(!sample_lane(x,y)){carrying=0;miss("Off the path. Pick up a fresh bottle.");break;}
 }
}
static void begin_challenge(int a)
{
#ifdef PLANT_ICON2
 crew_event=0;
#endif
 challenge=a;stage=revealed=carrying=0;slider_value=0;
 page=9;notice_error=0;
 strcpy(task_hint,"Take your time. Click MAP to leave.");
 if(a==INSPECT)challenge_motion(pointer_x,pointer_y);
}
static void show_lesson(int a)
{
 lesson_action=a;page=10;
 switch(a){
 case INSPECT:
  lesson_a="Look before changing anything.";
  lesson_b=plant.condition<80?"You found a loose mount. It needs repair.":"The mounts look secure. Check a sample next.";break;
 case SAMPLE:
  lesson_a="Keep a sample free of extra dirt.";
  lesson_b="Clear water is not proof it is safe to drink.";break;
 case REPAIR:
  lesson_a="Repair the fault you observed.";
  lesson_b="A repair is not proof: test it afterwards.";break;
 case ADJUST:
  lesson_a="Capacity means how much can be handled.";
  lesson_b="Compare incoming flow with plant capacity.";break;
 case CALIBRATE:
  lesson_a="Calibration checks a gauge against a reference.";
  lesson_b="Now test again to check the result.";break;
 default:
  lesson_a=plant.verified?"Your checks passed. Tell the next team.":"Not all checks passed. Keep investigating.";
  lesson_b="A graph helps us compare measurements.";break;
 }
}
static void win_challenge(void)
{
 int a=challenge;
 challenge=-1;carrying=0;++challenges_won;
 complete_action(a);if(!plant.ended)show_lesson(a);
}
static void challenge_click(void)
{
 int i,target,r=level?9:15;
 if(challenge==INSPECT){
  if(revealed!=7){miss("Move the lens over all three bolts first.");return;}
  if(plant.condition<80 && near_point(inspect_x(1),inspect_y(),r)){win_challenge();return;}
  if(plant.condition>=80 && in_rect(112,164,96,18)){win_challenge();return;}
  miss("Which bolt is loose? If none, click ALL OK.");
 }else if(challenge==SAMPLE){
  if(!carrying){
   if(near_point(38,120,18)){carrying=1;strcpy(task_hint,"Follow the blue path. Click the jar to finish.");}
   else miss("First click the bottle on the left.");
  }else if(near_point(279,120,14)){win_challenge();}
  else strcpy(task_hint,"Keep carrying. Click the jar on the right.");
 }else if(challenge==REPAIR){
  if(!carrying){
   if(near_point(40,143,20)){carrying=1;strcpy(task_hint,"Fit the wrench to bolt 1, then 2, then 3.");}
   else miss("Pick up the wrench first.");
  }else {
   i=stage;
   if(near_point(90+i*70,i==1?83:111,r)){++stage;sound_effect(9+stage);if(stage==3)win_challenge();}
   else miss("Aim at the next numbered bolt. Try again.");
  }
 }else if(challenge==ADJUST||challenge==CALIBRATE){
  target=challenge==ADJUST?100:plant.flow;
  if(in_rect(54,112,213,30)){
   slider_value=(pointer_x-60)/2;if(slider_value<0)slider_value=0;if(slider_value>100)slider_value=100;
  }else if(in_rect(120,163,80,19)){
   if(abs(slider_value-target)<=(level?1:3))win_challenge();
   else miss("Compare the numbers. Move the slider again.");
  }
 }else if(challenge==VERIFY){
  if(stage<3){
   target=plant.flow;if(target>100)target=100;if(target<0)target=0;
   if(abs(pointer_x-(80+stage*80))<=(level?8:15) && abs(pointer_y-(172-target))<=(level?2:4)){++stage;sound_effect(9+stage);}
   else miss("Find the reading height above the next mark.");
  }else{
   i=plant.flow<=plant.capacity;
   if((i&&in_rect(28,181,120,18))||(!i&&in_rect(173,181,120,18)))win_challenge();
   else miss("Is the reading above or below the limit line?");
  }
 }
}
static void challenge_page(void)
{
 int i,x,y,r=level?9:15,target;char b[56];
 graphics_clear();
 if(challenge==INSPECT){
  graphics_text(10,29,"THE GREAT BOLT DETECTIVE",2);
  graphics_text(10,44,"Inspect each bolt. Loose, or ALL OK?",1);
  fill(45,78,230,53,1);fill(48,81,224,47,0);
  for(i=0;i<3;++i){
   x=80+i*80;y=103;
   if(revealed&(1<<i)){
    if(i==1 && plant.condition<80)y+=(int)(anim%3)-1;
    ring(x,y,11,2);graphics_line(x-7,y,x+7,y,1);
    if(i==1 && plant.condition<80){graphics_line(x-8,125,x,135,2);graphics_line(x,135,x+8,125,2);}
    else tick(x-6,139,3);
   }else graphics_text(x-2,y-3,"?",1);
  }
  actor_face(32,174,2,revealed==7?2:1);
  for(i=0;i<3;++i){
   graphics_box(235+i*24,155,16,25,1);
   if(revealed&(1<<i))tick(237+i*24,166,3);else graphics_text(240+i*24,162,"?",2);
  }
  graphics_text(66,192,revealed==7?"CLUES FIRST. QUACK'S HUNCH SECOND.":"QUACK IS ON THE CASE OF THE CLANK.",1);
  button(112,164,96,"ALL OK");
 }else if(challenge==SAMPLE){
  graphics_text(10,29,"SAMPLE SAFARI",2);
  graphics_text(10,44,"Click bottle. Stay on blue. Click jar.",1);
#ifdef PLANT_ICON2
  if(!gallery_current)
#endif
  {
  fill(14,60,291,104,3);
  fill(38-r,120-r,72+2*r,2*r+1,0);fill(110-r,80-r,2*r+1,40+2*r,0);
  fill(110-r,80-r,105+2*r,2*r+1,0);fill(215-r,80-r,2*r+1,40+2*r,0);
  fill(215-r,120-r,64+2*r,2*r+1,0);
  /* Dirt dancers stay outside the route; they are not moving hazards. */
  if(!platform_collecting())for(i=0;i<4;++i){
   x=57+i*59;river_pal(x,151,1,1);
   graphics_box(x+10,151+(motion?(int)(anim%2):0),6,9,2);
   graphics_pixel(x+12,155,1);graphics_pixel(x+14,158,1);
  }
  for(i=0;i<3;++i){
   x=110+i*52;graphics_line(x-3,80,x+3,80,1);
   graphics_line(x+3,80,x,77,1);graphics_line(x+3,80,x,83,1);
  }
  if(!carrying)action_icon(SAMPLE,38,120,1);
  graphics_box(268,108,23,27,1);graphics_text(265,140,"JAR",2);
  actor_face(29,183,0,carrying?1:0);
  }
  graphics_text(60,170,"BLUE = CLEAN. GREEN = EXTRA DIRT.",1);
  graphics_text(60,187,carrying?"OUTSMART THE CRUMB SMUGGLERS!":"RIBBIT NEEDS A CRUMB-FREE SAMPLE.",2);
 }else if(challenge==REPAIR){
  graphics_text(10,29,"WRENCH RHYTHM / 1-2-3",2);
  graphics_text(10,44,"Click wrench. Click bolts in order: 1 2 3.",1);
#ifdef PLANT_ICON2
  if(!gallery_current)
#endif
  {
  fill(66,63,192,80,1);fill(69,66,186,74,0);
  for(i=0;i<3;++i){x=90+i*70;y=i==1?83:111;ring(x,y,11,i<stage?3:2);sprintf(b,"%d",i+1);graphics_text(x-2,y-3,b,1);}
  if(!carrying)action_icon(REPAIR,40,143,2);
  actor_face(286,92,2,stage?2:1);
  for(i=0;i<3;++i){
   x=90+i*58;graphics_box(x,157,45,18,i<stage?3:1);
   if(i<stage){sprintf(b,"%d",i+1);graphics_text(x+18,161,b,2);}
   disk(x+9,178,3,1);disk(x+35,178,3,1);
   if(i<stage){
    graphics_line(x+7,178,x+11,178+(motion?(int)(anim%3)-1:0),0);
    graphics_line(x+33,178,x+37,178+(motion?(int)(anim%3)-1:0),0);
   }
   if(i<2)graphics_line(x+45,169,x+58,169,1);
   if(i<stage)learning_star(x+22,150);
  }
  }
  graphics_text(54,192,"BUILD THE BOLT TRAIN. NO NEED TO RUSH.",1);
 }else if(challenge==ADJUST||challenge==CALIBRATE){
  target=challenge==ADJUST?100:plant.flow;
  graphics_text(10,29,challenge==ADJUST?"TWO PUMPS, ONE BIG JOB":"GAUGE DETECTIVE",2);
  if(challenge==ADJUST){
   graphics_text(10,48,level?"Two pumps: 50 + 50. Set their total.":"Two pumps of 50 give 100. Set 100.",1);
   basin(25,66,43,34);basin(79,66,43,34);
  }else{
   sprintf(b,"Reference sample: %d. Set the same reading.",target);graphics_text(10,48,b,1);
   action_icon(SAMPLE,45,83,1);
  }
  sprintf(b,"%d",slider_value);graphics_text(190,84,b,2);
  graphics_line(60,125,260,125,1);
  for(i=0;i<=100;i+=20){x=60+i*2;graphics_line(x,121,x,131,1);sprintf(b,"%d",i);graphics_text(x-6,142,b,1);}
  fill(57+slider_value*2,117,7,17,2);button(120,163,80,"CHECK");
  actor_face(286,86,challenge==ADJUST?1:0,abs(slider_value-target)<=(level?1:3)?2:1);
  if(challenge==ADJUST){
   graphics_text(34,80,"50",2);graphics_text(88,80,"50",2);
   for(i=0;i<2;++i){disk(35+i*54,103,3,1);disk(58+i*54,103,3,1);}
   graphics_text(26,192,"TWO PUMPS FOR OXY'S BUBBLE PARADE!",1);
  }else{
   graphics_text(71,80,"REF",1);
   /* A prop retires when the reference and reading agree. */
   if(!platform_collecting()){
   x=abs(slider_value-target)<=(level?1:3)?231:198;
   y=98+(motion?(int)(anim%2):0);
   graphics_line(x-10,y-2,x,y+2,2);graphics_line(x,y+2,x+10,y-2,2);
   if(x==231)graphics_line(x,y+2,x,y+11,1);
   }
   graphics_text(26,192,"A MOUSTACHE IS NOT MEASUREMENT EVIDENCE.",1);
  }

 }else if(challenge==VERIFY){
  graphics_text(10,29,"FISHY FACTS / PLOT THE READINGS",2);
  sprintf(b,"Reading %d   Limit %d   Point %d/3",plant.flow,plant.capacity,stage<3?stage+1:3);graphics_text(10,45,b,1);
#ifdef PLANT_ICON2
  if(!gallery_current)
#endif
  {
  graphics_line(42,65,42,172,1);graphics_line(42,172,270,172,1);
  for(i=0;i<=100;i+=20){y=172-i;sprintf(b,"%d",i);graphics_text(17,y-3,b,1);graphics_line(42,y,270,y,3);}
  y=172-plant.capacity;graphics_line(42,y,270,y,2);
  for(i=0;i<3;++i){x=80+i*80;graphics_line(x,66,x,172,1);if(i<stage)disk(x,172-(plant.flow>100?100:plant.flow),3,2);else if(i==stage)graphics_text(x-2,60,"V",2);}
  actor_face(295,104,0,stage==3?2:1);
  graphics_line(287,127,303,132,2);graphics_line(303,127,287,132,2);
  }
  if(stage<3){
   for(i=0;i<3;++i){fish(74+i*80,184,i<stage?2:1);}
   graphics_text(42,196,"THREE FISH REPORTS. CHECK EVERY ONE.",1);
  }
  if(stage==3){button(28,181,120,"WITHIN LIMIT");button(173,181,120,"ABOVE LIMIT");}

 }
 /* Progress pips are evidence collected, not a timer or a score for speed. */
 target=challenge==INSPECT?((revealed&1)!=0)+((revealed&2)!=0)+((revealed&4)!=0):
  challenge==REPAIR||challenge==VERIFY?stage:carrying?1:0;
 if(challenge==INSPECT||challenge==REPAIR||challenge==VERIFY)
  for(i=0;i<3;++i){graphics_box(277+i*12,29,8,8,1);if(i<target)fill(279+i*12,31,4,4,3);}
 graphics_text(10,207,task_hint,2);
}
static void lesson_page(void)
{
 int i,kind,passed=lesson_action!=VERIFY || plant.verified;
 const char *payoff;
 graphics_clear();
 graphics_text(10,30,passed?"NICE WORK / WHAT DID WE LEARN?":"GOOD TEST / KEEP INVESTIGATING",2);
 kind=lesson_action==SAMPLE||lesson_action==CALIBRATE||lesson_action==VERIFY?0:lesson_action==ADJUST?1:2;
 if(lesson_action==INSPECT)payoff=plant.condition<80?"QUACK FOUND THE CLANK. CASE NOT CLOSED!":"QUACK CLEARED THE BOLTS. MORE CLUES NEXT.";
 else if(lesson_action==SAMPLE)payoff="CRUMB SMUGGLERS FOILED. SAMPLE DELIVERED.";
 else if(lesson_action==REPAIR)payoff="THE BOLT TRAIN IS READY FOR ITS TEST RUN.";
 else if(lesson_action==ADJUST)payoff="OXY'S PARADE HAS CAPACITY. NOW TEST IT.";
 else if(lesson_action==CALIBRATE)payoff="REFERENCE CHECKED. MOUSTACHE RETIRED.";
 else payoff=plant.verified?"FISH NEWS: CHECKED, NOT JUST GUESSED!":"FISH NEWS: THE EVIDENCE SAYS MORE WORK.";
 graphics_text(10,49,payoff,1);
#ifdef PLANT_ICON2
  if(!gallery_current)
#endif
  {
 actor(65,93,kind,passed?2:1);action_icon(lesson_action,166,96,passed?3:2);
 if(passed)tick(220,97,3);else action_icon(INSPECT,220,97,2);
 if(lesson_action==REPAIR){
  for(i=0;i<3;++i){graphics_box(140+i*45,119,35,14,3);disk(146+i*45,136,3,1);disk(168+i*45,136,3,1);}
 }else if(lesson_action==VERIFY){for(i=0;i<3;++i)fish(143+i*45,128,plant.verified?3:2);}
 else if(lesson_action==ADJUST){for(i=0;i<3;++i)river_pal(146+i*45,127,1,1);}
 else if(lesson_action==SAMPLE){action_icon(SAMPLE,209,127,1);graphics_box(187,114,44,26,3);}
 else if(lesson_action==CALIBRATE){graphics_line(199,123,209,128,2);graphics_line(209,128,219,123,2);graphics_line(209,128,209,140,1);}
 else{for(i=0;i<3;++i){graphics_box(143+i*43,117,25,22,1);tick(149+i*43,128,3);}}
 if(passed)for(i=0;i<3;++i)learning_star(142+i*53,69+(motion?(int)((anim+i)%3)*3:0));
  }
 graphics_text(10,151,lesson_a,1);graphics_text(10,166,lesson_b,1);
 button(109,187,102,"CONTINUE");
}
static void pointer_picture(void)
{
 int x=pointer_x,y=pointer_y;
 if(page==9&&carrying){action_icon(challenge==SAMPLE?SAMPLE:REPAIR,x,y,2);return;}
 graphics_line(x-1,y-1,x-1,y+12,0);graphics_line(x,y,x+9,y+9,0);
 graphics_line(x,y,x,y+10,1);graphics_line(x,y,x+7,y+7,1);
 graphics_line(x,y+10,x+3,y+7,1);graphics_line(x+3,y+7,x+7,y+7,1);
}

static void water_lesson(void)
{
 int i,x;
 graphics_clear();graphics_text(10,29,"ONE COMMON WASTEWATER TREATMENT PATH",2);
 for(i=0;i<4;++i){
  x=10+i*78;graphics_box(x,61,66,75,1);
  if(i==0){
   int j;for(j=0;j<5;++j)graphics_line(x+14+j*8,72,x+14+j*8,122,1);
   disk(x+18,97,4,2);disk(x+34,87,3,2);graphics_text(x+8,144,"SCREEN",1);
  }else if(i==1){
   graphics_line(x+6,81,x+59,81,3);
   for(x=x+8;x<137;x+=9)disk(x,122,2,2);
   graphics_text(94,144,"SETTLE",1);
  }else if(i==2){basin(x+5,67,56,62);graphics_text(x+22,144,"AIR",1);}
  else {graphics_text(x+22,92,"*",2);graphics_text(x+4,144,"DISINFECT",1);}
 }
 graphics_text(10,165,"Screens catch big bits. Solids settle.",1);
 graphics_text(10,179,"Air helps microbes break down waste.",1);
 graphics_text(10,193,"Disinfection reduces harmful germs.",1);
 graphics_text(10,207,"Treated wastewater is not drinking water.",2);
}
