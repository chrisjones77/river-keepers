#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui.h"
static int parse_number(const char *s, int max)
{
 int n, d; n=0;
 if(!*s) return -1;
 while(*s) {
  if(*s<'0' || *s>'9') return -1;
  d=*s++-'0'; if(n>(max-d)/10 || d>max) return -1;
  n=n*10+d;
 }
 return n;
}
int main(int argc, char **argv)
{
 Game g; int scenario, screen, a, parsed; unsigned int seed; char line[80]; const char *why, *key;
 const char *keys = "wispckvedfh";
 scenario=0; seed=1;
 if(argc>3) { fputs("Usage: plant [scenario 0..2] [seed 0..996]\n",stderr); return 2; }
 if(argc>1) {
  scenario=parse_number(argv[1],2);
  if(scenario<0) { fputs("Scenario must be 0..2\n",stderr); return 2; }
 }
 if(argc>2) {
  parsed=parse_number(argv[2],996);
  if(parsed<0) { fputs("Seed must be 0..996\n",stderr); return 2; }
  seed=(unsigned int)parsed;
 }
 game_init(&g,scenario,seed); screen=2;
 puts("WRBG PLANT " VERSION " - FICTIONAL GAME, NOT OPERATOR TRAINING");
 while(1) {
  screen_show(&g,screen); printf("> "); fflush(stdout);
  if(!text_command(line,sizeof(line)) || line[0]=='q') break;
  if(line[0]>='1' && line[0]<='6') { screen=line[0]-'0'; continue; }
  if(line[0]=='a') { screen=6; continue; }
  if(line[0]=='r' || line[0]=='n') {
   if(line[0]=='n') scenario=(g.scenario+1)%3; else scenario=g.scenario;
   game_init(&g,scenario,seed); screen=2; continue;
  }
  key=strchr(keys,line[0]);
  if(!key || !line[0]) { puts("Unknown key. Enter 1 for help."); continue; }
  a=(int)(key-keys); why=game_reason(&g,a);
  if(why) printf("REJECTED: %s\n",why);
  else { game_action(&g,a); if(g.ended) screen=5; }
 }
 return 0;
}
