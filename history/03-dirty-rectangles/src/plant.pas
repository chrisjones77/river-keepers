program plant(input, output);
{ Original fictional game. Standard Pascal guest implementation.
  Integer rules mirror game.c, fixed scenario seed 1. No real plant I/O. }
const shift = 24;
var scenario, tick, attention, supplies, crew: integer;
    flow, capacity, condition, bias, quality, revision: integer;
    docrev, evidrev, logcount, trendcount: integer;
    inspected, sampled, changed, verified, escalated: boolean;
    documented, deferred, alarm, ended, board, quit: boolean;
    cmd: char;
    tc, ac, sc, cc: array[0..10] of integer;
    lt, la: array[1..64] of integer;
    tf, tq, tm: array[1..24] of integer;

procedure readings;
var over: integer;
begin
 over := flow-capacity; if over<0 then over:=0;
 quality:=100-over*2; if quality<0 then quality:=0;
 board:=flow+bias<=capacity
end;

function defensible: boolean;
begin
 defensible:=documented and (docrev=revision) and
 (verified or (escalated and deferred and (inspected or sampled)))
end;

procedure init;
begin
 tick:=0; attention:=14; crew:=12; supplies:=3;
 flow:=49; capacity:=72; condition:=45; bias:=0;
 if scenario=0 then supplies:=4;
 if scenario=1 then begin flow:=65; capacity:=68; condition:=90 end;
 if scenario=2 then begin flow:=73; capacity:=65; condition:=90; bias:=-25 end;
 inspected:=false; sampled:=false; changed:=false; verified:=false;
 escalated:=false; documented:=false; deferred:=false; ended:=false;
 alarm:=true; revision:=0; docrev:=-1; evidrev:=-1;
 logcount:=0; trendcount:=0; readings
end;

procedure title;
begin
 writeln; writeln('WRBG FICTIONAL PLANT - NOT OPERATOR TRAINING');
 case scenario of
  0: writeln('PUMP ROOM HUM: green board, new hum reported.');
  1: writeln('FRESHET WATCH: inflow rising, capacity limited.');
  2: writeln('BLUE BOARD BLUES: normal board, sample overdue.')
 end;
 writeln('Tick ',tick:2,'/24  Attention ',attention:2,
         ' Supply ',supplies:1,' Crew ',crew:2)
end;

procedure overview;
begin
 title;
 writeln('[INLET] --> [PUMP] --> [TREATMENT] --> [OUTLET]');
 writeln('Flow ',flow:3,' Capacity ',capacity:3,' Quality ',quality:3);
 if board then writeln('BOARD GREEN*') else writeln('BOARD WARNING !');
 if alarm then writeln('INCIDENT OPEN !') else writeln('INCIDENT VERIFIED');
 writeln('* Instrument indication is not proof.');
 writeln('1 Help 2 Plant 3 Incident 4 Trends 5 Handoff 6 Actions');
 writeln('w i s p c k v e d f h Actions; r Restart n Next q Exit')
end;

procedure incident;
begin
 title;
 writeln('Possible causes: process / instrument / missing evidence');
 if inspected then writeln('Inspected mount condition: ',condition:3)
 else writeln('Mount condition UNKNOWN: inspect.');
 if sampled then begin
  writeln('Sample taken; evidence revision ',evidrev:2);
  if bias<>0 then writeln('Instrument discrepancy OBSERVED')
 end else writeln('Independent sample MISSING');
 if changed then writeln('Condition CHANGED');
 if verified then writeln('Stability VERIFIED') else writeln('Stability UNVERIFIED');
 if escalated then writeln('ESCALATED');
 if deferred then writeln('DEFERRED: next shift must follow up')
end;

procedure handoff;
var i, first: integer;
begin
 incident;
 if defensible then begin
  if verified then writeln('DEFENSIBLE: stable change verified')
  else writeln('DEFENSIBLE DEFERRAL: unresolved, escalated')
 end else writeln('INCOMPLETE: evidence or handoff missing');
 if not documented then writeln('HANDOFF NOTE MISSING OR STALE');
 if not verified then writeln('NEXT: investigate or repair, then verify.');
 writeln('Recent action log: tick / action number');
 first:=logcount-4; if first<1 then first:=1;
 for i:=first to logcount do writeln(lt[i]:2,' / ',la[i]:2)
end;

procedure trends;
var i, first: integer;
begin
 title; writeln('TREND: tick / flow / quality / action');
 first:=trendcount-9; if first<1 then first:=1;
 for i:=first to trendcount do writeln(i:2,' / ',tf[i]:3,' / ',tq[i]:3,' / ',tm[i]:2)
end;

procedure help;
begin
 writeln('KEYS w Wait i Inspect s Sample p Repair c Capacity');
 writeln('k Calibrate v Verify e Escalate d Document f Defer h End');
 writeln('Action number      ticks attention supply crew');
 writeln('0 Wait               1       0       0     0');
 writeln('1 Inspect            1       1       0     1');
 writeln('2 Sample             2       1       1     1');
 writeln('3 Repair mount       3       2       2     2');
 writeln('4 Capacity           2       2       0     1');
 writeln('5 Calibrate          2       2       1     1');
 writeln('6 Verify             2       1       0     1');
 writeln('7 Escalate           1       1       0     0');
 writeln('8 Document           1       1       0     0');
 writeln('9 Defer              1       0       0     0');
 writeln('10 End shift         0       0       0     0');
 writeln('Observe/fix/sample/verify/document OR escalate/defer/document.');
 writeln('Reading screens costs nothing. Accepted actions advance time.');
 writeln('Deferral keeps incident OPEN. Green alone cannot win.')
