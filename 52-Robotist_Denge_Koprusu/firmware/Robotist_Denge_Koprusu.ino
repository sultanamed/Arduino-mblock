/* Robotist Denge Koprusu — Uno, 4x4 matrix keypad, joystick and buzzer.
 * Hardware assumptions: 8 passive keypad conductors on D4,D5,D6,D7,D8,D9,D11,D13 in ANY order;
 * LCD is not required: the mBlock screen guides keypad calibration.
 * An optional PCF8574 LCD is auto-detected (RS=P0,RW=P1,E=P2,BL=P3,D4..D7=P4..P7), SDA=A4,SCL=A5.
 * D10 buzzer signal defaults to a directly-drivable LOW-CURRENT PASSIVE PIEZO.
 * Unknown active/magnetic sounders are NOT validated by this firmware/configuration.
 * Never flashed/tested on the user's board during generation.
 * No external libraries: Arduino Wire and EEPROM only.
 * Native mBlock Upload Mode Broadcast topic "apt", 115200 baud.
 * Joystick VRx=A0, VRy=A1 unused, SW not connected. D11 remains keypad.
 * B0..B3 controls warning cadence, never physical loudness. No blocking loop delays.
 */
#include <Arduino.h>
#include <Wire.h>
#include <EEPROM.h>

#ifndef ROBOTIST_BUZZER_MODE
#define ROBOTIST_BUZZER_MODE 1 // 0=disabled, 1=passive piezo, 2=external active driver
#endif
const uint8_t KEY_PINS[8]={4,5,6,7,8,9,11,13};
const uint8_t BUZZER_PIN=10;
const uint8_t JOYSTICK_X_PIN=A0;
const int8_t JOYSTICK_DIRECTION=1; // Change to -1 only if the mounted X axis is reversed.
const int JOYSTICK_NEUTRAL=120, JOYSTICK_TRIGGER=200;
const uint32_t JOYSTICK_REPEAT_MS=350;
const char KEY_ORDER[]="123A456B789C*0#D";
const uint16_t NO_KEY=0xffff, MANY_KEYS=0xfffe;
const uint32_t KEY_DEBOUNCE_MS=25, LINK_TIMEOUT_MS=1800;
const uint8_t QUEUE_SIZE=16;
const uint32_t MAP_MAGIC=0x524b5031UL;
const uint8_t MAP_VERSION=2; // Pin-set revision: v1 maps must be learned again.

struct KeyDebounce {
  uint16_t candidate,stable;
  uint32_t changedAt;
  bool armed;
  void begin(uint16_t raw,uint32_t now){candidate=stable=raw;changedAt=now;armed=(raw==NO_KEY);}
  bool update(uint16_t raw,uint32_t now){
    if(raw!=candidate){candidate=raw;changedAt=now;}
    if(candidate==stable || uint32_t(now-changedAt)<KEY_DEBOUNCE_MS)return false;
    stable=candidate;
    if(stable==NO_KEY){armed=true;return false;}
    if(stable==MANY_KEYS){armed=false;return false;}
    if(!armed)return false;
    armed=false;return true;
  }
} keys;

struct JoystickSteps {
  int center=512;
  int8_t held=0;
  bool armed=false;
  uint32_t lastStep=0;
  void calibrate(int *samples,uint8_t count){
    for(uint8_t i=1;i<count;i++){int x=samples[i];uint8_t j=i;while(j && samples[j-1]>x){samples[j]=samples[j-1];j--;}samples[j]=x;}
    int median=samples[count/2];
    // A stick held far from centre during boot must not become the new centre.
    center=(median>=384 && median<=640 && samples[count-1]-samples[0]<=40)?median:512;
    held=0;armed=false;lastStep=0;
  }
  char update(int raw,uint32_t now,bool enabled){
    if(!enabled){held=0;armed=false;return 0;}
    int delta=(raw-center)*JOYSTICK_DIRECTION;
    if(delta>=-JOYSTICK_NEUTRAL && delta<=JOYSTICK_NEUTRAL){held=0;armed=true;return 0;}
    if(!armed)return 0;
    int8_t direction=delta>=JOYSTICK_TRIGGER?1:(delta<=-JOYSTICK_TRIGGER?-1:0);
    if(!direction)return 0;
    if(direction!=held){held=direction;lastStep=now;return direction>0?'>':'<';}
    if(uint32_t(now-lastStep)>=JOYSTICK_REPEAT_MS){lastStep=now;return direction>0?'>':'<';}
    return 0; // At most one queued step per scan, never a catch-up burst.
  }
} joystick;

