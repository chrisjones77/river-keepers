#!/bin/sh
# Exercise the actual frontend command loop with a host graphics/input stub.
# This tests navigation/actions, not the ELKS ABI or hardware drawing.
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d "${TMPDIR:-/tmp}/plant-elks-ui.XXXXXX")
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
cat > "$tmp/icon-gfx.h" <<'HEADER'
#include <stdlib.h>
#define GFX_LO 1
#define GFX_DOUBLE 2
#define GFX_DARK_BLUE 4
#define GFX_WHITE 15
#define GFX_YELLOW 11
#define GFX_GREEN 10
#define GFX_KEY_UP 0x101
#define GFX_KEY_DOWN 0x102
#define GFX_KEY_LEFT 0x104
#define GFX_KEY_RIGHT 0x103
#define GFX_KEY_ACTION_L 0x111
#define GFX_KEY_ACTION_R 0x112
#define GFX_KEY_BALL_L 0x113
#define GFX_KEY_BALL_R 0x114
#define GFX_KEY_HELP 0x110
static unsigned char stub_pixels[19200];
static unsigned char *gfx_fb = stub_pixels;
static int gfx_init(int m) { (void)m; return 0; }
static void gfx_exit(void) {}
static void gfx_palette(int a,int b) { (void)a; (void)b; }
static void gfx_flip(void) {}
static void gfx_vsync(void) {}
static void gfx_ball(int *x,int *y) { *x=0;*y=0; }
static int gfx_key(void) {
 static const char *keys;
 if (!keys) keys = getenv("PLANT_KEYS");
 if (keys && *keys == '~') { ++keys; return -1; }
 return keys && *keys ? (unsigned char)*keys++ : 'q';
}
HEADER
cat > "$tmp/icon-sound.h" <<'HEADER'
static unsigned stub_tones,stub_hz;
static long stub_clock;
#define MUSIC_NOW() stub_clock
static void tone(unsigned hz) { stub_hz=hz; ++stub_tones; }
static void sound_open(void) {}
static void nosound(void) { stub_hz=0; }
static void beep(unsigned hz,unsigned ms) {
 if (hz<100 || hz>1000 || ms>150) abort();
 ++stub_tones;
}
HEADER
${CC:-cc} -std=c89 -pedantic -Wall -Wextra -Werror -O2 \
 -I"$tmp" -Isrc src/elks_main.c src/icon_graphics.c \
 src/game.c src/handoff.c src/trends.c src/scenario_pump.c \
 src/scenario_freshet.c src/scenario_instrument.c -o "$tmp/plant"
