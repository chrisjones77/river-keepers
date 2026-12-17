# Screen designs and target budget

The portable raster renderer produces 320x240 at four simultaneous colours:
blue background, white structure/text, yellow warning/action, green trace/flow.
All labels use hand-drawn 5x7 uppercase glyphs at 6-pixel pitch (53 columns).
Title occupies y2..24; scenario y30; content y48..210; key strip y218..238.
Important states always have words/symbols, not colour alone.

Overview: two rows of three stations, with inlet screen bars, primary settling
lines, aeration bubbles, clarifier slopes, disinfection paths and an outlet
quality box. Six stations illustrate one aggregate model; they are not six
independent simulations. Flow, capacity and incident are model-derived.
Unit: inspected condition or unknown, sample state and action costs.
Trends: x is chronological tick at 11 pixels/entry; flow is connected green,
quality white dots; action tick marks yellow. Values are actual core samples.
Incident/handoff: observation, change, verification, deferral and note state.

The host text presentation is a separate80-column design suitable for the
ICON's640x240 monochrome console. No terminal escape sequences are assumed.
The actual F1..F5/F10 codes and graphics entry/exit need guest qualification;
current controls use1..6 and q plus Return. The guest Pascal screen uses the
installed interpreter's ordinary console, not the raster renderer.

`make preview` emits15 PPM HOST designs. They are not native screenshots.
Overview was visually inspected after revising the initially too-narrow font.
Guest capture at640x480 (doubled vertical lines) is required before accepting
native layout, clipping or palette. Direct framebuffer access is investigated
in `probes/graphics.c` but is not an integrated or qualified graphics adapter.
