#include <assert.h>
#include "bluegrass.h"
#include "station_music.h"
static int singing_active;
#include "band.h"
int main(void){
 int v,m,s,p;
 for(v=0;v<5;++v)for(m=0;m<7;++m)for(s=0;s<128;++s)for(p=0;p<5;++p){
  unsigned hz=band_hz(v,m,s,p);assert(hz==0 || (hz>=65 && hz<=1000));
 }
 singing_active=1;
 assert(band_hz(1,0,0,0)==98);assert(band_hz(1,0,1,0)==0);
 assert(band_hz(1,0,2,0)==245);assert(band_hz(1,0,2,1)==294);
 assert(band_hz(1,0,2,2)==0);assert(band_hz(1,6,1,0)==0);
 assert(band_key(0,32)==1 && band_key(0,64)==2);
 return 0;
}
