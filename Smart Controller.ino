//IRremote version 1.0
#define BLYNK_TEMPLATE_ID "TMPL3YgeFhuOM"
#define BLYNK_TEMPLATE_NAME "Smart Operator"
#define BLYNK_AUTH_TOKEN "qCyYMab9u4u7CGnesN0sAtybXfdmdXOB"
#include <DHT.h>
#include <WiFi.h>
#include <IRrecv.h>
#include <Arduino.h>
#include <esp_system.h>
#include <Preferences.h>
#include <TM1637Display.h>
#include <IRremoteESP8266.h>
#include <BlynkSimpleEsp32.h>
char ssid[] = "Jameer";
char pass[] = "12345678"; 
#define com  32
#define l1   33  
#define l2   25  
#define l3   26  
#define sm   27  
#define buz  14 
#define led  13 
#define onB  21
#define tUpB 22  
#define tDownB 23  
#define DHTPIN 4  
#define receiver 5  
TM1637Display display(19,18);
// Clock, Data
int p=255,q=7,w,t,x;
String a ="OFF";
unsigned int r1;
bool b,c,d,e,f,g,h,i,j,k,l,m;
unsigned long cm,pm1,pm2,pm3,pm4,pm5,pm6,pm7,pm8;
Preferences rom;
TaskHandle_t Task1;
decode_results results;
DHT dht(DHTPIN, DHT11);
IRrecv irrecv (receiver);
const unsigned int i1 = 60000;
const unsigned long i2 = 3600000;
const unsigned long i3 = 300000;
const int i4 = 15000;
const int i5 = 5000;
const int i6 = 300;
const int i7 = 1000;
int i8 = 150;
const uint8_t degree[] = {
   SEG_A | SEG_B | SEG_G | SEG_F,
   SEG_A | SEG_F | SEG_E | SEG_D
};
const uint8_t son[] = {
   SEG_A | SEG_C | SEG_D | SEG_F | SEG_G,
   SEG_G,
   SEG_A | SEG_B| SEG_C | SEG_D | SEG_E | SEG_F,
   SEG_A | SEG_B| SEG_C | SEG_E | SEG_F
};
const uint8_t sof[] = {
   SEG_A | SEG_C | SEG_D | SEG_F | SEG_G,
   SEG_G,
   SEG_A | SEG_B| SEG_C | SEG_D | SEG_E | SEG_F,
   SEG_A | SEG_F| SEG_G | SEG_E
};
// Display full on
uint8_t fullon[] = {0xff,0xff,0xff,0xff};
// Off tone
int offtone[]={1500,2000,2500,3000,3500,4000};
// On tone
int ontone[]={1500,2000,2000,2300,2500,20000,2700,3000};
// WiFi,Blynk setup on core 0
void TaskCore0(void *pvParameters) {
   while (1) {
      if(Blynk.connected()) {
         Blynk.run();
      }
      else {
         if(WiFi.status() != WL_CONNECTED) {
            WiFi.begin(ssid, pass);
         }
         vTaskDelay(5000/portTICK_PERIOD_MS); 
         if(WiFi.status() == WL_CONNECTED) {
            Blynk.config(BLYNK_AUTH_TOKEN);
            Blynk.connect();
            Blynk.virtualWrite(V0,t);
            Blynk.virtualWrite(V1,x);
            Blynk.virtualWrite(V2,d);
            Blynk.virtualWrite(V3,h);
            Blynk.virtualWrite(V4,a);
         }
      }
      vTaskDelay(100/portTICK_PERIOD_MS);
   }
}
// power off
void poff() {
   Blynk.virtualWrite(V0,0);
   Blynk.virtualWrite(V1,x);
   Blynk.virtualWrite(V2,0);
   Blynk.virtualWrite(V3,0);
   Blynk.virtualWrite(V4,"OFF");
   rom.putUChar("rps",0);
   rom.end();
   display.clear();
   display.showNumberHexEx(0x0ff,0,true,3,0);
   for(t=0;t<6;t++) {
      ledcWriteTone(0,offtone[t]);
      delay(150);
      ledcWriteTone(0,0);
   }
   display.clear();
   delay(1000);
   esp_restart();
}
//fan speed
void fn() {
   display.clear();
   display.showNumberHexEx(0xf,0, false, 1);
   if(a=="OFF" || a=="HIGH") {
      digitalWrite(l3,HIGH);
      digitalWrite(l2,HIGH);
      digitalWrite(l1,LOW);
      display.showNumberDec(-1,false,2,1);
      a="LOW";
      Blynk.virtualWrite(V4,a);
   }
   else if(a=="LOW") {
      digitalWrite(l1,HIGH);
      digitalWrite(l3,HIGH);
      digitalWrite(l2,LOW);
      display.showNumberDec(-2,false,2,1);
      a="MEDIUM";
      Blynk.virtualWrite(V4,a);
   }
   else {
      digitalWrite(l2,HIGH);
      digitalWrite(l1,HIGH);
      digitalWrite(l3,LOW);
      display.showNumberDec(-3,false,2,1);
      a="HIGH";
      Blynk.virtualWrite(V4,a);
   }
   pm5 = cm;
   pm8 = cm;
   ledcWriteTone(0,2250);
   w=1;
   e=1;
   f=0;
}
//swim 
void sw() {
   if(h==0) {
      digitalWrite(sm,LOW);
      display.setSegments(son);
      h=1;
      Blynk.virtualWrite(V3,1);
   }
   else {
      digitalWrite(sm,HIGH);
      display.setSegments(sof);
      h=0;
      Blynk.virtualWrite(V3,0);
   }
   pm5 = cm;
   pm8 = cm;
   ledcWriteTone(0,1750);
   w=1;
   e=1;
   f=0;
}
// Room temp read
void rtemp() {
   t = dht.readTemperature();
   display.setSegments(degree,2,2);
   display.showNumberDec(t,false,2,0);
   Blynk.virtualWrite(V0,t);
}
// temp High
void temph() {
   ledcWriteTone(0,3000);
   if(x<=31){
      x++;
      w=1;
      rom.putUChar("rts",x);
      Blynk.virtualWrite(V1,x);
   }
   else {
      w=2;
      i8=100;
   }  
   pm8 = cm;
   pm5 = cm;
   e=1;
   f=1;
}
// temp Low
void templ() {
   ledcWriteTone(0,2000);
   if(x>=17) {
      x--;
      w=1;
      rom.putUChar("rts",x);
      Blynk.virtualWrite(V1,x);
   }
   else {
      w=2;
      i8=100;
   }
   pm8 = cm;
   pm5 = cm;
   e=1;
   f=1;
}
// POwer on / off 
BLYNK_WRITE(V5) {
   if(param.asInt()) {
      if(m==0) {
         m=1;
      }
      else {
         poff();
      }
   } 
}
// temp up
BLYNK_WRITE(V6) {
   if(param.asInt() && m==1)  {
      temph();
   }
}
// temp down
BLYNK_WRITE(V7) {
   if(param.asInt() && m==1)  {
      templ(); 
   }
}
// fan speed
BLYNK_WRITE(V8) {
   if(param.asInt()  && m==1)  {
      fn();
   }
}
// swim up
BLYNK_WRITE(V9) {
   if(param.asInt()  && m==1)  {
      sw();
   }
}
void setup() {
   pinMode(com,OUTPUT);
   digitalWrite(com,LOW);
   pinMode(sm,OUTPUT);
   digitalWrite(sm,HIGH);
   pinMode(l1,OUTPUT);
   digitalWrite(l1,HIGH);
   pinMode(l2,OUTPUT);
   digitalWrite(l2,HIGH);
   pinMode(l3,OUTPUT);
   digitalWrite(l3,HIGH);
   pinMode(onB,INPUT_PULLUP);
   pinMode(tUpB,INPUT_PULLUP);
   pinMode(tDownB,INPUT_PULLUP);
   dht.begin();
   rom.begin("storage", false);
   x=rom.getUChar("rts",24);
   m=rom.getUChar("rps",0);
   irrecv.enableIRIn();
   ledcSetup(0,5000,8);
   ledcAttachPin(buz,0);
   ledcSetup(9,5000,8);
   ledcAttachPin(led,9);
   display.setBrightness(7);
   // core 0 activate
   xTaskCreatePinnedToCore(
      TaskCore0, "Task 0", 8000, NULL, 1, &Task1, 0
   );
   delay(3000);
   // search for on
   while(m==0) {
      if(digitalRead(onB)==0) {
         while (digitalRead(onB)==0) {
               // do not nothing.
            }
            delay(1000);
            m=1;
      }
      if(irrecv.decode(&results)) {
         r1=results.value;
         if(r1==0xFCC || r1==0x7CC) {
            m=1;
         }
         irrecv.resume();
      }
   }
   f=1;
   e=1;
   rom.putUChar("rps",1);
   display.setSegments(fullon);
   for(t=0;t<8;t++) {
      ledcWriteTone(0,ontone[t]);
      delay(150);
      ledcWriteTone(0,0);
   }
   display.clear();
   fn();
   }
