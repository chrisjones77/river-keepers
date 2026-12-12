"""Render original two-beat phrases for the ICON2 DAC (8 kHz, signed words)."""
import math
import struct

RATE = 8000
TAU = math.tau
# Open-G tuning, forward roll with the high drone answering on the offbeat.
CHORDS = [
    (98, (392, 494, 587, 784), (0, 1, 2, 3, 1, 2, 0, 3)),
    (131, (392, 523, 659, 784), (1, 2, 3, 0, 2, 1, 3, 2)),
    (147, (370, 440, 587, 740), (2, 0, 1, 3, 2, 1, 0, 2)),
]


def string(t, hz, decay, harmonics):
    return min(1, 650*t) * sum(
        amp * math.sin(TAU * hz * n * t) * math.exp(-decay*(1+.24*n)*t)
        for n, amp in enumerate(harmonics, 1)
    )


def reed(t, rising):
    """A nasal double call made from a buzzing reed and two moving formants."""
    onset = .32 if rising else .24
    t -= onset if t >= onset else 0
    length = .23 if rising else .19
    if t >= length:
        return 0
    u = t / length
    base, sweep = (238, 88) if rising else (300, -118)
    phase = TAU * (base*t + .5*sweep*t*u)
    f = base+sweep*u
    return math.sin(math.pi*u)**.65 * sum(
        math.sin(n*phase) * (.22/n + .55*math.exp(-((n*f-(920-230*u))/290)**2)
                             + .21*math.exp(-((n*f-1950)/385)**2))
        for n in range(1, 11)
    )


def phrase(index):
    root, notes, roll = CHORDS[index if index < 3 else 0]
    pcm = bytearray()
    for i in range(RATE):
        t = i/RATE
        beat = int(t*8)
        pick = t-beat/8
        bass = string(t, root, 1.8, (1,.52,.23))
        lead = string(pick, notes[roll[beat]], 13, (.8,.48,.25,.18))
        chop = 0
        if t >= .5:
            # Two slightly detuned courses per chord tone and a quick left-hand choke.
            chop = sum(string(t-.5, hz*detune, 34, (1,.38,.16))
                       for hz in notes[:3] for detune in (.997,1.003))
        band = .26*bass + .17*lead + .075*chop
        call = reed(t, index in (4,6)) if index >= 3 else 0
        mix = band if index < 3 else (.46*band if index < 5 else 0) + .38*call
        fade = min(1, (1-t)*300)
        pcm.extend(struct.pack('<h', round(24000*max(-1,min(1,mix))*fade)))
    return pcm


def write_bank(path):
    with path.open('wb') as out:
        for index in range(7):
            out.write(phrase(index))