struct StoredMap{uint32_t magic;uint8_t version,count;uint16_t pairs[16];uint16_t crc;};
StoredMap keymap;
bool calibrated=false,calibrating=false,bootWindow=true;
uint8_t calibrationIndex=0;
uint32_t bootStarted=0,heldSince=0;

uint16_t crc16(const uint8_t *p,uint8_t length){
  uint16_t crc=0xffff;
  while(length--){crc^=*p++;for(uint8_t b=0;b<8;b++)crc=(crc&1)?(crc>>1)^0xa001:crc>>1;}
  return crc;
}
// mBlock inserts declarations before StoredMap. Keep the public signatures on primitive types.
uint16_t mapCRC(uint8_t version,uint8_t count,const uint16_t *pairs){
  uint8_t data[34];data[0]=version;data[1]=count;
  for(uint8_t i=0;i<16;i++){data[2+i*2]=pairs[i]&255;data[3+i*2]=pairs[i]>>8;}
  return crc16(data,sizeof(data));
}
bool validMatrix(const uint16_t *pairs){
  uint8_t adjacency[8]={0},degree[8]={0};int8_t sides[8];
  for(uint8_t i=0;i<8;i++)sides[i]=-1;
  for(uint8_t i=0;i<16;i++){
    uint8_t a=pairs[i]>>8,b=pairs[i]&255;
    if(a>=b || b>=8 || (adjacency[a]&(1<<b)))return false;
    adjacency[a]|=1<<b;adjacency[b]|=1<<a;degree[a]++;degree[b]++;
  }
  for(uint8_t i=0;i<8;i++)if(degree[i]!=4)return false;
  sides[0]=0;
  for(uint8_t pass=0;pass<8;pass++)for(uint8_t a=0;a<8;a++)if(sides[a]>=0){
    for(uint8_t b=0;b<8;b++)if(adjacency[a]&(1<<b)){
      if(sides[b]<0)sides[b]=1-sides[a];
      else if(sides[b]==sides[a])return false;
    }
  }
  uint8_t left=0,right=0;
  for(uint8_t i=0;i<8;i++){if(sides[i]==0)left++;else if(sides[i]==1)right++;else return false;}
  return left==4 && right==4;
}
bool loadMap(){
  EEPROM.get(0,keymap);
  return keymap.magic==MAP_MAGIC && keymap.version==MAP_VERSION && keymap.count==16 && keymap.crc==mapCRC(keymap.version,keymap.count,keymap.pairs) && validMatrix(keymap.pairs);
}
void saveMap(){
  keymap.magic=MAP_MAGIC;keymap.version=MAP_VERSION;keymap.count=16;keymap.crc=mapCRC(keymap.version,keymap.count,keymap.pairs);
  uint32_t invalid=0;EEPROM.put(0,invalid); // Commit marker written last.
  const uint8_t *bytes=(const uint8_t*)&keymap;
  for(uint8_t i=4;i<sizeof(StoredMap);i++)EEPROM.update(i,bytes[i]);
  EEPROM.put(0,keymap.magic);
}
uint32_t newBootId(){
  uint32_t counter,inverse,magic;EEPROM.get(64,magic);EEPROM.get(68,counter);EEPROM.get(72,inverse);
  if(magic!=0x52425431UL || inverse!=~counter)counter=0;
  counter++;if(!counter)counter=1;
  EEPROM.put(64,uint32_t(0));EEPROM.put(68,counter);EEPROM.put(72,uint32_t(~counter));EEPROM.put(64,uint32_t(0x52425431UL));
  return counter;
}

// Scan every unordered conductor pair; no manufacturer row/column order assumed.
uint16_t scanKey(){
  uint16_t found=NO_KEY;
  for(uint8_t a=0;a<8;a++){
    digitalWrite(KEY_PINS[a],LOW);pinMode(KEY_PINS[a],OUTPUT);delayMicroseconds(4);
    for(uint8_t b=a+1;b<8;b++)if(digitalRead(KEY_PINS[b])==LOW){
      uint16_t pair=(uint16_t(a)<<8)|b;
      if(found!=NO_KEY && found!=pair){pinMode(KEY_PINS[a],INPUT_PULLUP);return MANY_KEYS;}
      found=pair;
    }
    pinMode(KEY_PINS[a],INPUT_PULLUP);
  }
  return found;
}

