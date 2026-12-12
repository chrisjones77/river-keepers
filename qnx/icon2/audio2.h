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
static void sound_close(void){nosound();dac_owned=0;}

/* Keep PCM outside the game's near data segment. Load once, before forking,
 * so neither disk access nor synthesis runs on the input/audio hot path. */
/* Bank order follows write_bank() in pump_score.py. */
#define RIFF_TITLE 7
#define RIFF_LAB 8
#define RIFF_BLOWER 9
#define RIFF_OFFICE 10
#define STRUM_UP 11
#define STRUM_DOWN 12
#define BANK_COUNT 13
static int cell_bytes(int cell){return cell>=STRUM_UP?8000:16000;}
static int station_accent;
static unsigned pump_seg[BANK_COUNT],pump_cells,pump_calls;
static int pump_running,pump_next,pump_reaction,pump_current;
static unsigned pump_tick;
static void pump_free(void){
 int i;
 for(i=0;i<BANK_COUNT;++i)if(pump_seg[i]){free_segment(pump_seg[i]);pump_seg[i]=0;}
}
static int pump_load(void){
 FILE *f;int i,off;
 unsigned char buf[400];
 f=fopen("/plant/pumpband","r");if(!f)return 0;
 for(i=0;i<BANK_COUNT;++i){
  pump_seg[i]=alloc_segment(cell_bytes(i)/16);
  if(!pump_seg[i])break;
  for(off=0;off<cell_bytes(i);off+=400){
   if(fread(buf,1,400,f)!=400)break;
   memxcpy(pump_seg[i],off,my_ds(),buf,400);
  }
  if(off!=cell_bytes(i))break;
 }
 fclose(f);
 if(i!=BANK_COUNT){pump_free();return 0;}
 return 1;
}
static void pump_stop(void){
 if(pump_running)nosound();
 pump_running=0;station_accent=0;pump_reaction=0;pump_next=0;
}
static void pump_play(int cell){
 long address=(long)pump_seg[cell]*16L;
 nosound();
 io_out(0xf7e2,19);io_out(0xf7e4,124);io_out(0xf7e6,49);
 out_word(0xf6c0,(unsigned)address);out_word(0xf6c2,(unsigned)(address>>16));
 out_word(0xf6c4,0xf7e8);out_word(0xf6c6,0);out_word(0xf6c8,cell_bytes(cell)/2);
 out_word(0xf6ca,0x16a7);io_out(0xf7e0,dac_control|1);
 pump_tick=(unsigned)get_ticks();pump_running=1;pump_current=cell;
 if(cell<=6)++pump_cells;
 if(cell>=3 && cell<=6)++pump_calls;
}
static void pump_update(int voice,int mood,int tune,int voices,int jam){
 static int changes[8]={0,0,1,0,2,1,2,0};
 static int riff[5]={RIFF_TITLE,0,RIFF_LAB,RIFF_BLOWER,RIFF_OFFICE};
 int cell,change=changes[pump_next],solo,quack;
 unsigned age=(unsigned)((unsigned)get_ticks()-pump_tick);
 if(!dac_owned)return;
 if(!voices || voice!=1)pump_reaction=0;
 if(voice==1)station_accent=0;
 solo=pump_current==5 || pump_current==6 || pump_current>=STRUM_UP;
 quack=pump_current>=3 && pump_current<=6;
 if(pump_running && (tune || solo) && (voices || !quack)){
  if(age<(pump_current>=STRUM_UP?10:20) &&
     !(pump_reaction && age>=5 && age%5==0) &&
     !(station_accent && !tune))return;
 }
 if(pump_reaction){cell=(tune?2:4)+pump_reaction;pump_reaction=0;}
 else if(station_accent && !tune){cell=station_accent;station_accent=0;}
 else if(tune){
  cell=change;
  if(voice!=1){
   if(station_accent==STRUM_DOWN)cell=RIFF_BLOWER;
   else if(station_accent || (pump_next%2==0))cell=riff[voice];
   else if(mood==4 || mood==6)cell=2;
   else if(voice==0 && jam%2)cell=RIFF_OFFICE;
   station_accent=0;
  }
 }
 else{if(pump_running)nosound();pump_running=0;return;}
 pump_next=(pump_next+1)%8;pump_play(cell);
}
