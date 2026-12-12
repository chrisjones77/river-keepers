/* QNX 2 processes communicate only through native Send/Receive/Reply.
 * Children own their storage and device state; no borrowed parent pointers. */
#define INPUT_CAPACITY 128
#define INPUT_BATCH 16
#define TASK_IDLE_TICKS 400
struct input_event {int dx,dy,key;unsigned tick;};
struct input_packet {
 int command,count;unsigned overflow,samples,highwater,maxgap;
 struct input_event events[INPUT_BATCH];
};
struct audio_packet {
#ifdef PLANT_ICON2
 unsigned cells,calls;
#endif
 int command,argument,replace,all_on,tune_on,voice_on,voice,mood,title,jam;
 int sounding,act,busy,present,bank,step,singer,songready;
 unsigned songs,songframes;int courier_joined,courier_fault;
 unsigned hz,played,faults,voices,moods,transitions,cues;
 long started,notes,skipped,late,gap,failed;
 unsigned cycles,maxgap;
};
static struct input_packet input_message,input_reply;
static struct audio_packet audio_message,audio_reply;
static int input_index,input_key=-1,input_dx,input_dy,input_overflow;
static unsigned input_seen_overflow,input_samples,input_highwater,input_maxgap;
static unsigned input_max_age,audio_cycles,audio_maxgap;
static int qnx_children_started,qnx_children_joined;
static long audio_last_poll=-10000L;
static int audio_last_voice=-1,audio_last_mood=-1,audio_last_page=-1;