// Self-contained HD44780-over-PCF8574 driver for the common backpack mapping.
uint8_t lcdAddress=0;bool lcdFound=false;char lcdRows[2][17]={{0},{0}};
void lcdExp(uint8_t v){if(!lcdFound)return;Wire.beginTransmission(lcdAddress);Wire.write(v|8);Wire.endTransmission();}
void lcdNibble(uint8_t v){lcdExp(v);lcdExp(v|4);delayMicroseconds(1);lcdExp(v&~4);delayMicroseconds(40);}
void lcdByte(uint8_t v,bool data){lcdNibble((v&0xf0)|(data?1:0));lcdNibble(((v<<4)&0xf0)|(data?1:0));}
bool lcdProbe(uint8_t address){Wire.beginTransmission(address);return Wire.endTransmission()==0;}
void lcdInit(){
  Wire.begin();Wire.setClock(100000);
  const uint8_t common[]={0x27,0x3f};
  for(uint8_t i=0;i<2 && !lcdAddress;i++)if(lcdProbe(common[i]))lcdAddress=common[i];
  for(uint8_t a=0x20;a<=0x27 && !lcdAddress;a++)if(lcdProbe(a))lcdAddress=a;
  for(uint8_t a=0x38;a<=0x3f && !lcdAddress;a++)if(lcdProbe(a))lcdAddress=a;
  lcdFound=lcdAddress!=0;if(!lcdFound)return;
  delay(40);lcdNibble(0x30);delay(5);lcdNibble(0x30);delayMicroseconds(150);lcdNibble(0x30);lcdNibble(0x20);
  lcdByte(0x28,false);lcdByte(0x0c,false);lcdByte(0x06,false);lcdByte(0x01,false);delay(2);
}
void lcdLine(uint8_t row,const char *text){
  if(row>1)return;char clean[17];uint8_t i=0;
  for(;i<16 && text[i];i++)clean[i]=(text[i]>=32 && text[i]<=126)?text[i]:'?';
  while(i<16)clean[i++]=' ';clean[16]=0;
  if(!memcmp(lcdRows[row],clean,17))return;
  memcpy(lcdRows[row],clean,17);
  if(lcdFound){lcdByte(0x80|(row?0x40:0),false);for(uint8_t j=0;j<16;j++)lcdByte(clean[j],true);}
}

uint32_t bootId=0,issuedSeq=0;
struct KeyEvent{uint32_t seq;char key;};
KeyEvent queue_[QUEUE_SIZE];uint8_t qHead=0,qSize=0;
bool linkActive=false,overflowed=false,soundEnabled=true,ringBaseline=false;
uint32_t lastPcAt=0,lastHeartbeat=0,lastEventAt=0,lastRing=0;
uint8_t ringPhase=0;uint32_t ringAt=0;
uint8_t warningLevel=0;bool warningOn=false;uint32_t warningAt=0;

uint16_t warningPeriod(uint8_t level){return level==1?700:(level==2?380:180);}
uint8_t warningDuration(uint8_t level){return level==1?60:(level==2?70:85);}
void toneOff(){noTone(BUZZER_PIN);digitalWrite(BUZZER_PIN,LOW);ringPhase=0;warningOn=false;}
void setWarning(uint8_t level){
  if(!soundEnabled || ROBOTIST_BUZZER_MODE==0)level=0;
  if(level==warningLevel)return;
  warningLevel=level;warningOn=false;warningAt=millis()-warningPeriod(level);
  if(!ringPhase){noTone(BUZZER_PIN);digitalWrite(BUZZER_PIN,LOW);}
}
void startRing(){
  if(!soundEnabled || ROBOTIST_BUZZER_MODE==0)return;
  ringPhase=1;ringAt=millis();warningOn=false;
  if(ROBOTIST_BUZZER_MODE==1)tone(BUZZER_PIN,988);else digitalWrite(BUZZER_PIN,HIGH);
}
void updateRing(uint32_t now){
  if(!soundEnabled || ROBOTIST_BUZZER_MODE==0){warningLevel=0;toneOff();return;}
  if(ringPhase){
  if(ringPhase==1 && uint32_t(now-ringAt)>=110){
    ringPhase=2;ringAt=now;
    if(ROBOTIST_BUZZER_MODE==1)tone(BUZZER_PIN,659);
  }else if(ringPhase==2 && uint32_t(now-ringAt)>=140){toneOff();warningAt=now;}
  return; // Success ring has priority over the cadence warning.
  }
  if(!warningLevel)return;
  if(warningOn && uint32_t(now-warningAt)>=warningDuration(warningLevel)){
    noTone(BUZZER_PIN);digitalWrite(BUZZER_PIN,LOW);warningOn=false;
  }
  if(!warningOn && uint32_t(now-warningAt)>=warningPeriod(warningLevel)){
    warningOn=true;warningAt=now;
    if(ROBOTIST_BUZZER_MODE==1)tone(BUZZER_PIN,880);else digitalWrite(BUZZER_PIN,HIGH);
  }
}

