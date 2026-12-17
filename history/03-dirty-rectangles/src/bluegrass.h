/* Clarifier Breakdown -- original monophonic G-major roll, 16 bars.
 * Eight eighth-notes per bar, G/C/D changes, alternating bass and high drone.
 * Integer 242 ms eighth-notes give approximately 124 BPM. */
#define MUSIC_STEP_MS 242
#define MUSIC_GATE_MS 165
static const unsigned short bluegrass_notes[] = {
 196,392,494,784,294,392,587,784,
 196,494,587,784,294,494,392,294,
 196,392,494,784,294,587,494,392,
 196,294,392,494,587,494,392,294,
 131,392,523,784,196,330,523,784,
 131,330,392,523,659,523,392,330,
 196,392,494,784,294,392,587,784,
 196,494,587,784,587,494,392,294,
 147,370,440,740,220,370,587,740,
 147,440,587,740,659,587,440,370,
 196,392,494,784,294,494,587,784,
 196,294,392,494,587,659,784,0,
 131,330,523,784,196,392,659,784,
 147,370,440,740,220,440,587,740,
 196,392,494,784,294,587,494,392,
 147,294,370,440,196,392,784,0
};
#define MUSIC_LENGTH (sizeof(bluegrass_notes)/sizeof(bluegrass_notes[0]))