PLANT_KEYS='ispvdhq' "$tmp/plant" > "$tmp/result"
grep -F 'tick=0 attention=14' "$tmp/result" >/dev/null
grep -F 'pending=1' "$tmp/result" >/dev/null
PLANT_KEYS='b]bq' "$tmp/plant" > "$tmp/result"
grep -F 'SOUND enabled=1 cues=2' "$tmp/result" >/dev/null
if "$tmp/plant" 3 > /dev/null 2>&1; then exit 1; fi
if "$tmp/plant" 0 997 > /dev/null 2>&1; then exit 1; fi
cat > "$tmp/music.c" <<HEADER
#include <assert.h>
#define main plant_main
#include "$PWD/src/elks_main.c"
#undef main
int main(void) {
 unsigned long count;
 int v,m,i,j;
 unsigned char saved_title[19200];
 Game before_animation;
 music_update(); assert(stub_hz==392 && music_notes_played==1);
 stub_clock=22;music_update();assert(stub_hz==196);
 stub_clock=165; music_update(); assert(stub_hz==0);
 stub_clock=242; music_update(); assert(stub_hz==784);
 sound_effect(3); assert(music_step==-1 && stub_hz==0);
 music_update(); assert(stub_hz==988);
 music_enabled=0; music_pause(); count=music_notes_played;
 stub_clock+=1000; music_update(); assert(stub_hz==0 && count==music_notes_played);
 music_enabled=1; sound_enabled=0; music_update(); assert(count==music_notes_played);
 sound_enabled=1; stub_clock=999950; music_update();
 stub_clock=200; music_update(); assert(stub_hz==588);
 stub_clock+=242L*128; music_update(); assert(stub_hz==588);
 music_pause(); assert(stub_hz==0);
 page=6;station=0;plant.condition=20;plant.bias=9;
 music_context(&v,&m);assert(v==1 && m==0);
 plant.inspected=1;music_context(&v,&m);assert(m==1);
 plant.changed=1;music_context(&v,&m);assert(m==2);
 plant.verified=1;music_context(&v,&m);assert(m==3);
 plant.verified=0;plant.changed=0;plant.escalated=1;plant.deferred=1;
 music_context(&v,&m);assert(m==4);
 page=9;music_context(&v,&m);assert(m==6);
 plant.ended=1;plant.escalated=0;music_context(&v,&m);assert(m==5);
 plant.ended=0;plant.inspected=0;plant.deferred=0;page=6;
 for(i=0;i<4;++i){station=i;music_context(&v,&m);assert(v==i+1 && m==0);}
 for(i=0;i<5;++i)for(j=0;j<7;++j){
  assert(score_step_ms(i,j)>=200);
  assert(score_note(i,j,7)<=1000);
 }
 music_voice=0;music_mood=0;music_step=6;music_started=stub_clock;
 station=2;stub_clock+=music_interval;music_update();assert(music_voice==0);
 stub_clock+=music_interval;music_update();assert(music_voice==3);
 page=0;motion=1;music_enabled=1;sound_enabled=1;music_sounding=1;
 music_started=1000;stub_clock=1000;assert(title_pick_frame()==0);
 stub_clock=1055;assert(title_pick_frame()==1);
 stub_clock=1110;assert(title_pick_frame()==2);
 stub_clock=1165;assert(title_pick_frame()==3);
 stub_clock=1000;music_enabled=0;assert(title_pick_frame()==3);
 music_enabled=1;motion=0;assert(title_pick_frame()==3);
 motion=1;music_sounding=0;assert(title_pick_frame()==3);
 title_page();assert(title_ready && title_frames==1);
 music_enabled=0;motion=0;pointer_x=160;pointer_y=120;
 render();memcpy(saved_title,graphics_pixels,sizeof(saved_title));
 pointer_x=275;pointer_y=190;render();
 pointer_x=160;pointer_y=120;render();
 assert(memcmp(saved_title,graphics_pixels,sizeof(saved_title))==0);
 for(i=0;i<6;++i)assert(title_regions[i][0]+title_regions[i][2]<=320);
 motion=1;anim=0;music_title_act=0;render();
 memcpy(saved_title,graphics_pixels,sizeof(saved_title));
 for(i=1;i<4;++i){music_title_act=i;render();}
 music_title_act=0;render();assert(memcmp(saved_title,graphics_pixels,sizeof(saved_title))==0);
 title_jam=0;page=0;pointer_x=80;pointer_y=170;pointer_click();assert(title_jam==1);
 for(i=0;i<4;++i){title_jam=i;assert(title_arrange(392,0)>0);assert(music_title_act==i);}
 page=6;music_title_act=2;title_jam=0;
 assert(score_note(1,0,0)==98);


 before_animation=plant;page=6;motion=1;
 for(i=0;i<4;++i){station=i;for(j=0;j<4;++j){anim=j;render();}}
 assert(memcmp(&before_animation,&plant,sizeof(plant))==0);
 motion=0;render();memcpy(saved_title,graphics_pixels,sizeof(saved_title));
 stub_clock+=1000;render();assert(memcmp(saved_title,graphics_pixels,sizeof(saved_title))==0);
 page=10;lesson_action=VERIFY;lesson_a="A TEST FOUND MORE WORK";lesson_b="KEEP INVESTIGATING";
 plant.verified=0;render();memcpy(saved_title,graphics_pixels,sizeof(saved_title));
 plant.verified=1;render();assert(memcmp(saved_title,graphics_pixels,sizeof(saved_title))!=0);
 puts("Music, note-driven picking, station animation state isolation, reduced motion and distinct verification lessons passed.");
 return 0;
}
HEADER
${CC:-cc} -std=c89 -pedantic -Wall -Wextra -Werror -O2 -I"$tmp" -Isrc \
 "$tmp/music.c" src/icon_graphics.c src/game.c src/handoff.c src/trends.c \
 src/scenario_pump.c src/scenario_freshet.c src/scenario_instrument.c -o "$tmp/music"
"$tmp/music"