void broadcastValue(const char *value){
  uint8_t len=strlen(value);if(len>36)return;
  uint8_t h[]={0xff,0x55,uint8_t(9+len),0,1,0x46,2,3,'a','p','t',len};
  Serial.write(h,sizeof(h));Serial.write((const uint8_t*)value,len);Serial.write((uint8_t)13);Serial.write((uint8_t)10);
}
void callOK(){const uint8_t reply[]={0xff,0x55,4,0,1,0x46,3,13,10};Serial.write(reply,sizeof(reply));}
void heartbeat(){
  char value[27];snprintf(value,sizeof(value),"H%010lu%010lu%u%u%u%c",(unsigned long)bootId,(unsigned long)issuedSeq,
    unsigned(calibrated && !calibrating && !bootWindow),unsigned(lcdFound),unsigned(overflowed),calibrating?KEY_ORDER[calibrationIndex]:'-');
  broadcastValue(value);
}
void ready(){char value[23];snprintf(value,sizeof(value),"R%010lu%010lu",(unsigned long)bootId,(unsigned long)issuedSeq);broadcastValue(value);}
void sendHead(){if(!qSize)return;char value[24];KeyEvent &v=queue_[qHead];snprintf(value,sizeof(value),"K%010lu%010lu%c",(unsigned long)bootId,(unsigned long)v.seq,v.key);broadcastValue(value);lastEventAt=millis();}
void flushTransport(){qHead=qSize=0;linkActive=false;ringBaseline=false;warningLevel=0;toneOff();joystick.held=0;joystick.armed=false;}
void enqueue(char key){
  if(!linkActive)return;
  if(qSize==QUEUE_SIZE){overflowed=true;flushTransport();lcdLine(0,"BAGLANTI YENILE");lcdLine(1,"Tuslari birak");return;}
  uint8_t pos=(qHead+qSize)%QUEUE_SIZE;queue_[pos].seq=++issuedSeq;queue_[pos].key=key;qSize++;
  if(qSize==1)sendHead();
}
bool parseU32(const char *s,uint32_t &out){
  out=0;for(uint8_t i=0;i<10;i++){if(s[i]<'0'||s[i]>'9')return false;uint8_t d=s[i]-'0';if(out>429496729UL || (out==429496729UL && d>5))return false;out=out*10+d;}return true;
}
void processValue(const char *v,uint8_t len){
  uint32_t id,seq;
  if(len==11 && v[0]=='S' && parseU32(v+1,id) && id==bootId){
    if(!calibrated || calibrating || bootWindow)return;
    flushTransport();overflowed=false;linkActive=true;lastPcAt=millis();ready();return;
  }
  if(len==21 && v[0]=='A' && parseU32(v+1,id) && parseU32(v+11,seq) && id==bootId && linkActive){
    lastPcAt=millis();if(qSize && queue_[qHead].seq==seq){qHead=(qHead+1)%QUEUE_SIZE;qSize--;if(qSize)sendHead();}return;
  }
  if(!linkActive || calibrating || bootWindow)return;
  if(len==2 && v[0]=='B' && v[1]>='0' && v[1]<='3'){
    lastPcAt=millis();setWarning(v[1]-'0');return;
  }
  if(len>=2 && len<=18 && v[0]=='L' && (v[1]=='0'||v[1]=='1')){lastPcAt=millis();lcdLine(v[1]-'0',v+2);return;}
  if(len==13 && v[0]=='U' && (v[1]=='0'||v[1]=='1') && v[2]>='0' && v[2]<='9' && parseU32(v+3,seq)){
    lastPcAt=millis();soundEnabled=v[1]=='1';if(!soundEnabled){warningLevel=0;toneOff();}
    if(!ringBaseline){lastRing=seq;ringBaseline=true;}
    else if(seq!=lastRing && uint32_t(seq-lastRing)<0x80000000UL){lastRing=seq;startRing();}
    return;
  }
}

struct FrameParser{
 uint8_t state=0,length=0,used=0;uint8_t data[48];uint32_t started=0;
 void feed(uint8_t c,uint32_t now){
   if(state && uint32_t(now-started)>100)state=0;
   if(state==0){if(c==0xff){state=1;started=now;}return;}
   if(state==1){if(c==0x55)state=2;else state=(c==0xff)?1:0;return;}
   if(state==2){if(c<4||c>sizeof(data)){state=0;return;}length=c;used=0;state=3;return;}
   data[used++]=c;if(used<length)return;state=0;
   // Payload: idx,action,device,type,nlen,topic,vlen,value.
   if(length<9 || data[1]!=1 || data[2]!=0x46 || data[3]!=2 || data[4]!=3)return;
   if(data[5]!='a'||data[6]!='p'||data[7]!='t')return;
   uint8_t n=data[8];if(n>36 || uint8_t(9+n)!=length)return;
   char value[37];memcpy(value,data+9,n);value[n]=0;
   for(uint8_t i=0;i<n;i++)if(value[i]<32 || value[i]>126)return;
   processValue(value,n);callOK();
 }
} parser;

