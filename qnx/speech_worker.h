/* A native speech courier: only this process may block on Speech Administrator.
 * The music task receives a ready/completion message, then replies with work.
 * It never sends to a busy courier and never waits for a speech transfer. */
struct speech_packet {int command,count,status;unsigned char frames[480];};
static struct speech_packet speech_packet;
static int speech_worker_tid,speech_ready,speech_inflight,speech_done,speech_reset;
static int speech_result,speech_joined,speech_worker_fault;
static void speech_worker(void)
{
 int owner,got;
 struct speech_packet packet;
 set_priority(7);
 owner=receive(0,&packet,sizeof(packet));reply(owner,&packet,sizeof(packet));
 packet.status=3;
 for(;;){
  set_timer(1,1,400);got=send(owner,&packet,&packet,sizeof(packet));set_timer(4,1,0);
  if(got!=owner)break;
  if(packet.command==9)break;
  if(packet.command<0){packet.status=3;set_timer(0,1,1);continue;}
  voice_msg.command=packet.command;voice_msg.count=packet.count;
  memcpy(voice_msg.frames,packet.frames,480);
  got=send(voice_admin,&voice_msg,&voice_reply,484);
  packet.status=got>0?voice_reply.command:-1;
 }
 voice_msg.command=0;voice_msg.count=0;
 send(voice_admin,&voice_msg,&voice_reply,484);
 packet.command=9;packet.status=0;
 set_timer(1,1,100);got=send(owner,&packet,&packet,sizeof(packet));set_timer(4,1,0);
 if(got==owner)set_timer(0,1,2);
 exit(0);
}
static void speech_start(void)
{
 if(!voice_present)return;
 speech_worker_tid=fork();
 if(speech_worker_tid==0)speech_worker();
 if(speech_worker_tid<0){speech_worker_tid=0;speech_worker_fault=1;voice_present=0;return;}
 speech_packet.command=0;speech_packet.count=0;
 if(send(speech_worker_tid,&speech_packet,&speech_packet,sizeof(speech_packet))!=speech_worker_tid){speech_worker_fault=1;voice_present=0;}
}
static void speech_poll(void)
{
 if(!speech_worker_tid)return;
 if(!speech_ready && creceive(speech_worker_tid,&speech_packet,sizeof(speech_packet))>0){
  speech_ready=1;
  if(speech_inflight==1){speech_done=1;speech_result=speech_packet.status;}
  if(speech_inflight==-1){speech_reset=0;speech_done=0;}
  speech_inflight=0;
 }
 if(speech_ready && speech_reset){
  speech_packet.command=0;speech_packet.count=0;
  reply(speech_worker_tid,&speech_packet,sizeof(speech_packet));
  speech_ready=0;speech_inflight=-1;speech_done=0;
 }
 if(speech_ready && !voice_busy && !speech_reset && !speech_done){
  speech_packet.command=-1;speech_packet.count=0;
  reply(speech_worker_tid,&speech_packet,sizeof(speech_packet));speech_ready=0;
 }
}
/* Returns 0 pending, 1 completed, -1 failed. The prepared voice_msg remains
 * owned by the music task; the courier receives its own native message copy. */
static int speech_transfer(void)
{
 if(speech_done){speech_done=0;voice_reply.command=speech_result;return speech_result<0?-1:1;}
 if(!speech_worker_tid)return -1;
 if(!speech_ready || speech_inflight || speech_reset)return 0;
 speech_packet.command=voice_msg.command;speech_packet.count=voice_msg.count;
 memcpy(speech_packet.frames,voice_msg.frames,480);
 reply(speech_worker_tid,&speech_packet,sizeof(speech_packet));
 speech_ready=0;speech_inflight=1;return 0;
}
static void speech_close(void)
{
 int got;
 if(!speech_worker_tid)return;
 /* Music is already stopped. Shutdown may wait, unlike the score loop. */
 if(!speech_ready){
  set_timer(1,1,100);got=receive(speech_worker_tid,&speech_packet,sizeof(speech_packet));set_timer(4,1,0);
  if(got!=speech_worker_tid){speech_worker_fault=1;return;}
 }
 speech_packet.command=9;reply(speech_worker_tid,&speech_packet,sizeof(speech_packet));
 set_timer(1,1,100);got=receive(speech_worker_tid,&speech_packet,sizeof(speech_packet));set_timer(4,1,0);
 if(got!=speech_worker_tid){speech_worker_fault=1;return;}
 reply(speech_worker_tid,&speech_packet,sizeof(speech_packet));
 set_timer(1,1,100);got=wait();set_timer(4,1,0);
 if(got==speech_worker_tid)speech_joined=1;else speech_worker_fault=1;
 speech_worker_tid=0;speech_ready=speech_inflight=speech_done=speech_reset=0;
}
