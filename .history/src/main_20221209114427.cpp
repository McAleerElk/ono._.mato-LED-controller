//Libs
#include <WiFi.h>       // standard library
#include <WebServer.h>  // standard library
#include <ArtnetWifi.h>
#include <WiFiUdp.h>
#include <FastLED.h>

//Header files
#include <WebServerSetup.h>
#include <artnet_task.h>
#include <sd_card.h>

int ServerState = 1;  // 0 = access point //1 = wifi
int modeState = 0; 

//Timers
int STATEupdate = 0; 

/*********** Function declaration ***********/
void stateMachine();

void setup() {
  // standard stuff here
  Serial.begin(115200);
  //JustTheTest();
  setup_SD_MMC();
  setup_pins();  
  //disableCore0WDT();
  APorWIFI(ServerState);  //Serverstate:   0 = AP, 1 = WiFi
  artnet_setup();
  Serial.println("Finished art_net Setup");
}


void loop() {
  getRSSI();          //Get signal strength value
  HandleClient();     // keeps webserver alive

    if ((millis() - STATEupdate) >= 1000) 
    {
    STATEupdate = millis();
    stateMachine(); 
    }
}


void stateMachine(){
switch (MODE) {
    case 0:
      {
        Serial.println("CASE 0"); //Off
        break;
      }
    case 1:
      {
        Serial.println("CASE 1"); //Art
        break;
      }
    case 2:
      {
        Serial.println("CASE 2"); //DMX
        break;
      }
   case 3:
      {
        Serial.println("CASE 3"); //Standalone 
        break;
      }  
   case 4:
      {
        Serial.println("CASE 4"); //Playback
        break;
      } 
   case 5:
      {
        Serial.println("CASE 5"); //Record
        break;
      }  
    } 
  }