void calibrationPrompt(){
  char row[17];snprintf(row,sizeof(row),"AYAR %02u: %c",unsigned(calibrationIndex+1),KEY_ORDER[calibrationIndex]);
  lcdLine(0,row);lcdLine(1,"BAS VE BIRAK");
}
void beginCalibration(){
  calibrating=true;calibrated=false;bootWindow=false;calibrationIndex=0;flushTransport();
  keymap.magic=0;keymap.version=MAP_VERSION;keymap.count=0;calibrationPrompt();
}
void keyPressed(uint16_t pair){
  if(bootWindow)return;
  if(calibrating){
    for(uint8_t i=0;i<calibrationIndex;i++)if(keymap.pairs[i]==pair){lcdLine(1,"AYNI TUS, TEKRAR");return;}
    keymap.pairs[calibrationIndex++]=pair;
    if(calibrationIndex==16){
      if(!validMatrix(keymap.pairs)){calibrationIndex=0;lcdLine(0,"AYAR GECERSIZ");lcdLine(1,"1 ILE YENIDEN");return;}
      saveMap();calibrated=true;calibrating=false;lcdLine(0,"TUSLAR HAZIR");lcdLine(1,"mBlock bekleniyor");
    }else calibrationPrompt();
    return;
  }
  for(uint8_t i=0;i<16;i++)if(keymap.pairs[i]==pair){
    if(!linkActive){char row[17];snprintf(row,sizeof(row),"TUS: %c",KEY_ORDER[i]);lcdLine(0,row);lcdLine(1,"mBlock bekleniyor");}
    enqueue(KEY_ORDER[i]);return;
  }
  lcdLine(0,"TUS TANINMADI");lcdLine(1,"Acilista bas tut");
}

void setup(){
  pinMode(BUZZER_PIN,OUTPUT);digitalWrite(BUZZER_PIN,LOW);
  for(uint8_t i=0;i<8;i++)pinMode(KEY_PINS[i],INPUT_PULLUP);
  Serial.begin(115200);bootId=newBootId();lcdInit();calibrated=loadMap();
  pinMode(JOYSTICK_X_PIN,INPUT);
  int centreSamples[17];for(uint8_t i=0;i<17;i++)centreSamples[i]=analogRead(JOYSTICK_X_PIN);
  joystick.calibrate(centreSamples,17);
  bootStarted=millis();keys.begin(scanKey(),bootStarted);
  if(!calibrated)beginCalibration();
  else{lcdLine(0,"ROBOTIST");lcdLine(1,"Ayar: tusu tut");}
}
void loop(){
  uint32_t now=millis();
  while(Serial.available()>0)parser.feed(Serial.read(),millis());
  // Handlers set lastPcAt/ringAt using millis(). Do not subtract those newer
  // timestamps from the stale time captured before processing serial input.
  now=millis();
  static uint32_t lastScan=0;
  if(uint32_t(now-lastScan)>=5){
    lastScan=now;uint16_t raw=scanKey();
    bool pressed=keys.update(raw,now);
    if(bootWindow){
      if(raw!=NO_KEY && raw!=MANY_KEYS){if(!heldSince)heldSince=now;else if(uint32_t(now-heldSince)>=2200)beginCalibration();}
      else heldSince=0;
      if(bootWindow && uint32_t(now-bootStarted)>=3000){bootWindow=false;lcdLine(0,"ROBOTIST HAZIR");lcdLine(1,"mBlock bekleniyor");}
    }else if(pressed)keyPressed(keys.stable);
    char step=joystick.update(analogRead(JOYSTICK_X_PIN),millis(),linkActive && calibrated && !calibrating && !bootWindow);
    if(step)enqueue(step);
  }
  // keyPressed()/sendHead() can also advance time and update lastEventAt.
  now=millis();
  if(linkActive && uint32_t(now-lastPcAt)>LINK_TIMEOUT_MS){flushTransport();lcdLine(0,"BAGLANTI KESILDI");lcdLine(1,"mBlock bekleniyor");}
  if(uint32_t(now-lastHeartbeat)>=400){lastHeartbeat=now;heartbeat();}
  if(qSize && uint32_t(now-lastEventAt)>=90)sendHead();
  updateRing(now);
}
