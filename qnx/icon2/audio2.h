/* Original decaying pluck. DMA reads the signed PCM words directly from DS. */
static int pluck[640]={
0,4876,7743,8008,6704,5494,5330,5899,6241,5862,5263,5391,6536,7758,7454,4664,
0,-4634,-7359,-7610,-6370,-5220,-5064,-5604,-5928,-5568,-4999,-5119,-6206,-7366,-7077,-4428,
0,4399,6985,7222,6045,4953,4805,5317,5624,5281,4741,4855,5886,6985,6710,4198,
0,-4170,-6620,-6845,-5728,-4694,-4552,-5037,-5327,-5002,-4490,-4598,-5573,-6614,-6353,-3974,
0,3946,6265,6477,5420,4441,4307,4765,5039,4731,4246,4348,5270,6253,6006,3756,
0,-3729,-5920,-6120,-5121,-4195,-4068,-4500,-4759,-4468,-4009,-4105,-4974,-5902,-5668,-3545,
0,3519,5585,5773,4830,3956,3836,4243,4486,4211,3779,3868,4688,5561,5340,3339,
0,-3314,-5260,-5436,-4547,-3724,-3611,-3993,-4222,-3963,-3556,-3639,-4409,-5230,-5022,-3140,
0,3115,4944,5109,4273,3500,3392,3751,3966,3722,3339,3417,4140,4910,4714,2947,
0,-2923,-4638,-4792,-4008,-3282,-3181,-3517,-3717,-3488,-3129,-3202,-3878,-4599,-4415,-2760,
0,2737,4342,4485,3751,3071,2976,3290,3477,3262,2926,2994,3626,4299,4126,2579,
0,-2557,-4055,-4189,-3503,-2867,-2778,-3071,-3245,-3044,-2730,-2793,-3381,-4009,-3847,-2404,
0,2383,3779,3903,3263,2670,2587,2859,3021,2833,2540,2598,3146,3729,3578,2235,
0,-2215,-3512,-3626,-3031,-2480,-2403,-2655,-2805,-2630,-2358,-2411,-2919,-3459,-3318,-2073,
0,2053,3255,3360,2808,2298,2225,2458,2596,2434,2182,2231,2700,3199,3068,1916,
0,-1897,-3008,-3104,-2594,-2122,-2055,-2269,-2396,-2246,-2013,-2058,-2490,-2950,-2828,-1766,
0,1748,2770,2859,2388,1953,1891,2088,2204,2066,1851,1891,2288,2710,2598,1622,
0,-1605,-2542,-2623,-2191,-1791,-1734,-1914,-2020,-1893,-1695,-1732,-2095,-2481,-2378,-1484,
0,1467,2324,2397,2002,1636,1583,1748,1844,1727,1547,1580,1911,2262,2167,1352,
0,-1336,-2116,-2182,-1821,-1488,-1440,-1589,-1676,-1570,-1405,-1435,-1734,-2053,-1966,-1227,
0,1211,1918,1977,1650,1348,1303,1438,1516,1419,1270,1297,1567,1854,1775,1107,
0,-1092,-1729,-1782,-1486,-1214,-1173,-1294,-1364,-1277,-1142,-1165,-1408,-1665,-1594,-993,
0,980,1550,1597,1331,1087,1050,1158,1220,1141,1021,1041,1257,1486,1422,886,
0,-873,-1381,-1422,-1185,-967,-934,-1029,-1084,-1014,-906,-924,-1115,-1318,-1260,-785,
0,773,1221,1257,1047,854,825,908,956,894,798,814,982,1159,1108,690,
0,-678,-1072,-1103,-918,-748,-722,-795,-836,-781,-698,-711,-857,-1011,-966,-601,
0,590,932,958,797,650,626,689,725,676,604,614,740,873,834,518,
0,-508,-802,-824,-685,-558,-537,-591,-621,-579,-516,-525,-632,-745,-711,-442,
0,432,682,700,581,473,455,500,525,489,436,443,533,627,598,371,
0,-363,-571,-586,-486,-395,-380,-417,-437,-407,-362,-368,-442,-520,-495,-307,
0,299,470,482,399,324,311,341,357,332,295,299,359,422,401,248,
0,-242,-379,-388,-321,-260,-250,-273,-286,-265,-235,-238,-285,-335,-318,-196,
0,190,298,304,252,203,195,213,222,206,182,184,220,257,244,150,
0,-145,-227,-231,-190,-154,-147,-160,-166,-154,-136,-137,-163,-190,-180,-110,
0,106,165,168,138,111,105,114,119,109,96,96,115,133,125,77,
0,-73,-113,-114,-94,-75,-71,-77,-79,-72,-63,-63,-75,-86,-81,-49,
0,46,71,71,58,46,43,46,47,43,37,37,43,49,46,28,
0,-25,-39,-38,-31,-24,-22,-24,-24,-21,-18,-18,-20,-23,-21,-12,
0,11,16,16,12,9,8,9,8,7,6,5,6,6,6,3,
0,-2,-3,-3,-2,-1,-1,-1,-1,-1,0,0,0,0,0,0
};
static int dac_owned;
static unsigned dac_control;
static int sound_open(void){
 dac_control=io_in(0xf7e0);
 /* An unwritten sound latch reads as an open bus on the emulator. */
 if(dac_control==255)dac_control=0;
 if((dac_control&1)||(in_word(0xf6ca)&2))return -1;
 dac_owned=1;return 0;
}
static void nosound(void){
 if(!dac_owned)return;
 io_out(0xf7e0,dac_control);out_word(0xf6ca,4);out_word(0xf7e8,0);
}
static void tone(unsigned hz){
 long address;
 if(!dac_owned)return;
 nosound();if(hz<20)return;
 address=(long)(unsigned)my_ds()*16L+(unsigned)pluck;
 io_out(0xf7e2,39);io_out(0xf7e4,(unsigned)(500000L/(32L*hz))-1);
 io_out(0xf7e6,49);
 out_word(0xf6c0,(unsigned)address);out_word(0xf6c2,(unsigned)(address>>16));
 out_word(0xf6c4,0xf7e8);out_word(0xf6c6,0);out_word(0xf6c8,640);
 out_word(0xf6ca,0x16a7);io_out(0xf7e0,dac_control|1);
}
static void beep(unsigned hz,unsigned ms){tone(hz);set_timer(0,1,(ms+49)/50);nosound();}
static void sound_close(void){nosound();dac_owned=0;}

