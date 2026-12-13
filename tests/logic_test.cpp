#include <cassert>
#include <cstdint>
#include "../controlwithphone/logic.h"
int main(){
  assert(noteFrequency(0)==0);assert(noteFrequency(69)==440);assert(noteFrequency(60)==262);assert(noteFrequency(72)==523);assert(noteFrequency(81)==880);
  assert(noteDuration(2,120)==500);assert(noteDuration(1,120)==250);assert(noteDuration(1,0)==0);
  assert(envelope(180,0,100)==180);assert(envelope(180,50,100)==90);assert(envelope(180,100,100)==0);assert(envelope(180,0,0)==0);
  for(int i=0;i<5;++i){assert(songCommand('4'+i)==i);assert(songCommand('A'+i)==i);assert(songCommand('a'+i)==i);}
  assert(songCommand('3')==-1);assert(songCommand('9')==-1);assert(songCommand('X')==-1);
  assert(motionTrigger(true,true,true,false,false,false,30000,0,15000));
  assert(!motionTrigger(true,true,true,true,false,false,30000,0,15000));
  assert(!motionTrigger(true,false,true,false,false,false,1,0,15000));
  assert(!motionTrigger(false,true,true,false,false,false,30000,0,15000));
  assert(!motionTrigger(true,true,true,false,true,false,30000,0,15000));
  assert(!motionTrigger(true,true,true,false,false,true,30000,20000,15000));
  assert(motionTrigger(true,true,true,false,false,true,35000,20000,15000));
  assert(motionTrigger(true,true,true,false,false,true,10000,UINT32_MAX-6000,15000));
  assert(!proximityNear(0,false));assert(!proximityNear(0,true));
  assert(proximityNear(1160,false));assert(!proximityNear(1161,false));
  assert(proximityNear(1300,true));assert(!proximityNear(1451,true));
}
