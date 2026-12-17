# Deterministic integer model

| Field | Range / rule | Meaning |
|---|---|---|
| Tick |0..24|accepted action time only|
| Flow |48..86 in supplied scenarios|fictional load band|
| Capacity |65..100|set point, adjustment sets 100|
| Condition |45 or 90|mount defect / good state|
| Bias |-25 or 0|instrument hides overload until calibration|
| Quality |max(0,100-2*max(0,flow-capacity))|fictional output band|
| Board |flow+bias <= capacity|instrument indication only|
| Attention/crew/supplies |never negative|finite shift budgets|
| Incident |open until successful verification|independent of board colour|
| Revision |integer increments on process changes|stale note/evidence detection|

Initial values: Pump flow48 capacity72 condition45 bias0 supply4; Freshet
64/68/90/0/3; Instrument72/65/90/-25/3. Add seed modulo3 to flow.
The C public initialization takes unsigned seed modulo997; CLI restricts seed
to 0..996 for consistent parsing on 16-bit systems. Pascal uses fixed seed1.

Tick order: validate whole action and costs without mutation; deduct costs;
append action event; apply repair/adjust/calibration and invalidate verification;
for each tick increase freshet flow by5 if tick<=4, invalidate verification on
process change, compute quality/board, reopen unverified incident, append trend;
apply observation/escalation/deferral; evaluate verification after its two ticks;
record documentation or invalidate prior note after a material action; append
alarm transition if any; finish at tick24 or explicit finish.

Verification requires prior inspect and sample, no flow change during its two
ticks, mount>=80, quality>=80 and unbiased instrument. It is a fresh follow-up
observation, not reuse of old samples. A repaired state can remain unverified.
A note is current only if its revision matches the model and no subsequent
material action invalidated it. Handoff success does not close a deferred alarm.

C state has no pointers, I/O, allocation or real-time source. Scenario and action
metadata are static. Audit bounded at 64 events; overflow is counted (normal
24-tick play cannot fill it). Trends use a 24-entry ring. Arithmetic stays within
16-bit signed range for supplied states. Host `sizeof(Game)` is 1616 bytes;
that is not a guest measurement. Tests replay exact state including event order.
Displayed process schematic is illustrative: the six drawn stations do not each
have separate dynamics. Only the listed aggregate model is simulated.
