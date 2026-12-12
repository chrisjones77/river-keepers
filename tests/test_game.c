#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#define CHECK(x) do { checks++; if(!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(1); } } while(0)
static unsigned long checks;
static void act(Game *g,int a) { CHECK(game_action(g,a)); }
static void repair_route(Game *g)
{
 act(g,INSPECT);act(g,SAMPLE);
 if(g->scenario==PUMP) act(g,REPAIR);
 if(g->scenario==FRESHET || g->scenario==INSTRUMENT) act(g,ADJUST);
 if(g->scenario==INSTRUMENT) act(g,CALIBRATE);
 act(g,VERIFY);act(g,DOCUMENT);act(g,FINISH);
}
static void deferral(Game *g)
{
 act(g,INSPECT);act(g,ESCALATE);act(g,DEFER);act(g,DOCUMENT);act(g,FINISH);
}
static void bounds(const Game *g)
{
 CHECK(g->tick>=0 && g->tick<=SHIFT);
 CHECK(g->attention>=0 && g->supplies>=0 && g->crew>=0);
 CHECK(g->flow>=0 && g->flow<=100 && g->quality>=0 && g->quality<=100);
 CHECK(g->event_count<=MAX_EVENTS && g->trend_count<=MAX_TRENDS);
 if(g->verified) CHECK(!g->alarm);
 if(g->ended && handoff_ok(g) && !g->verified) CHECK(g->alarm && g->deferred && g->escalated);
}
int main(void)
{
 static Game g,h,before; int s,a,i,j; unsigned long random;
 for(s=0;s<3;++s) {
  game_init(&g,s,1); repair_route(&g); CHECK(handoff_ok(&g)); CHECK(g.verified); bounds(&g);
  game_init(&h,s,1);repair_route(&h);CHECK(memcmp(&g,&h,sizeof(g))==0);
  printf("fixture %d repair tick=%d attention=%d supplies=%d crew=%d events=%d verified=%d\n",
   s,g.tick,g.attention,g.supplies,g.crew,g.event_count,g.verified);
  game_init(&g,s,1);deferral(&g);CHECK(handoff_ok(&g));CHECK(!g.verified);CHECK(g.alarm);
  printf("fixture %d defer tick=%d attention=%d supplies=%d crew=%d events=%d verified=%d\n",
   s,g.tick,g.attention,g.supplies,g.crew,g.event_count,g.verified);
 }
 game_init(&g,PUMP,1);CHECK(g.board && g.alarm);
 act(&g,INSPECT);act(&g,REPAIR);act(&g,DOCUMENT);act(&g,FINISH);
 CHECK(g.changed && !g.verified && !handoff_ok(&g));
 game_init(&g,PUMP,1);g.supplies=0;deferral(&g);CHECK(handoff_ok(&g));
 game_init(&g,PUMP,1);act(&g,INSPECT);act(&g,SAMPLE);act(&g,VERIFY);CHECK(!g.verified);
 game_init(&g,FRESHET,1);act(&g,DOCUMENT);act(&g,WAIT);CHECK(!handoff_ok(&g));
 game_init(&g,PUMP,1);act(&g,INSPECT);act(&g,SAMPLE);act(&g,REPAIR);act(&g,VERIFY);
 CHECK(g.verified);act(&g,ADJUST);CHECK(!g.verified && g.alarm);
 game_init(&g,INSTRUMENT,1);act(&g,INSPECT);act(&g,SAMPLE);act(&g,ADJUST);act(&g,VERIFY);
 CHECK(!g.verified);act(&g,CALIBRATE);act(&g,VERIFY);CHECK(g.verified);
 game_init(&g,PUMP,1);act(&g,DOCUMENT);act(&g,INSPECT);CHECK(!g.documented);
 game_init(&g,PUMP,1);for(i=0;i<SHIFT;++i) act(&g,WAIT);
 CHECK(g.ended && g.trend_count==MAX_TRENDS);CHECK(trend_get(&g,0)->tick==1);
 CHECK(trend_get(&g,23)->tick==24);CHECK(trend_get(&g,24)==0);
 before=g; CHECK(!game_action(&g,INSPECT));CHECK(memcmp(&g,&before,sizeof(g))==0);
 /* Deterministic stress across all actions and both invalid ends of range. */
 random=7;
 for(s=0;s<3;++s) for(j=0;j<60;++j) {
  game_init(&g,s,(unsigned int)j);game_init(&h,s,(unsigned int)j);
  for(i=0;i<80;++i) {
   random=(random*1103515245UL+12345UL)&0x7fffffffUL;
   a=(int)(random%13UL)-1;before=g;
   if(!game_action(&g,a)) CHECK(memcmp(&g,&before,sizeof(g))==0);
   game_action(&h,a);CHECK(memcmp(&g,&h,sizeof(g))==0);bounds(&g);
  }
 }
 CHECK(sizeof(Game)<4096);
 printf("PASS %lu checks; Game=%lu bytes (target ABI)\n",checks,(unsigned long)sizeof(Game));
 return 0;
}
