#include <string.h>
#include "game.h"
const Action actions[ACTIONS] = {
 {"Wait",1,0,0,0}, {"Inspect",1,1,0,1}, {"Sample",2,1,1,1},
 {"Repair mount",3,2,2,2}, {"Adjust capacity",2,2,0,1},
 {"Calibrate",2,2,1,1}, {"Verify",2,1,0,1},
 {"Escalate",1,1,0,0}, {"Document",1,1,0,0},
 {"Defer",1,0,0,0}, {"End shift",0,0,0,0}
};
const Scenario *scenario_get(int id)
{
 if (id == FRESHET) return &scenario_freshet;
 if (id == INSTRUMENT) return &scenario_instrument;
 return &scenario_pump;
}
void game_event(Game *g, int a, int kind, int value)
{
 Event *e;
 if (g->event_count == MAX_EVENTS) { g->event_dropped++; return; }
 e = &g->events[g->event_count++];
 e->tick = g->tick; e->action = a; e->kind = kind; e->value = value;
}
static void readings(Game *g)
{
 int overload;
 overload = g->flow - g->capacity;
 if (overload < 0) overload = 0;
 g->quality = 100 - overload * 2;
 if (g->quality < 0) g->quality = 0;
 g->board = g->flow + g->bias <= g->capacity;
}
void game_init(Game *g, int scenario, unsigned int seed)
{
 const Scenario *s;
 memset(g, 0, sizeof(*g));
 if (scenario < 0 || scenario > 2) scenario = 0;
 s = scenario_get(scenario);
 g->scenario = scenario; g->seed = seed % 997U;
 g->attention = 14; g->crew = 12; g->supplies = s->supplies;
 g->flow = s->flow + (int)(g->seed % 3U);
 g->capacity = s->capacity; g->condition = s->condition; g->bias = s->bias;
 g->alarm = 1; g->evidence_version = -1; g->document_version = -1;
 readings(g); game_event(g, -1, E_ALARM, 1); trend_add(g, 1);
}
const char *game_reason(const Game *g, int a)
{
 const Action *c;
 if (a < 0 || a >= ACTIONS) return "Unknown action";
 if (g->ended) return "Shift ended; restart to play";
 c = &actions[a];
 if (g->tick + c->time > SHIFT) return "Not enough shift time";
 if (g->attention < c->attention || g->supplies < c->supplies || g->crew < c->crew)
  return "Not enough resources";
 if (a == REPAIR && (!g->inspected || g->condition >= 80))
  return "Inspect first; repair needs an observed defect";
 if (a == CALIBRATE && (!g->sampled || g->bias == 0))
  return "Sample first; calibration needs a discrepancy";
 if (a == ADJUST && g->capacity >= 100) return "Capacity already at maximum";
 if (a == VERIFY && (!g->inspected || !g->sampled))
  return "Inspection and independent sample required";
 if (a == DEFER && !g->escalated) return "Escalate before deferring";
 return 0;
}
int game_action(Game *g, int a)
{
 const Action *c;
 int i, oldflow, stable, oldalarm;
 if (game_reason(g, a)) return 0;
 c = &actions[a]; oldalarm = g->alarm;
 g->attention -= c->attention; g->supplies -= c->supplies; g->crew -= c->crew;
 game_event(g, a, E_ACTION, 0);
 if (a == REPAIR) { g->condition = 90; g->changed = 1; g->version++; g->verified = 0; }
 if (a == ADJUST) { g->capacity = 100; g->changed = 1; g->version++; g->verified = 0; }
 if (a == CALIBRATE) { g->bias = 0; g->changed = 1; g->version++; g->verified = 0; }
 stable = 1;
 for (i = 0; i < c->time; ++i) {
  oldflow = g->flow; g->tick++;
  if (g->scenario == FRESHET && g->tick <= 4) g->flow += 5;
  if (oldflow != g->flow) { g->version++; g->verified = 0; stable = 0; }
  readings(g);
  if (!g->verified) g->alarm = 1;
  trend_add(g, i == 0 && a != WAIT);
 }
 if (a == INSPECT) g->inspected = 1;
 if (a == SAMPLE) { g->sampled = 1; g->evidence_version = g->version; }
 if (a == ESCALATE) g->escalated = 1;
 if (a == DEFER) g->deferred = 1;
 if (a == VERIFY) {
  g->verified = stable && g->condition >= 80 && g->quality >= 80 && g->bias == 0;
  /* Verification includes a fresh follow-up reading, not reuse of old samples. */
  g->evidence_version = g->version;
  g->alarm = !g->verified;
  game_event(g, a, E_VERIFY, g->verified);
 }
 if (a == DOCUMENT) { g->documented = 1; g->document_version = g->version; }
 /* Any material action after the handoff note makes it stale. */
 if (a != DOCUMENT && a != FINISH && a != WAIT) g->documented = 0;
 if (oldalarm != g->alarm) game_event(g, a, E_ALARM, g->alarm);
 if (a == FINISH || g->tick == SHIFT) {
  g->ended = 1; game_event(g, a, E_END, handoff_ok(g));
 }
 return 1;
}
