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

int ServerState = 0;  // 0 = access point //1 = wifi
int modeState = 0; 
/*********** Function declaration ***********/
void stateMachine();

void setup() {
  // standard stuff here
  Serial.begin(115200);
  //JustTheTest();
  setupSD_MMC();
  pinInit();  
  //disableCore0WDT();
  APorWIFI(ServerState);  //Serverstate:   0 = AP, 1 = WiFi
  artnet_setup();
  Serial.println("Finished art_net Setup");
}

void loop() {
  getRSSI();          //Get signal strength value
  HandleClient();     // keeps webserver alive
  stateMachine(); 
}

void stateMachine(){
switch (MODE) {
    case 0:
      {
        Serial.print("CASE 0");
        break;
      }
    case 1:
      {
        Serial.print("CASE 0");
        //artnet_node_loop();
      }
    case 2:
      {
        Serial.print("CASE 0");
      }
   case 3:
      {
        Serial.print("CASE 0");
      }  
   case 4:
      {
        Serial.print("CASE 0");
      } 
   case 5:
      {
        Serial.print("CASE 0");
      }  
    } 
  }