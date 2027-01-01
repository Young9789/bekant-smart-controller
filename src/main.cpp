#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>
Adafruit_SSD1306 oled(128,64,&Wire,-1);
Preferences prefs;
const int pins[]={32,33,25,26};
const char* keys[]={"M1","M2"};
int height=720, preset[]={720,1100}, target=0;
bool storage;
struct Button {bool raw,down; uint32_t change,start;};
Button b[4]={};
String status="READY";
void draw();
#include "DeskWifi.h"
void draw(){
  oled.clearDisplay();
  oled.setCursor(0,0); oled.setTextSize(1);
  oled.print(address.length() ? "SIM "+address : String("SIM  WiFi offline"));
  oled.setCursor(0,16); oled.setTextSize(2);
  oled.printf("%d.%d cm",height/10,height%10);
  oled.setTextSize(1); oled.setCursor(0,40);
  oled.printf("M1:%d   M2:%d",preset[0],preset[1]);
  oled.setCursor(0,54); oled.print(status);
  oled.display();
  Serial.printf("%d mm  %s\n",height,status.c_str());
}
void setup(){
  Serial.begin(115200);
  for(int pin:pins) pinMode(pin,INPUT_PULLUP);
  storage=prefs.begin("desk-sim",false);
  if(storage) for(int i=0;i<2;i++) preset[i]=prefs.getInt(keys[i],preset[i]);
  Wire.begin(21,22);
  if(!oled.begin(SSD1306_SWITCHCAPVCC,0x3C)) while(true) delay(1000);
  oled.setTextColor(SSD1306_WHITE);
  draw();
  startNetwork();
}
void loop(){
  static uint32_t last=0;
  uint32_t now=millis();
  bool dirty=false;
  for(int i=0;i<4;i++){
    Button &k=b[i];
    bool pressed=digitalRead(pins[i])==LOW;
    if(pressed!=k.raw){k.raw=pressed;k.change=now;}
    if(k.down==k.raw || now-k.change<30) continue;
    k.down=k.raw; dirty=true;
    if(locked) continue;
    if(k.down){
      k.start=now; target=0;
      if(i<2) last=now-80;
      status=i<2?(i?"DOWN":"UP"):"HOLD 3s TO SAVE";
    }else if(i>=2){
      int j=i-2;
      if(now-k.start>=3000){
        if(storage && prefs.putInt(keys[j],height)==sizeof(int)){
          preset[j]=height; status=String(keys[j])+" SAVED";
        }else status="SAVE FAILED";
      }else{target=preset[j]; status=String(keys[j])+" RECALL";}
    }else status="STOP";
  }
  if(locked){
    locked=false;
    for(auto &key:b) locked |= key.down || key.raw;
    networkTick(); delay(3); return;
  }
  bool up=b[0].down,down=b[1].down;
  if(now-last>=80){
    last=now;
    int old=height;
    if(up||down){target=0; height=constrain(height+5*(int(up)-int(down)),650,1250);}
    else if(target){
      height+=constrain(target-height,-5,5);
      if(height==target){target=0;status="ARRIVED";dirty=true;}
    }
    dirty|=old!=height;
  }
  if(dirty) draw();
  networkTick();
  delay(3);
}