/* Keep PCM outside the game's near data segment. Load once, before forking,
 * so neither disk access nor synthesis runs on the input/audio hot path. */
static unsigned pump_seg[7],pump_cells,pump_calls;
static int pump_running,pump_next,pump_reaction,pump_current;
static unsigned pump_tick;
static void pump_free(void){
 int i;
 for(i=0;i<7;++i)if(pump_seg[i]){free_segment(pump_seg[i]);pump_seg[i]=0;}
}
static int pump_load(void){
 FILE *f;int i,off;
 unsigned char buf[400];
 f=fopen("/plant/pumpband","r");if(!f)return 0;
 for(i=0;i<7;++i){
  pump_seg[i]=alloc_segment(1000);
  if(!pump_seg[i])break;
  for(off=0;off<16000;off+=400){
   if(fread(buf,1,400,f)!=400)break;
   memxcpy(pump_seg[i],off,my_ds(),buf,400);
  }
  if(off!=16000)break;
 }
 fclose(f);
 if(i!=7){pump_free();return 0;}
 return 1;
}
static void pump_stop(void){
 if(pump_running)nosound();
 pump_running=0;pump_reaction=0;pump_next=0;
}
static void pump_play(int cell){
 long address=(long)pump_seg[cell]*16L;
 nosound();
 io_out(0xf7e2,19);io_out(0xf7e4,124);io_out(0xf7e6,49);
 out_word(0xf6c0,(unsigned)address);out_word(0xf6c2,(unsigned)(address>>16));
 out_word(0xf6c4,0xf7e8);out_word(0xf6c6,0);out_word(0xf6c8,8000);
 out_word(0xf6ca,0x16a7);io_out(0xf7e0,dac_control|1);
 pump_tick=(unsigned)get_ticks();pump_running=1;pump_current=cell;
 ++pump_cells;if(cell>=3)++pump_calls;
}
static void pump_update(int tune,int voices){
 static int changes[8]={0,0,1,0,2,1,2,0};
 int cell;
 unsigned age=(unsigned)((unsigned)get_ticks()-pump_tick);
 if(!dac_owned)return;
 if(!voices)pump_reaction=0;
 if(pump_running && ((pump_current>=3&&!voices)||(!tune&&pump_current<5)))pump_running=0;
 else if(pump_running && age<20 && !(pump_reaction && age>=5 && age%5==0))return;
 if(pump_reaction){cell=(tune?2:4)+pump_reaction;pump_reaction=0;}
 else if(tune)cell=changes[pump_next];
 else{nosound();pump_running=0;return;}
 pump_next=(pump_next+1)%8;pump_play(cell);
}