void loop() {
   //timer
   cm = millis();
   // power off button
   if(digitalRead(onB)==0 && i==0) {
      i=1;  
   }
   if(i==1 && digitalRead(onB)==1) {
      i=0;
      poff();
   }
   // temp up button
   if(digitalRead(tUpB)==0 && j==0) {
      j=1;
      pm7 = cm;
   }
   if(j==1 && digitalRead(tUpB)==1) {
      j=0;
      cm = millis();
      // Long press action
      if(cm - pm7 >= i7) {
         fn();
      }
      // Short press action
      else {
         temph();
      }
   }
   // temp down button
   if(digitalRead(tDownB)==0 && k==0) {
      k=1;
      pm7 = cm;
   }
   if(k==1 && digitalRead(tDownB)==1) {
      k=0;
      cm = millis();
      // Long press action
      if(cm - pm7 >= i7) {
         sw();
      }
      // Short press action
      else {
         templ();
      }
   }
   // ir read
   if(irrecv.decode(&results)) {
      if(r1!=results.value) {
         r1=results.value;
         // power off
         if(r1==0xFCC || r1==0x7CC) {
            poff();
         }
         // temp up
         else if(r1==0xFE2 || r1==0x7E2) {
            temph();
         }
         // temp down
         else if(r1==0xFE6 || r1==0x7E6) {
            templ();
         }
         // swim on/off
         else if(r1==0xFCE || r1==0x7CE) {
            sw();
         }
         // fan speed
         else if(r1==0xFC3 || r1==0x7C3) {
            fn();
         }
         // bright of led & display
         else if(r1==0xFE1 || r1==0x7E1) {
            q--;
            if(q<0) {
               q=7;
            }
            display.setBrightness(q);
            p=map(q,0,7,35,255);
            rtemp();
            if(d==1) {
               ledcWrite(9,p);
            }
            pm4 = cm;
            pm8 = cm;
            ledcWriteTone(0,2750);
            w=1;
            e=0;
            f=0;
         }
      }
      irrecv.resume();
   }
   // set temp blink on
   if(e==0 && cm - pm4 >= i4) {
      pm5 = cm;
      f=1;
      e=1;
   }
   // set temp blink off
   if(e==1 && cm - pm5 >= i5) {
      rtemp();
      pm4 = cm;
      e=0;
      f=0;
   }
   // tone off
   if(w!=0 && cm - pm8 >= i8) {
      ledcWriteTone(0,0);
      pm8 = cm;
      w--;
      if(w==1) {
         ledcWriteTone(0,2500);
         i8=150;
      }
   }
   //blink dis or led or both
   if((f==1 || (d==0 && b==0)) && cm - pm6 >= i6) {
      pm6 = cm;
      // dis temp blink
      if(f==1) {
         if (g==0) {
            display.setSegments(degree ,2,2);
            display.showNumberDec(x,false,2,0);
            g=1;
         }
         else {
            display.clear();
            g=0;
         }
      }
      // led blink
      if(d==0 && b==0) {
         if (l==0) {
            l=1;
            ledcWrite(9,p);
            Blynk.virtualWrite(V2,1);
         }
         else {
            l=0;
            ledcWrite(9,0);
            Blynk.virtualWrite(V2,0);
         }
      }
   }
   // com off active(temp)
   if(b==0 && t<=x) {
      digitalWrite(com,LOW);
      ledcWrite(9,0);
      pm1 = cm;
      b=1;
      d=0;
      Blynk.virtualWrite(V2,0);
   }
   // com on active(temp)
   if(b==1 && t>=x+2) {
      b=0;
   }
   // intrevel on(1h)
   if(d==1 && cm - pm2 >= i2) {
      digitalWrite(com,LOW);
      ledcWrite(9,0);
      pm3 = cm;
      c=1;
      d=0;
      Blynk.virtualWrite(V2,0);
   }
   // intervel off(5m)
   if(c==1 && cm - pm3 >= i3) {
      c=0;
   }
   // com on
   if(d==0 && b==0 && c==0) {
      if(cm - pm1 >= i1) {
         digitalWrite(com,HIGH);
         ledcWrite(9,p);
         pm2 = cm;
         d=1;
         Blynk.virtualWrite(V2,1);
      }
   }
}