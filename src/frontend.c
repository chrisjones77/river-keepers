/* Shared game presentation and interaction; native services are adapters. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui.h"
#include "icon_graphics.h"
#include PLANT_PLATFORM_HEADER

static Game plant;
static unsigned int initial_seed = 1;
static int page = 0;
static int title_jam;
static const char action_keys[] = "wispckvedfh";
static char notice[80] = "";
static int notice_error;

static int parse_number(const char *s, int max)
{
 int n = 0, d;
 if (!*s) return -1;
 while (*s) {
  if (*s < '0' || *s > '9') return -1;
  d = *s++ - '0';
  if (d > max || n > (max-d)/10) return -1;
  n = n*10+d;
 }
 return n;
}

static void erase_rows(int top, int count)
{
 memset(graphics_pixels + top*80, 0, count*80);
}

static void line(int y, const char *s, int colour)
{
 graphics_text(10, y, s, colour);
}

static void frame(const char *title)
{
 graphics_clear();
 graphics_box(2, 2, 316, 236, 1);
 line(31, title, 2);
}

#include PLANT_SOUND_HEADER
#include "scene.h"
#include "challenges.h"
#include "title.h"

/* Scene introductions and challenge hints share the same caption lane. */
static void voice_scene(void)
{
 int id=-1;
 if(page==voice_seen_page && (page!=6 || station==voice_seen_station))return;
 voice_seen_page=page;voice_seen_station=station;
 voice_stop();voice_id=-1;voice_dirty=1;
 if(page==0)id=0;
 else if(page==6)id=1+station;
 else if(page==9 && challenge>=INSPECT && challenge<=VERIFY)id=5+challenge-INSPECT;
 else if(page==10)id=lesson_action==VERIFY?(plant.verified?16:17):11+lesson_action-INSPECT;
 if(id>=0)voice_request(id,1);
}

/* Only published observations and explicit actions influence the score. */
static void music_context(int *voice,int *mood)
{
 if(platform_music_context(voice,mood))return;
 *voice=(page==6||page==9||page==10)?station+1:(page==5||page==8?4:0);
 *mood=0;
 if(plant.ended){*mood=handoff_ok(&plant)?(plant.verified?3:4):5;return;}
 if(page==9){*mood=6;return;}
 if(plant.verified){*mood=3;return;}
 if(plant.escalated&&plant.deferred){*mood=4;return;}
 if(plant.changed){*mood=2;return;}
 if((plant.inspected&&plant.condition<80) ||
    (plant.sampled&&(plant.bias!=0||plant.flow>plant.capacity)))*mood=1;
}

static const char *yes_no(int value)
{
 return value ? "YES" : "NO";
}

static void help_page(void)
{
 graphics_clear();line(30,"RIVER KEEPERS / LEARN BY DOING",2);
 line(49,"1. Click a building, then a tool.",1);
 line(63,"2. Follow the picture challenge.",1);
 line(77,"3. Test your work and leave a note.",1);
 line(97,"4-5: wide targets. 6-8: smaller targets.",3);
 line(111,"Arrows move in tasks. Space clicks.",1);
 line(125,"ESC or right click returns to the map.",1);
 button(10,140,140,voice_enabled?"VOICES ON":"VOICES OFF");
 line(159,"A school game, not real plant controls.",2);

 line(171,"O voices / B all sound / no real wastewater",2);
 button(10,189,90,sound_enabled?"SOUND ON":"SOUND OFF");
 button(110,189,90,motion?"MOVE ON":"MOVE OFF");
 button(210,189,100,"WATER TOUR");
}

static void actions_page(void)
{
 int i;
 char b[64];
 frame("ACTION COSTS / INVENTED GAME BANDS");
 line(48, "KEY ACTION           TICKS ATT SUP CREW", 2);
 for (i = 0; i < ACTIONS; ++i) {
  sprintf(b, "%c   %-16s  %d    %d   %d   %d", action_keys[i],
   actions[i].name, actions[i].time, actions[i].attention,
   actions[i].supplies, actions[i].crew);
  line(62+i*12, b, 1);
 }
 line(196, "REJECTED ACTIONS COST NOTHING.", 3);
}