end;

procedure act(a: integer);
var valid, stable: boolean; i, oldflow: integer;
begin
 valid:=true;
 if ended then begin writeln('REJECTED: shift ended; r restarts'); valid:=false end;
 if (tick+tc[a]>shift) or (attention<ac[a]) or
    (supplies<sc[a]) or (crew<cc[a]) then begin
  writeln('REJECTED: insufficient time or resources'); valid:=false
 end;
 if (a=3) and ((not inspected) or (condition>=80)) then begin
  writeln('REJECTED: inspect first; need observed mount defect'); valid:=false
 end;
 if (a=5) and ((not sampled) or (bias=0)) then begin
  writeln('REJECTED: sample first; need instrument discrepancy'); valid:=false
 end;
 if (a=4) and (capacity>=100) then begin
  writeln('REJECTED: capacity already at maximum'); valid:=false
 end;
 if (a=6) and ((not inspected) or (not sampled)) then begin
  writeln('REJECTED: inspection and independent sample needed'); valid:=false
 end;
 if (a=9) and (not escalated) then begin
  writeln('REJECTED: escalate before deferring'); valid:=false
 end;
 if valid then begin
  attention:=attention-ac[a]; supplies:=supplies-sc[a]; crew:=crew-cc[a];
  if logcount<64 then begin logcount:=logcount+1; lt[logcount]:=tick; la[logcount]:=a end;
  if (a=3) or (a=4) or (a=5) then begin
   if a=3 then condition:=90;
   if a=4 then capacity:=100;
   if a=5 then bias:=0;
   changed:=true; revision:=revision+1; verified:=false
  end;
  stable:=true;
  for i:=1 to tc[a] do begin
   oldflow:=flow; tick:=tick+1;
   if (scenario=1) and (tick<=4) then flow:=flow+5;
   if flow<>oldflow then begin revision:=revision+1; verified:=false; stable:=false end;
   readings; if not verified then alarm:=true;
   trendcount:=tick; tf[tick]:=flow; tq[tick]:=quality; tm[tick]:=a
  end;
  if a=1 then inspected:=true;
  if a=2 then begin sampled:=true; evidrev:=revision end;
  if a=7 then escalated:=true;
  if a=9 then deferred:=true;
  if a=6 then begin
   verified:=stable and (condition>=80) and (quality>=80) and (bias=0);
   evidrev:=revision; alarm:=not verified;
   if verified then writeln('VERIFICATION PASSED') else writeln('VERIFICATION FAILED: incident remains OPEN')
  end;
  if a=8 then begin documented:=true; docrev:=revision end;
  if (a<>8) and (a<>10) and (a<>0) then documented:=false;
  if (a=10) or (tick=shift) then begin ended:=true; handoff end
  else overview
 end
end;

begin
 tc[0]:=1; ac[0]:=0; sc[0]:=0; cc[0]:=0;
 tc[1]:=1; ac[1]:=1; sc[1]:=0; cc[1]:=1;
 tc[2]:=2; ac[2]:=1; sc[2]:=1; cc[2]:=1;
 tc[3]:=3; ac[3]:=2; sc[3]:=2; cc[3]:=2;
 tc[4]:=2; ac[4]:=2; sc[4]:=0; cc[4]:=1;
 tc[5]:=2; ac[5]:=2; sc[5]:=1; cc[5]:=1;
 tc[6]:=2; ac[6]:=1; sc[6]:=0; cc[6]:=1;
 tc[7]:=1; ac[7]:=1; sc[7]:=0; cc[7]:=0;
 tc[8]:=1; ac[8]:=1; sc[8]:=0; cc[8]:=0;
 tc[9]:=1; ac[9]:=0; sc[9]:=0; cc[9]:=0;
 tc[10]:=0; ac[10]:=0; sc[10]:=0; cc[10]:=0;
 scenario:=0; quit:=false; init; overview;
 repeat
  writeln('Command key (then Return):'); readln(cmd);
  if (cmd>='A') and (cmd<='Z') then cmd:=chr(ord(cmd)+32);
  if cmd='w' then act(0)
  else if cmd='i' then act(1)
  else if cmd='s' then act(2)
  else if cmd='p' then act(3)
  else if cmd='c' then act(4)
  else if cmd='k' then act(5)
  else if cmd='v' then act(6)
  else if cmd='e' then act(7)
  else if cmd='d' then act(8)
  else if cmd='f' then act(9)
  else if cmd='h' then act(10)
  else if cmd='1' then help
  else if cmd='2' then overview
  else if cmd='3' then incident
  else if cmd='4' then trends
  else if cmd='5' then handoff
  else if cmd='6' then help
  else if cmd='r' then begin init; overview end
  else if cmd='n' then begin scenario:=(scenario+1) mod 3; init; overview end
  else if cmd='q' then quit:=true
  else writeln('Unknown key. Enter 1 for help.')
 until quit;
 writeln('Shift session ended. No live plant connection.')
end.
