#ifndef WRBG_GAME_H
#define WRBG_GAME_H
#define VERSION "0.1.0"
#define MAX_EVENTS 64
#define MAX_TRENDS 24
#define SHIFT 24
#define PUMP 0
#define FRESHET 1
#define INSTRUMENT 2
#define WAIT 0
#define INSPECT 1
#define SAMPLE 2
#define REPAIR 3
#define ADJUST 4
#define CALIBRATE 5
#define VERIFY 6
#define ESCALATE 7
#define DOCUMENT 8
#define DEFER 9
#define FINISH 10
#define ACTIONS 11
#define E_ACTION 1
#define E_ALARM 2
#define E_END 3
#define E_VERIFY 4
/* No floating point, allocation, wall clock, I/O, or platform API in core. */
typedef struct { int tick, action, kind, value; } Event;
typedef struct { int tick, flow, condition, quality, marker; } Trend;
typedef struct {
 const char *name, *brief, *causes;
 int flow, capacity, condition, bias, supplies;
} Scenario;
typedef struct {
 int scenario, tick, attention, supplies, crew;
 int flow, capacity, condition, bias, quality, board;
 int inspected, sampled, changed, verified, escalated, documented, deferred;
 int alarm, ended, version, evidence_version, document_version;
 unsigned int seed;
 int event_count, event_dropped, trend_count, trend_next;
 Event events[MAX_EVENTS]; Trend trends[MAX_TRENDS];
} Game;
typedef struct { const char *name; int time, attention, supplies, crew; } Action;
extern const Scenario scenario_pump, scenario_freshet, scenario_instrument;
extern const Action actions[ACTIONS];
const Scenario *scenario_get(int id);
void game_init(Game *g, int scenario, unsigned int seed);
int game_action(Game *g, int action);
const char *game_reason(const Game *g, int action);
void game_event(Game *g, int action, int kind, int value);
void trend_add(Game *g, int marker);
const Trend *trend_get(const Game *g, int index);
int handoff_ok(const Game *g);
const char *handoff_outcome(const Game *g);
const char *handoff_next(const Game *g);
#endif
