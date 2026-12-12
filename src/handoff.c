#include "game.h"
int handoff_ok(const Game *g)
{
 if (!g->documented || g->document_version != g->version) return 0;
 if (g->verified) return 1;
 return g->escalated && g->deferred && (g->inspected || g->sampled);
}
const char *handoff_outcome(const Game *g)
{
 if (!handoff_ok(g)) return "INCOMPLETE: evidence or handoff missing";
 if (g->verified) return "DEFENSIBLE: stable change verified";
 return "DEFENSIBLE DEFERRAL: unresolved, escalated";
}
const char *handoff_next(const Game *g)
{
 if (g->verified) return "Continue observations next shift.";
 if (!g->inspected) return "Inspect the reported discrepancy.";
 if (!g->sampled) return "Take an independent sample.";
 if (g->condition < 80) return "Repair mount or arrange support.";
 if (g->bias) return "Calibrate instrument; verify separately.";
 if (g->quality < 80) return "Address capacity; verify separately.";
 return "Verify stability; retain the open incident.";
}
