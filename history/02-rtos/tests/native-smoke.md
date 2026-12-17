# Guest verification, 11 December 2026

Interpreted Pascal game ran under QNX2.05b/SSW4.10.05, WATCOM Pascal V3.2,
1MB network workstation slot1, emulator ad760e3. All three resolution paths
passed: Pump i,s,p,v,d,h -> tick9/A8/S1/C7; Freshet i,s,c,v,d,h ->
tick8/A8/S2/C8; Instrument i,s,c,k,v,d,h -> tick10/A6/S1/C7.
Instrument r,z,p,i,e,f,d,h rejected unknown/unobserved actions and produced
unresolved escalated deferral tick4/A11/S3/C11. q exited cleanly.

Print the prompt with writeln before readln. Watcom reads the screen line,
so a same-line prompt was interpreted as input. Guarded letter commands now
work. Ctrl-D/redirected EOF is unqualified; q is the supported exit.

Final source SHA256: 4bdccc28dfdcdaddae125f8fca79d3f34921a770d5b4bdb168f2d06d6e361dc2
The final source differs from the tested source only in restart-message wording.
Screenshots and transcript are retained with the task outputs/work evidence.
Native C, integrated guest SCADA graphics and 512KB acceptance remain open.
