/* Original related G-major station parts. One speaker voice, not mixed audio.
 * Voice 0 keeps Clarifier Breakdown. Four-bar parts use eighth-note rolls. */
static const unsigned short station_notes[4][32]={
 /* Pump House Stomp: low alternating bass, short mechanical answers. */
 {98,196,294,392,147,294,196,392,98,196,247,392,147,294,247,196,
  131,262,330,392,196,330,262,392,147,294,370,440,196,294,392,0},
 /* Sample Jar Jig: upper-register question and answer, with breathing gaps. */
 {392,494,587,0,784,587,494,0,440,523,659,0,784,659,523,0,
  392,587,494,392,330,523,392,0,370,440,587,740,784,587,392,0},
 /* Bubble Roll: continuous forward rolls and a high fifth-string drone. */
 {196,392,587,784,294,494,587,784,196,494,392,784,294,587,494,784,
  131,330,523,784,196,392,659,784,147,370,587,740,196,494,587,784},
 /* Shift Porch: relaxed descending answers, space around the bass. */
 {196,0,392,494,294,0,392,0,131,0,330,523,196,0,392,0,
  147,0,370,440,220,0,294,0,196,0,587,494,392,294,196,0}
};
/* Moods: explore, observed problem, changed-awaiting-test, verified,
 * responsible deferral, incomplete ending, task focus. */
static unsigned score_note(int voice,int mood,int step)
{
 unsigned hz=voice?station_notes[voice-1][step%32]:bluegrass_notes[step%MUSIC_LENGTH];
 int beat=step%8;
 if(mood==1){ /* A questioning blue third; never a hidden-fault detector. */
  if(hz==494)hz=466;
  if(hz==247)hz=233;
  if(hz==740)hz=698;
 }else if(mood==2){
  if(beat==6)hz=370;
  if(beat==7)hz=392;
 }else if(mood==3){
  if(beat==5)hz=523;
  if(beat==6)hz=659;
  if(beat==7)hz=784;
 }else if(mood==4){
  if(beat%2)hz=0;
  else if(hz>392)hz/=2;
 }else if(mood==5){
  hz=beat==0?196:beat==4?294:0;
 }else if(mood==6){
  if(beat%2)hz=0;
  else if(hz>392)hz/=2;
 }
 return hz;
}
static int score_step_ms(int voice,int mood)
{
 static const int base[5]={242,250,230,225,270};
 if(mood==1)return 280;
  if(mood==2)return 240;
  if(mood==3)return 220;
 if(mood==4)return 320;
  if(mood==5)return 340;
  if(mood==6)return 310;
 return base[voice];
}
