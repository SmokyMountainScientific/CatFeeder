/*  catFeeder - original code lost
trying to recreate
display on GP0 SDA and GP1 SCL
two buttons, one on RUN, other on GP16
control pin on GP2
time determined by WiFi
*/

#include <WiFi.h>
#include <WiFiUDP.h>
#include <TimeLib.h>
#include "RPi_Pico_TimerInterrupt.h"
#include "RPi_Pico_ISR_Timer.h"
//#include <EEPROM.h>
#include <Adafruit_SSD1306.h>  // display
#define SSD1306_NO_SPLASH     // dont use adafruit splash screen

/////////////////// display ///////////////////
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels, was 32
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
RPI_PICO_Timer ITimer0(0);

 char pass[] = "J&Pat4989"; 
 char ssid[] = "ARRIS-8D41"; 
static const char ntpServerName[] = "us.pool.ntp.org";
int timeZone = -4;  // Eastern Daylight Time (USA)
unsigned long secsSince1900;

WiFiUDP Udp;
unsigned int localPort = 8700;  // local port to listen for UDP packets

//////////////// pin definitions /////////
int advanceButton = 16;      // button to advance feeder
//int SDApin = 0;
//int SCLpin = 1;
int controlPin = 2;
volatile bool advance = false;
int timeNow = 0;
bool bTimeSet = false;

volatile bool tick = false;
int tickNo = 0;
int s, m, h;
int dow; // day of week
#define TIMER0_INTERVAL_MS 1000

void advISR(){  //  interrupt service routine triggered when advanceButton pressed
  advance = true;
}

bool TimerHandler0(struct repeating_timer *t){
  (void) t;
  tick = true;
  return true;
}

void setup() {
  Serial.begin(115200);
   Wire.setSDA(0);
  Wire.setSCL(1);
  pinMode(controlPin, OUTPUT);
  digitalWrite(controlPin,HIGH);
  pinMode(advanceButton,INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(advanceButton),advISR,FALLING);

  if(!getWifiTime()){
      Serial.println("Wifi time not set");
      //setTemp = defaultTemp;
    } else checkDST();   // use current time to check if we are in daylight savings and adjust
    display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);
 setupDisplay();
//  display.display();  // command to show what is in memory?
  delay(200);
  showDisplay();
  if(ITimer0.attachInterruptInterval(TIMER0_INTERVAL_MS*1000,TimerHandler0))
    Serial.println("Starting Timer 0");
    else Serial.println("Problem Starting Timer 0");
}

void loop() {
  if(Serial.available()>0) readSerial();
  if(advance){  // if advance butto has been pressed
    advance = false;
    delay(100);
    if(digitalRead(advanceButton)==LOW){

     rotate();
    Serial.println("advance button pressed");
  }
  }

  if(tick){  // set true when timer isr triggered
  Serial.println("tick");
      s = second();  
    // update time every minute
    if(s == 0){
       m = minute();
       // update display
       showDisplay();
       if(m == 0) h = hour();
       timeNow = 60*h+m;

       if(timeNow == 0)
        daylightSavings(); // check to see if it is the day to change
      if(timeNow == 330){
        Serial.print("time: ");
        Serial.print(h);
        Serial.print(":");
        Serial.println(m);
        Serial.println("rotating on timer");
       rotate();  // turn feeder at 5:30 AM
      }
    }
    tick = false;
  }  // end of tick

}  // end of loop

void rotate(){
  Serial.println("sending control pin low");
  digitalWrite(controlPin,LOW);
  delay(500);
  digitalWrite(controlPin,HIGH);
  Serial.println("through rotation");
}
