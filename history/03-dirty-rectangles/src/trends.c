#include "game.h"
void trend_add(Game *g, int marker)
{
 Trend *t;
 t = &g->trends[g->trend_next];
 t->tick = g->tick; t->flow = g->flow; t->condition = g->condition;
 t->quality = g->quality; t->marker = marker;
 g->trend_next = (g->trend_next + 1) % MAX_TRENDS;
 if (g->trend_count < MAX_TRENDS) g->trend_count++;
}
const Trend *trend_get(const Game *g, int i)
{
 int first;
 if (i < 0 || i >= g->trend_count) return 0;
 first = (g->trend_next + MAX_TRENDS - g->trend_count) % MAX_TRENDS;
 return &g->trends[(first + i) % MAX_TRENDS];
}
