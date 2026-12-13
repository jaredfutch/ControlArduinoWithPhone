#include <SoftwareSerial.h>
#include "melodies.h"
#include "logic.h"

// Arduino Uno R3 / classic Nano (ATmega328P), HC-05 SPP.
constexpr uint8_t BT_RX=10, BT_TX=11, SPEAKER=8, MUSIC_LED=5, STATUS_LED=13, PIR=2;
// Set true for the original-style ultrasonic proximity sensor (e.g. HC-SR04).
constexpr bool USE_SONAR = false;
constexpr uint8_t SONAR_TRIG=6, SONAR_ECHO=7;
constexpr uint32_t WARMUP_MS=USE_SONAR?1000:30000, COOLDOWN_MS=15000;
uint32_t lastSonar=0;
bool sonarNear=false;
SoftwareSerial BT(BT_RX, BT_TX);
bool autoMode=true, previousMotion=false, motionSeen=false, manualLed=false, lights=true;
bool playing=false, sounding=false;
uint8_t selected=0, active=0, indexNote=0, brightness=180;
uint32_t bootAt=0, lastMotion=0, noteAt=0, lengthMs=0, gateMs=0;

void report(const __FlashStringHelper* msg) { BT.println(msg); Serial.println(msg); }
void outputLights(uint8_t value) {
  analogWrite(MUSIC_LED, lights ? value : 0);
  digitalWrite(STATUS_LED, lights && value > 0 ? HIGH : LOW);
}
void stopSong() {
  playing=false; sounding=false; noTone(SPEAKER);
  outputLights(manualLed ? brightness : 0);
}
void nextNote(uint32_t now) {
  const Song& s=songs[active];
  if(indexNote>=s.count){ stopSong(); report(F("DONE")); return; }
  uint8_t midi=pgm_read_byte(&s.notes[indexNote].midi);
  uint8_t ticks=pgm_read_byte(&s.notes[indexNote].ticks);
  ++indexNote; noteAt=now; lengthMs=noteDuration(ticks,s.bpm); gateMs=lengthMs*85UL/100UL;
  sounding=midi!=0;
  if(sounding){tone(SPEAKER,noteFrequency(midi),gateMs);outputLights(brightness);}
  else{noTone(SPEAKER);outputLights(0);}
}
void startSong(uint8_t n) {
  if(n>=SONG_COUNT)return;
  stopSong(); active=selected=n;indexNote=0;playing=true;
  BT.print(F("PLAY "));BT.println(n+4);Serial.print(F("PLAY "));Serial.println(n+4);
  nextNote(millis());
}
void tickMusic(uint32_t now) {
  if(!playing)return;
  uint32_t elapsed=now-noteAt;
  if(elapsed>=lengthMs){nextNote(now);return;}
  if(sounding && elapsed>=gateMs){noTone(SPEAKER);sounding=false;outputLights(0);}
  else if(sounding){outputLights(envelope(brightness,elapsed,gateMs));}
}
void menu() {
  report(F("\n=== MUSICAL MOTION LIGHTS ==="));
  report(F("1 LED ON   2 LED OFF   3 MENU"));
  report(F("4 / A  O Christmas Tree"));
  report(F("5 / B  We Wish You a Merry Christmas"));
  report(F("6 / C  Ode to Joy"));
  report(F("7 / D  Joy to the World"));
  report(F("8 / E  Jingle Bells"));
  report(F("P replay selected | X stop + manual mode"));
  report(F("M auto motion toggle | L lights toggle"));
  report(F("+/- brightness | S status | ? menu"));
  report(F("Select 4-8 to immediately override current song."));
}
void printStatus(Stream& out) {
  out.print(F("selected="));out.print(selected+4);
  out.print(F(" playing="));out.print(playing);
  out.print(F(" mode="));out.print(autoMode?F("AUTO"):F("MANUAL"));
  out.print(F(" lights="));out.print(lights);
  out.print(F(" sensor="));out.print(USE_SONAR?F("SONAR"):F("PIR"));
  out.print(F(" brightness="));out.println(brightness);
}
void status(){printStatus(BT);printStatus(Serial);}
void command(char c) {
  int8_t n=songCommand(c);
  if(n>=0){startSong(uint8_t(n));return;}
  if(c>='a'&&c<='z')c-='a'-'A';
  switch(c){
    case '1':manualLed=true;lights=true;if(!playing)outputLights(brightness);report(F("LED ON (idle)"));break;
    case '2':manualLed=false;if(!playing)outputLights(0);report(F("LED OFF (idle)"));break;
    case '3':case '?':menu();break;
    case 'P':startSong(selected);break;
    case 'X':autoMode=false;stopSong();report(F("STOPPED; manual mode. M enables motion."));break;
    case 'M':autoMode=!autoMode;report(autoMode?F("AUTO motion"):F("MANUAL mode"));break;
    case 'L':lights=!lights;if(!playing)outputLights(manualLed?brightness:0);else if(!lights)outputLights(0);report(lights?F("LIGHTS ON"):F("LIGHTS OFF"));break;
    case '+':brightness=brightness>235?255:brightness+20;if(!playing)outputLights(manualLed?brightness:0);status();break;
    case '-':brightness=brightness<20?0:brightness-20;if(!playing)outputLights(manualLed?brightness:0);status();break;
    case 'S':status();break;
    case '\r':case '\n':case ' ':break;
    default:report(F("Unknown command. Send ? for menu."));break;
  }
}
bool readMotion(uint32_t now) {
  if(!USE_SONAR)return digitalRead(PIR)==HIGH;
  if(uint32_t(now-lastSonar)<100)return sonarNear;
  lastSonar=now;
  digitalWrite(SONAR_TRIG,LOW);delayMicroseconds(2);
  digitalWrite(SONAR_TRIG,HIGH);delayMicroseconds(10);digitalWrite(SONAR_TRIG,LOW);
  // Bounded echo wait: maximum 25 ms; no echo is treated as not near.
  unsigned long us=pulseIn(SONAR_ECHO,HIGH,25000UL);
  sonarNear=proximityNear(us,sonarNear);
  return sonarNear;
}
void setup(){
  pinMode(SPEAKER,OUTPUT);pinMode(MUSIC_LED,OUTPUT);pinMode(STATUS_LED,OUTPUT);pinMode(PIR,INPUT);
  if(USE_SONAR){pinMode(SONAR_TRIG,OUTPUT);digitalWrite(SONAR_TRIG,LOW);pinMode(SONAR_ECHO,INPUT);}
  stopSong();Serial.begin(9600);BT.begin(9600);bootAt=millis();
  report(USE_SONAR?F("Ready. Send ? for menu. SONAR mode."):F("Ready. Send ? for menu. PIR warming up."));
}
void loop(){
  // Bounded reads keep playback responsive; UART output can briefly block.
  for(uint8_t i=0;i<8&&BT.available();++i)command(char(BT.read()));
  for(uint8_t i=0;i<8&&Serial.available();++i)command(char(Serial.read()));
  uint32_t now=millis();tickMusic(now);
  bool high=readMotion(now);
  if(motionTrigger(autoMode,now-bootAt>=WARMUP_MS,high,previousMotion,playing,motionSeen,now,lastMotion,COOLDOWN_MS)){
    motionSeen=true;lastMotion=now;startSong(selected);
  }
  previousMotion=high;
}
