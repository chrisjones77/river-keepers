# Keyboard card and scenario guide

Host C controls: all keys need Return. Number keys 1 Help,2 Plant,3 Incident,4 Trend,5 Handoff,
6 Actions. Action keys: w wait,i inspect,s sample,p repair,c capacity,k calibrate,
v verify,e escalate,d document,f defer,h end. r restarts,n changes scenario,
q exits. Restart and next scenario discard the current in-memory shift.

Suggested seed1 routes (comma denotes a separate key+Return):

- Pump repair: i,s,p,v,d,h. Finish tick9; attention8 supply1 crew7.
- Freshet capacity: i,s,c,v,d,h. Finish tick8; attention8 supply2 crew8.
- Instrument: i,s,c,k,v,d,h. Finish tick10; attention6 supply1 crew7.
- Deferral in any scenario: i,e,f,d,h. Tick4; attention11 crew11;
  supplies unchanged. The incident stays OPEN, with a defensible deferral.

Try repairing then immediately documenting and ending: the repair changed the
condition, but the outcome remains incomplete. Inspect a green board's report.
Failed verification is an observation, not an automatic repair. Spend attention
carefully and write the handoff note after the last material action.

The guest Pascal edition uses the same keys and fixed seed 1. Its audit prints
action numbers 0..10. Enter one key on the blank line after the prompt and press
Return. Exit with q; Ctrl-D/redirected input is not qualified. Its audit and trend
format differs from the C edition; gameplay-rule equivalence is the intent.
