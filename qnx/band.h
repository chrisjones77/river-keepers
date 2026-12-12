/* 120 BPM, five native 50 ms slices per eighth note. One physical tone at a
 * time: bass, chop and roll are interleaved, never presented as polyphony. */
static int band_key(int voice,int step)
{
 int bar=(step/8)%(voice?4:16);
 if(voice)return bar==2?1:bar==3?2:0;
 return bar==4||bar==5||bar==12?1:bar==8||bar==9||bar==13||bar==15?2:0;
}
static unsigned band_hz(int voice,int mood,int step,int phase)
{
 int beat=step%8,key=band_key(voice,step);
 unsigned root=key==1?262:key==2?294:196;
 unsigned lead=score_note(voice,mood,step);
 if(mood==6||mood==4||mood==5)return phase<2?lead:0;
 /* Leave space for syllables: quiet alternating bass and offbeat chops. */
 if(singing_active){
  if(beat==0||beat==4)return phase<2?root/2:0;
  if(beat==2||beat==6)return phase==0?root*5/4:phase==1?root*3/2:0;
  return 0;
 }
 if(beat==0||beat==4)return phase<2?root/2:phase<4?lead:0;
 if(beat==2||beat==6)return phase==0?root*5/2:phase==1?root*3:phase==3?lead:0;
 if(phase==0 && lead>300)return lead*15/16; /* short hammer-on */
 if(phase<3)return lead;
 if(beat==7 && phase==3)return root*2; /* turnaround pickup */
 return 0;
}