cat > "$tmp/challenges.c" <<HEADER
#include <assert.h>
#define main plant_main
#include "$PWD/src/elks_main.c"
#undef main
static void move_to(int x,int y) {
 int ox=pointer_x,oy=pointer_y;
 pointer_x=x;pointer_y=y;
 if(challenge>=0)challenge_motion(ox,oy);
}
static void click_at(int x,int y) {move_to(x,y);pointer_click();}
static void solve(int action) {
 int i;
 if(action==INSPECT){
  for(i=0;i<3;++i)move_to(80+i*80,103);
  if(plant.condition<80)click_at(160,103);else click_at(150,170);
 }else if(action==SAMPLE){
  click_at(38,120);move_to(110,120);move_to(110,80);
  move_to(215,80);move_to(215,120);click_at(279,120);
 }else if(action==REPAIR){
  click_at(40,143);click_at(90,111);click_at(160,83);click_at(230,111);
 }else if(action==ADJUST||action==CALIBRATE){
  click_at(60+2*(action==ADJUST?100:plant.flow),125);click_at(150,171);
 }else if(action==VERIFY){
  for(i=0;i<3;++i)click_at(80+i*80,172-plant.flow);
  click_at(plant.flow<=plant.capacity?70:220,189);
 }
 assert(challenge==-1);assert(page==10);click_at(150,195);assert(page==6);
}
int main(void){
 int n,l,before;
 sound_enabled=0;music_enabled=0;
 for(l=0;l<2;++l)for(n=0;n<3;++n){
  level=l;page=2;challenge=-1;game_init(&plant,n,1);
  click_at(44,90);assert(page==6 && station==0);
  click_at(42,185);assert(challenge==INSPECT);before=plant.tick;
  click_at(160,103);assert(challenge==INSPECT && plant.tick==before);
  solve(INSPECT);
  page=2;click_at(120,90);click_at(42,185);assert(challenge==SAMPLE);
  click_at(38,120);move_to(279,120);assert(!carrying && !plant.sampled);
  solve(SAMPLE);
  if(n==0){request_action(REPAIR);solve(REPAIR);}
  else {request_action(ADJUST);solve(ADJUST);}
  if(n==2){request_action(CALIBRATE);solve(CALIBRATE);}
  request_action(VERIFY);solve(VERIFY);assert(plant.verified);
  request_action(DOCUMENT);request_action(FINISH);assert(handoff_ok(&plant));
 }
 game_init(&plant,0,1);page=2;challenge=-1;
 request_action(REPAIR);assert(challenge==-1 && plant.tick==0);
 request_action(SAMPLE);click_at(38,120);move_to(180,120);
 assert(plant.supplies==4 && plant.tick==0 && !carrying);
 pointer_x=20;pointer_y=228;assert(pointer_click()=='2');
 challenge=-1;carrying=0;page=2;click_at(314,190);assert(page==2);
 game_init(&plant,0,1);request_action(INSPECT);solve(INSPECT);
 request_action(SAMPLE);solve(SAMPLE);request_action(VERIFY);solve(VERIFY);
 assert(!plant.verified);assert(lesson_action==VERIFY);
 puts("Both grade modes: real challenge gates, wrong answers, clean path, retries, learning and three missions passed.");
 return 0;
}
HEADER
${CC:-cc} -std=c89 -pedantic -Wall -Wextra -Werror -O2 -I"$tmp" -Isrc \
 "$tmp/challenges.c" src/icon_graphics.c src/game.c src/handoff.c src/trends.c \
 src/scenario_pump.c src/scenario_freshet.c src/scenario_instrument.c -o "$tmp/challenges"
"$tmp/challenges"

cat > "$tmp/voice.c" <<HEADER
#include <assert.h>
static unsigned char chip_status=0x60;
static unsigned chip_writes;
#define VOICE_STATUS() chip_status
#define VOICE_WRITE(v) ((void)(v),++chip_writes)
#define main plant_main
#include "$PWD/src/elks_main.c"
#undef main
int main(void) {
 unsigned before;
 voice_init();assert(voice_present);
 voice_fd=open("assets/voices/plant.vox",O_RDONLY);assert(voice_fd>=0);
 voice_request(5,1);assert(voice_busy && voice_pos==0);
 voice_update();assert(chip_writes==17 && voice_pos==16);
 chip_status=0x80;before=chip_writes;voice_update();assert(chip_writes==before);
 before=stub_tones;sound_effect(2);assert(stub_tones==before);
 before=chip_writes;
 chip_status=0xc0;voice_update();assert(chip_writes==before+8);
 before=chip_writes;voice_request(6,1);voice_update();
 assert(voice_id==6 && voice_pos==0 && chip_writes==before);
 chip_status=0x60;voice_update();assert(chip_writes==before+17);
 chip_status=0xc0;sound_enabled=0;voice_update();assert(!voice_busy);
 before=chip_writes;voice_update();assert(chip_writes==before);
 sound_enabled=1;voice_enabled=0;voice_request(7,1);assert(!voice_busy && voice_id==7);
 voice_enabled=1;voice_present=0;voice_request(8,1);assert(!voice_busy && voice_id==8);
 assert(chip_writes==before);
 voice_present=1;chip_status=0x60;voice_request(9,1);voice_update();
 chip_status=0xc0;stub_clock=7000;voice_update();assert(!voice_busy && voice_faults==1);
 voice_request(18,0);before=voice_id;voice_request(19,0);assert(voice_id==(int)before);
 voice_stop();close(voice_fd);
 puts("Speech FIFO bounds, replacement, mute, absent hardware, timeout and retry cooldown passed.");
 return 0;
}
HEADER
${CC:-cc} -std=c89 -pedantic -Wall -Wextra -Werror -O2 -I"$tmp" -Isrc \
 "$tmp/voice.c" src/icon_graphics.c src/game.c src/handoff.c src/trends.c \
 src/scenario_pump.c src/scenario_freshet.c src/scenario_instrument.c -o "$tmp/voice"
"$tmp/voice"