static void incident_page(void)
{
 char b[64];
 frame("INCIDENT / COMPETING EXPLANATIONS");
 line(49, scenario_get(plant.scenario)->causes, 1);
 sprintf(b, "INSPECTED %s   SAMPLED %s", yes_no(plant.inspected), yes_no(plant.sampled));
 line(70, b, 1);
 sprintf(b, "CHANGED %s   VERIFIED %s", yes_no(plant.changed), yes_no(plant.verified));
 line(86, b, 1);
 sprintf(b, "ESCALATED %s   DEFERRED %s", yes_no(plant.escalated), yes_no(plant.deferred));
 line(102, b, 1);
 if (plant.inspected) sprintf(b, "OBSERVED MOUNT %d / 100", plant.condition);
 else strcpy(b, "MOUNT UNKNOWN: INSPECT");
 line(125, b, 3);
 if (plant.sampled) sprintf(b, "SAMPLE REVISION %d   MODEL REVISION %d", plant.evidence_version, plant.version);
 else strcpy(b, "INDEPENDENT SAMPLE MISSING");
 line(141, b, 3);
 line(165, "NEXT INVESTIGATION STEP:", 2);
 line(181, handoff_next(&plant), 1);
}

static void audit_page(void)
{
 int i, start, y;
 char b[64];
 const Event *e;
 frame(plant.ended ? "SHIFT COMPLETE / HANDOFF" : "HANDOFF / RECENT AUDIT");
 line(49, handoff_outcome(&plant), handoff_ok(&plant) ? 3 : 2);
 line(64, handoff_next(&plant), 1);
 sprintf(b, "NOTE %s   VERIFIED %s   INCIDENT %s", yes_no(plant.documented),
  yes_no(plant.verified), plant.alarm ? "OPEN" : "CLOSED");
 line(81, b, 1);
 line(100, "TICK ACTION           EVENT RESULT", 2);
 start = plant.event_count > 5 ? plant.event_count-5 : 0;
 y = 115;
 for (i = start; i < plant.event_count; ++i) {
  e = &plant.events[i];
  sprintf(b, "%02d   %-16s %d     %d", e->tick,
   e->action < 0 ? "BRIEFING" : actions[e->action].name, e->kind, e->value);
  line(y, b, 1); y += 13;
 }
 line(183, "EVENT 1 ACTION 2 ALARM 3 END 4 VERIFY", 1);
 line(196, plant.ended ? "R REPLAY THIS SHIFT / N NEXT SCENARIO" : "H END SHIFT / D UPDATE HANDOFF NOTE", 3);
}

static void voice_caption(void)
{
#ifdef PLANT_SINGING
 if(platform_singing()){
  fill(10,19,300,7,0);graphics_text(10,19,singing_lines[singing_active-1],3);
 }else
#endif
 if(voice_id>=0){
  fill(10,19,300,7,0);
  graphics_text(10,19,voice_clips[voice_id].caption,3);
 }
}

static void render_full(void)
{
 int visual = page==2 || page==6 || (page==5 && plant.ended);
 char b[64];
 if (page == 0) title_page();
 else if (page == 1) help_page();
 else if (page == 3) incident_page();
 else if (page == 5) { if (plant.ended) reward_page(); else audit_page(); }
 else if (page == 6) work_page();
 else if (page == 7) actions_page();
 else if (page == 8) audit_page();
 else if (page == 9) challenge_page();
 else if (page == 10) lesson_page();
 else if (page == 12) water_lesson();
 else if (page == 2) map_page();
 else graphics_screen(&plant, page);
 if(page!=0){
 /* The preview trend caption occupies the guest status strip. */
 if (page == 4) erase_rows(200, 17);
 erase_rows(0,24);
 line(3, "RIVER KEEPERS", 1);
 sprintf(b,"%d/3  T%02d  A%02d S%d C%02d",plant.scenario+1,plant.tick,plant.attention,plant.supplies,plant.crew);
 graphics_text(159,3,b,2);
 graphics_line(3,17,316,17,1);
 if(visual) {
  if(page!=6)erase_rows(205,12);
  if(notice_error){erase_rows(205,12);line(207,notice,2);}
 }else if(page!=9 && page!=10 && page!=1 && page!=12){erase_rows(206,12);line(207,notice,2);}
 erase_rows(219,21);
 button(2,220,48,"MAP");button(54,220,48,"HELP");
 button(106,220,78,level?"GR 6-8":"GR 4-5");
 button(188,220,76,music_enabled?"TUNE ON":"TUNE OFF");button(268,220,50,"QUIT");
 }
 voice_caption();

#ifndef PLANT_RETAINED_RENDER
 if(page==0)title_pointer(1);
 else {title_ready=0;title_pointer_valid=0;title_grade=-1;}
 pointer_picture();
 platform_present();
#endif

 voice_update();
}

