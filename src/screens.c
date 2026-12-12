#include <stdio.h>
#include "ui.h"
static const char *yes(int n) { return n ? "YES" : "NO"; }
void screen_show(const Game *g, int screen)
{
 int i, start; const Trend *t; const Event *e;
 printf("\nWRBG FICTIONAL PLANT / %s\n", scenario_get(g->scenario)->name);
 printf("Tick %2d/24  Attention %2d  Supply %d  Crew %2d\n",
  g->tick, g->attention, g->supplies, g->crew);
 if (screen == 1) {
  puts("HELP: enter a key and Return. Looking costs no time.");
  puts("1 Help  2 Plant  3 Incident  4 Trends  5 Handoff  6 Unit");
  puts("a Actions   r Restart   n Next scenario   q Exit");
  puts("w Wait i Inspect s Sample p Repair c Capacity k Calibrate");
  puts("v Verify e Escalate d Document f Defer h End shift");
  puts("Time advances ONLY on accepted actions. No real plant controls.");
  puts("Observe, fix, sample, verify and document; or escalate,");
  puts("defer and document uncertainty. Green is not proof.");
 } else if (screen == 2) {
  puts("[INLET] --> [PUMP] --> [TREATMENT] --> [OUTLET]");
  printf("Flow %3d       Capacity %3d     Quality %3d\n",g->flow,g->capacity,g->quality);
  printf("Board: %s   Incident: %s\n",g->board ? "GREEN*" : "WARNING",g->alarm ? "OPEN !" : "VERIFIED");
  puts("* Board is an instrument indication. Investigate reports.");
  puts(scenario_get(g->scenario)->brief);
 } else if (screen == 3) {
  puts("INCIDENT / competing explanations:"); puts(scenario_get(g->scenario)->causes);
  printf("Inspected %s  Sampled %s  Escalated %s\n",yes(g->inspected),yes(g->sampled),yes(g->escalated));
  printf("Changed %s  Verified %s  Deferred %s\n",yes(g->changed),yes(g->verified),yes(g->deferred));
  if (g->inspected) printf("Observed mount condition: %d / 100\n",g->condition);
  if (g->sampled) printf("Independent sample taken at model revision %d\n",g->evidence_version);
  puts(handoff_next(g));
 } else if (screen == 4) {
  puts("TREND: tick  FLOW / CONDITION / QUALITY   *=action");
  start = g->trend_count > 12 ? g->trend_count - 12 : 0;
  for (i = start; i < g->trend_count; ++i) {
   t = trend_get(g,i);
   printf("%2d   %3d / %3d / %3d %c ",t->tick,t->flow,t->condition,t->quality,t->marker?'*':' ');
   { int j; for (j=0;j<t->flow/5;++j) putchar('#'); } putchar('\n');
  }
 } else if (screen == 5) {
  puts(handoff_outcome(g));
  printf("Documented %s  Repair/change %s  Verified %s\n",yes(g->documented),yes(g->changed),yes(g->verified));
  printf("Unresolved %s  Deferred %s  Escalated %s\n",yes(g->alarm),yes(g->deferred),yes(g->escalated));
  puts(handoff_next(g));
  puts("Recent audit: tick / action / event / result");
  start = g->event_count > 7 ? g->event_count-7 : 0;
  for (i=start;i<g->event_count;++i) {
   e = &g->events[i];
   printf("%2d %-16s %d %d\n",e->tick,e->action<0?"Briefing":actions[e->action].name,e->kind,e->value);
  }
  puts("Events: 1 action, 2 alarm, 3 shift end, 4 verification.");
 } else {
  puts("UNIT / all quantities are invented game bands.");
  printf("Indicated flow %d; treatment setting %d\n",g->flow+g->bias,g->capacity);
  if (g->inspected) printf("Observed mount condition %d\n",g->condition);
  else puts("Mount condition UNKNOWN: inspect.");
  if (g->sampled) printf("Instrument discrepancy %s\n",g->bias?"OBSERVED":"none observed");
  else puts("Independent evidence MISSING: sample.");
  puts("Action           ticks attention supply crew");
  for(i=0;i<ACTIONS;++i) printf("%-16s %d      %d        %d     %d\n",actions[i].name,
   actions[i].time,actions[i].attention,actions[i].supplies,actions[i].crew);
 }
 puts("1 Help 2 Plant 3 Incident 4 Trends 5 Handoff 6 Unit | a Actions q Exit");
}