static int task_send(int tid,void *request,void *response,int size) {
 int result;
 /* Native forced-ready timer bounds a request if a service dies or stalls. */
 set_timer(1,1,100);
 result=send(tid,request,response,size);
 set_timer(4,1,0);
 if(result!=tid)qnx_task_fault=1;
 return result==tid;
}
static void input_task(void) {
 struct input_event queue[INPUT_CAPACITY];
 struct input_packet packet;
 unsigned head=0,tail=0,count=0,overflow=0,samples=0,highwater=0;
 unsigned now,previous,last_contact,maxgap=0,gap;
 int oldx,oldy,x,y,k,dx,dy,from,i,owner;
 stdin=fopen("$con","r");if(!stdin)exit(1);
 set_priority(6);track_start();oldx=track_x();oldy=track_y();
 owner=receive(0,&packet,sizeof(packet));
 packet.count=0;reply(owner,&packet,sizeof(packet));
 previous=last_contact=(unsigned)get_ticks();
 for(;;){
  now=(unsigned)get_ticks();gap=now-previous;previous=now;
  if(gap>maxgap)maxgap=gap;
  if((unsigned)(now-last_contact)>TASK_IDLE_TICKS)break;
  x=track_x();y=track_y();dx=x-oldx;dy=oldy-y;oldx=x;oldy=y;
  for(i=0;i<8;++i){
   k=qnx_read_key();
   if(dx||dy||k>=0){
    ++samples;
    if(count==INPUT_CAPACITY)++overflow;
    else {
     queue[head].dx=dx;queue[head].dy=dy;queue[head].key=k;queue[head].tick=now;
     head=(head+1)%INPUT_CAPACITY;++count;if(count>highwater)highwater=count;
    }
   }
   dx=dy=0;if(k<0)break;
  }
  from=creceive(owner,&packet,sizeof(packet));
  if(from>0){
   last_contact=now;
   if(packet.command==9){track_stop();packet.count=0;reply(from,&packet,sizeof(packet));set_timer(0,1,2);exit(0);}
   packet.count=0;packet.overflow=overflow;packet.samples=samples;
   packet.highwater=highwater;packet.maxgap=maxgap;
   while(count && packet.count<INPUT_BATCH){
    memcpy(&packet.events[packet.count],&queue[tail],sizeof(struct input_event));
    ++packet.count;tail=(tail+1)%INPUT_CAPACITY;--count;
   }
   reply(from,&packet,sizeof(packet));
  }
  set_timer(0,1,1);
 }
 track_stop();exit(0);
}
static void audio_snapshot(struct audio_packet *p,unsigned cycles,unsigned gap) {
#ifdef PLANT_ICON2
 p->cells=pump_cells;p->calls=pump_calls;
#endif
 p->sounding=music_sounding;p->act=music_title_act;p->busy=voice_busy;
 p->present=voice_present;p->bank=voice_fd;p->step=music_step;p->hz=music_last_hz;
 p->played=voice_played;p->faults=voice_faults;p->voices=music_voices_seen;
 p->moods=music_moods_seen;p->transitions=music_transitions;p->cues=sound_cues;
 p->started=music_started;p->notes=music_notes_played;p->skipped=music_skipped;
 p->late=music_late_ms;p->gap=voice_max_gap;p->failed=voice_failed_mask;
 p->cycles=cycles;p->maxgap=gap;
 p->singer=singing_active;p->songready=singing_ready;p->songs=singing_phrases;p->songframes=singing_frames;p->courier_joined=speech_joined;p->courier_fault=speech_worker_fault;
}
static void audio_task(void) {
 struct audio_packet packet;
 unsigned now,previous,last_contact,gap,maxgap=0,cycles=0;
 int from,owner;
 set_priority(7);qnx_audio_owner=1;sound_open();
 owner=receive(0,&packet,sizeof(packet));
 voice_init();speech_start();audio_snapshot(&packet,0,0);reply(owner,&packet,sizeof(packet));
 previous=last_contact=(unsigned)get_ticks();
 for(;;){
  now=(unsigned)get_ticks();gap=now-previous;previous=now;
  if(gap>maxgap)maxgap=gap;++cycles;
  if((unsigned)(now-last_contact)>TASK_IDLE_TICKS)break;
  from=creceive(owner,&packet,sizeof(packet));
  if(from>0){
   last_contact=now;
   if(singing_active && (packet.voice!=qnx_context_voice||packet.mood!=qnx_context_mood||!packet.tune_on))voice_stop();
   sound_enabled=packet.all_on;music_enabled=packet.tune_on;voice_enabled=packet.voice_on;
   qnx_context_voice=packet.voice;qnx_context_mood=packet.mood;
   page=packet.title?0:2;title_jam=packet.jam;
   if(!sound_enabled || !music_enabled){
#ifdef PLANT_ICON2
    if(qnx_context_voice!=1 || !sound_enabled)
#endif
    music_pause();
   }
   if(!sound_enabled || !voice_enabled)voice_stop();
   if(packet.command==3)voice_request(packet.argument,packet.replace);
   if(packet.command==4)voice_stop();
   if(packet.command==5)music_pause();
   if(packet.command==6)sound_effect(packet.argument);
   if(packet.command==9){
    voice_stop();sound_close();speech_close();audio_snapshot(&packet,cycles,maxgap);
    reply(from,&packet,sizeof(packet));set_timer(0,1,2);exit(0);
   }
   audio_snapshot(&packet,cycles,maxgap);reply(from,&packet,sizeof(packet));
  }
  music_update();set_timer(0,1,1);
 }
 voice_stop();sound_close();speech_close();exit(0);
}
static void audio_call(int command,int argument,int replace) {
 int v,m;
 if(!qnx_audio_tid || (qnx_task_fault && command!=9))return;
 music_context(&v,&m);
 audio_message.command=command;audio_message.argument=argument;audio_message.replace=replace;
 audio_message.all_on=sound_enabled;audio_message.tune_on=music_enabled;
 audio_message.voice_on=voice_enabled;audio_message.voice=v;audio_message.mood=m;
 audio_message.title=page==0;audio_message.jam=title_jam;
 if(!task_send(qnx_audio_tid,&audio_message,&audio_reply,sizeof(audio_message)))return;
 if(singing_active!=audio_reply.singer)voice_dirty=1;
 singing_active=audio_reply.singer;singing_ready=audio_reply.songready;singing_phrases=audio_reply.songs;singing_frames=audio_reply.songframes;
 speech_joined=audio_reply.courier_joined;speech_worker_fault=audio_reply.courier_fault;
 music_sounding=audio_reply.sounding;music_title_act=audio_reply.act;voice_busy=audio_reply.busy;
 voice_present=audio_reply.present;voice_fd=audio_reply.bank;music_step=audio_reply.step;
 music_last_hz=audio_reply.hz;voice_played=audio_reply.played;voice_faults=audio_reply.faults;
 music_voices_seen=audio_reply.voices;music_moods_seen=audio_reply.moods;
 music_transitions=audio_reply.transitions;sound_cues=audio_reply.cues;
 music_started=audio_reply.started;music_notes_played=audio_reply.notes;
 music_skipped=audio_reply.skipped;music_late_ms=audio_reply.late;
 voice_max_gap=audio_reply.gap;voice_failed_mask=audio_reply.failed;
 audio_cycles=audio_reply.cycles;audio_maxgap=audio_reply.maxgap;
 audio_last_poll=MUSIC_NOW();audio_last_voice=v;audio_last_mood=m;audio_last_page=page;
}
static int platform_start(void) {
 set_priority(8);
 if(gfx_init(0)<0)return -1;
#ifdef PLANT_ICON2
 if(!pump_load()){gfx_exit();return -1;}
#endif
 qnx_input_tid=fork();
 if(qnx_input_tid==0)input_task();
 if(qnx_input_tid<0){qnx_input_tid=0;platform_stop();return -1;}
 ++qnx_children_started;
 input_message.command=1;
 if(!task_send(qnx_input_tid,&input_message,&input_reply,sizeof(input_message))){platform_stop();return -1;}
 qnx_audio_tid=fork();
 if(qnx_audio_tid==0)audio_task();
 if(qnx_audio_tid<0){qnx_audio_tid=0;platform_stop();return -1;}
 ++qnx_children_started;
 audio_call(1,0,0);
 if(qnx_task_fault){platform_stop();return -1;}
 return 0;
}
static void platform_update(void) {
 unsigned age;
 long elapsed;
 int v,m;
 music_context(&v,&m);elapsed=MUSIC_NOW()-audio_last_poll;if(elapsed<0)elapsed+=1000000L;
 if(elapsed>=100 || v!=audio_last_voice || m!=audio_last_mood || page!=audio_last_page)audio_call(2,0,0);
 if(input_index>=input_reply.count){
  input_message.command=2;
  if(!task_send(qnx_input_tid,&input_message,&input_reply,sizeof(input_message)))return;
  input_index=0;input_samples=input_reply.samples;input_highwater=input_reply.highwater;
  input_maxgap=input_reply.maxgap;
  if(input_reply.overflow!=input_seen_overflow){input_seen_overflow=input_reply.overflow;input_overflow=1;input_index=input_reply.count;}
 }
 input_dx=input_dy=0;input_key=-1;
 if(input_index<input_reply.count){
  input_dx=input_reply.events[input_index].dx;input_dy=input_reply.events[input_index].dy;
  input_key=input_reply.events[input_index].key;
  age=(unsigned)get_ticks()-input_reply.events[input_index].tick;if(age>input_max_age)input_max_age=age;
  ++input_index;
 }
}
static void platform_ball(int *dx,int *dy){*dx=input_dx;*dy=input_dy;input_dx=input_dy=0;}
static int gfx_key(void){int k=input_key;input_key=-1;return k;}
static int platform_pending(void){return input_index<input_reply.count;}
static int platform_lost(void){int n=input_overflow;input_overflow=0;return n;}
static void platform_stop(void) {
 int status;
 /* QNX 2 wait observes live children, unlike a POSIX zombie reap. Stop and
    wait each child before asking the next one to terminate. */
 if(qnx_audio_tid){
  audio_call(9,0,0);qnx_audio_tid=0;
  set_timer(1,1,500);status=wait();set_timer(4,1,0);
  if(status>0)++qnx_children_joined;else qnx_task_fault=1;
 }
 if(qnx_input_tid){
  input_message.command=9;task_send(qnx_input_tid,&input_message,&input_reply,sizeof(input_message));qnx_input_tid=0;
  set_timer(1,1,500);status=wait();set_timer(4,1,0);
  if(status>0)++qnx_children_joined;else qnx_task_fault=1;
 }
#ifdef PLANT_ICON2
 pump_free();
#endif
 gfx_exit();
}
static void platform_receipt(void) {
#ifdef PLANT_ICON2
 printf("PUMP cells=%u reactions=%u\n",audio_reply.cells,audio_reply.calls);
#endif
 printf("TASKS started=%d joined=%d faults=%d\n",qnx_children_started,qnx_children_joined,qnx_task_fault);
 printf("INPUT samples=%u highwater=%u overflow=%u maxgap=%u age=%u\n",input_samples,input_highwater,input_seen_overflow,input_maxgap,input_max_age);
 printf("AUDIO cycles=%u maxgap=%u\n",audio_cycles,audio_maxgap);
 printf("COURIER joined=%d faults=%d\n",speech_joined,speech_worker_fault);
 printf("SING ready=%d phrases=%u frames=%u\n",singing_ready,singing_phrases,singing_frames);
}