#ifdef PLANT_RETAINED_RENDER
#include "retained.h"
#else
static void render(void){render_full();}
#endif

static void complete_action(int a)
{
 if(!game_action(&plant,a))return;
#ifdef PLANT_ICON2
 if(station==3)crew_react(2,4);
#endif
 sound_action(a);
 if(a==DOCUMENT)voice_request(25,1);
 sprintf(notice,"%s: done",actions[a].name);
 if(plant.ended){if(handoff_ok(&plant))badges|=1U<<plant.scenario;page=5;}
}
static void request_action(int a)
{
 const char *why=game_reason(&plant,a);
 if(why){
#ifdef PLANT_ICON2
  if(station==3)crew_react(2,5);
#endif
  notice_error=1;
  if(a==REPAIR && (!plant.inspected||plant.condition>=80))why="Look first. Repair only a loose mount.";
  else if(a==CALIBRATE && (!plant.sampled||!plant.bias))why="Sample first. Match only a wrong gauge.";
  else if(a==VERIFY && (!plant.inspected||!plant.sampled))why="Look at the pump and take a sample first.";
  else if(a==DEFER && !plant.escalated)why="Call for help before leaving it for later.";
  strcpy(notice,why);sound_effect(2);if(station==3)voice_request(24,0);return;
 }
 if(a>=INSPECT && a<=VERIFY)begin_challenge(a);
 else complete_action(a);
}
/* Return a keyboard command for common controls; field clicks act directly. */
static int pointer_click(void)
{
 int i;
 if(page==0){
  if(in_rect(110,207,102,16)){page=2;sound_effect(0);}
  else if(in_rect(10,207,72,16))return '1';
  else if(in_rect(230,207,80,16))level=!level;
  else if(
#ifdef PLANT_ICON2
   title_segment?in_rect(140,65,140,138):
#endif
   in_rect(30,108,110,95)){title_jam=(title_jam+1)%4;voice_request(26,0);}
  return 0;
 }
 if(pointer_y>=220){
  if(pointer_x<52)return '2';
  if(pointer_x<104)return '1';
  if(pointer_x<186){
   if(challenge<0){level=!level;strcpy(notice,level?"Smaller targets / more independent maths":"Wider targets / extra hints");}
   return 0;
  }
  if(pointer_x<266)return 't';
  return 'q';
 }
 if(page==9){challenge_click();return 0;}
 if(page==10){if(in_rect(109,187,102,16))page=6;return 0;}
 if(page==1 && in_rect(10,140,140,16))return 'o';
 if(page==1 && pointer_y>=189 && pointer_y<205){
  if(pointer_x<100)return 'b';
  if(pointer_x<200)return 'm';
  return 'l';
 }
 if(page==2){
#ifdef PLANT_ICON2
  if(map_segment){
   i=art_map_target();if(i>=0){station=i;tool=0;page=6;sound_effect(1);}
  }else
#endif
  if(pointer_y>=48&&pointer_y<=139){
   for(i=0;i<4;++i)if(pointer_x>=12+i*76&&pointer_x<80+i*76){station=i;tool=0;page=6;sound_effect(1);break;}
  }
 }else if(page==6 && pointer_y>=171 && pointer_y<203){
  for(i=0;i<4;++i)if(pointer_x>=8+i*77&&pointer_x<80+i*77){tool=i;request_action(station_tools[station][tool]);break;}
 }else if(page==5 && plant.ended && pointer_y>=174&&pointer_y<198){
  if(pointer_x<135)return 'n';
  if(pointer_x<240)return 'r';
  return '5';
 }
 return 0;
}
static int read_pointer(void)
{
 int dx,dy,ox=pointer_x,oy=pointer_y;
 platform_ball(&dx,&dy);pointer_x+=dx;pointer_y+=dy;
 if(pointer_x<0)pointer_x=0;
  if(pointer_x>319)pointer_x=319;
 if(pointer_y<24)pointer_y=24;
  if(pointer_y>239)pointer_y=239;
 if(pointer_x!=ox||pointer_y!=oy){
#ifdef PLANT_ICON2
  if(page==2 && map_segment){
   int hover=art_map_target();
   if(hover>=0){station=hover;tool=0;}
  }
#endif
  if(challenge>=0)challenge_motion(ox,oy);
  return 1;
 }
 return 0;
}

int main(int argc, char **argv)
{
 int scenario = 0, n, c, a, ox, oy, redraw = 1;
 const char *key;
 if (argc > 3) { fputs("Usage: plant [scenario 0..2] [seed 0..996]\n", stderr); return 2; }
 if (argc > 1) {
  scenario = parse_number(argv[1], 2);
  if (scenario < 0) { fputs("Scenario must be 0..2\n", stderr); return 2; }
 }
 if (argc > 2) {
  n = parse_number(argv[2], 996);
  if (n < 0) { fputs("Seed must be 0..996\n", stderr); return 2; }
  initial_seed = (unsigned int)n;
 }
 game_init(&plant, scenario, initial_seed);
 if (platform_start() < 0) {
  fputs("Plant could not initialize the native graphics and task services.\n", stderr); return 1;
 }
 sound_start();
 voice_init();
 graphics_yield = music_update;
 sound_effect(0);
 gfx_palette(0, GFX_DARK_BLUE);
 gfx_palette(1, GFX_WHITE);
 gfx_palette(2, GFX_YELLOW);
 gfx_palette(3, GFX_GREEN);
 for (;;) {
  platform_update();
  if(platform_failed())break;
  if(platform_lost()){
   if(challenge>=0){miss("INPUT QUEUE FULL. TRY THE TOOL AGAIN.");challenge=-1;carrying=0;page=6;}
   redraw=1;
  }
  voice_scene();
  if(voice_dirty){redraw=1;voice_dirty=0;}
  music_update();
  if(page==0 && motion && (title_drawn_note!=music_notes_played ||
     title_drawn_pick!=title_pick_frame()))redraw=1;
#ifdef PLANT_RETAINED_RENDER
  if(render_animation_due())redraw=1;
#endif
  if(read_pointer()){
   redraw=1;
#ifdef PLANT_RETAINED_RENDER
   render_pointer_priority=1;
#endif
  }
  /* Drain queued input before an expensive software frame. Each arrow still
   * runs challenge_motion, so clean-path checking cannot be bypassed. */
  voice_update();
  c = gfx_key();
  voice_update();
  if (c < 0) {
   if(platform_pending())continue;
   if (redraw) { render(); redraw = 0; }
   if(!voice_busy)gfx_vsync();
#ifndef PLANT_RETAINED_RENDER
   if (motion && ++idle_frames >= (page==0?4:8)) {
    idle_frames = 0; anim = (anim+1)%120;
    if (page == 0 || page == 2 || page == 6 || page==9 || page==10 || (page == 5 && plant.ended)) redraw = 1;
   }
 #endif
   continue;
  }
  if(c==GFX_KEY_ACTION_R || c==GFX_KEY_BALL_R || c==27)c='2';
  if(c==GFX_KEY_ACTION_L || c==GFX_KEY_BALL_L){
   notice_error=0;c=pointer_click();redraw=1;
  if(!c)continue;
  }
  if(c=='2' || c=='1'){challenge=-1;carrying=0;}
  if(challenge>=0){
   ox=pointer_x;oy=pointer_y;
   if(c==GFX_KEY_LEFT)pointer_x-=4;
  if(c==GFX_KEY_RIGHT)pointer_x+=4;
   if(c==GFX_KEY_UP)pointer_y-=4;
  if(c==GFX_KEY_DOWN)pointer_y+=4;
   if(pointer_x<0)pointer_x=0;
  if(pointer_x>319)pointer_x=319;
   if(pointer_y<24)pointer_y=24;
  if(pointer_y>239)pointer_y=239;
   challenge_motion(ox,oy);
   if(c==' ' || c=='\r' || c=='\n')challenge_click();
   redraw=1;
   if(c!='q'&&c!='Q'&&c!='b'&&c!='t'&&c!='m'&&c!='o')continue;
  }
  if(page==10 && (c==' '||c=='\r'||c=='\n')){page=6;redraw=1;continue;}
  if (c == '\r' || c == '\n' || c == ' ') {
   if (page == 0) { page=2;redraw=1;sound_effect(0);continue; }
   if (page == 2) { page = 6; tool = 0; redraw = 1; sound_effect(1); continue; }
   if (page == 6) c = action_keys[station_tools[station][tool]];
   else continue;
  }
  if (c >= 'A' && c <= 'Z') c += 'a'-'A';
  if (c == 'q') break;
  if(page==0 && c=='j'){title_jam=(title_jam+1)%4;voice_request(26,0);redraw=1;continue;}
  redraw = 1; notice_error = 0;
  if (c == GFX_KEY_HELP || c == '?') c = '1';
  if (c >= '1' && c <= '6') { if(c=='5' && plant.ended && page==5) page=8; else page=c-'0'; continue; }
  if (c == 'a') { page = 7; continue; }
  if (c == 'l') { page = 12; continue; }
  if (c == 'b') {
   sound_enabled = !sound_enabled; music_pause();voice_stop();
   strcpy(notice, sound_enabled ? "SOUND ON / B TO MUTE" : "SOUND OFF / B TO ENABLE");
   if (sound_enabled) sound_effect(1);
   continue;
  }
  if (c == 'o') {voice_enabled=!voice_enabled;voice_stop();
   strcpy(notice,voice_enabled?"VOICES ON":"VOICES OFF / CAPTIONS ON");continue;}
  if (c == 't') {
   music_enabled = !music_enabled; music_pause();
   strcpy(notice, music_enabled ? (sound_enabled ? "STATION MUSIC ON / T MUSIC OFF" : "MUSIC ON / B TO UNMUTE") : "MUSIC OFF / ACTION SOUNDS STILL FOLLOW B");
   continue;
  }
  if (c == 'm') { motion = !motion; continue; }
  if (c == '[' || c == ']' || c == '\t' ||
      c == GFX_KEY_LEFT || c == GFX_KEY_RIGHT) {
   n = (c == '[' || c == GFX_KEY_LEFT) ? 3 : 1;
   if (page == 2) { station = (station+n)%4; tool = 0; }
   if (page == 6) tool = (tool+n)%4;
   if (page == 2 || page == 6) sound_effect(1);
   continue;
  }
  if (c == 'r' || c == 'n') {
   scenario = c == 'n' ? (plant.scenario+1)%3 : plant.scenario;
   game_init(&plant, scenario, initial_seed); page = 2; station = tool = 0;
   strcpy(notice, "NEW SHIFT. PRESS 1 FOR THE BRIEFING.");
   sound_effect(0);
   continue;
  }
  key = c > 0 && c < 128 ? strchr(action_keys, c) : 0;
  if (!key) { strcpy(notice, "UNKNOWN KEY. 1 HELP / A ACTION COSTS."); continue; }
  a = (int)(key-action_keys);
  request_action(a);
 }
 voice_stop();music_pause();
 platform_stop();
 /* A concise exit receipt also makes guest test runs independently checkable. */
 platform_receipt();
 printf("PLANT scenario=%d tick=%d attention=%d supply=%d crew=%d\n",
  plant.scenario, plant.tick, plant.attention, plant.supplies, plant.crew);
 printf("ended=%d verified=%d handoff=%d events=%d\n",
  plant.ended, plant.verified, handoff_ok(&plant), plant.event_count);
 puts(handoff_outcome(&plant));
 printf("UI badges=%u motion=%d station=%d\n", badges, motion, station);
 printf("SPEECH chip=%d enabled=%d clips=%u faults=%u bank=%d\n",voice_present,voice_enabled,voice_played,voice_faults,voice_fd>=0);
 printf("SPEECH gap_ms=%ld failed_mask=%lu\n",voice_max_gap,voice_failed_mask);
 printf("SOUND enabled=%d cues=%u\n", sound_enabled, sound_cues);
#ifdef PLANT_ICON2
 printf("PLAYERS lab=%u air=%u office=%u\n",player_seen[0],player_seen[1],player_seen[2]);
#endif
 printf("LEARNING grade=%s won=%u retries=%u pending=%d\n",level?"6-8":"4-5",challenges_won,challenge_misses,challenge);
 printf("SCORE voices=%u moods=%u transitions=%u\n",music_voices_seen,music_moods_seen,music_transitions);
 printf("TITLE frames=%lu\n",title_frames);
 printf("TIMING skipped=%lu max_late_ms=%ld\n",music_skipped,music_late_ms);
 printf("MUSIC enabled=%d notes=%lu\n", music_enabled, music_notes_played);
 return 0;
}
