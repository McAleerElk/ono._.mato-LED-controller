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

int ServerState = 1;  // 0 = access point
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
  getRSSI(); //Get signal strength value
  stateMachine();
  HandleClient(); // keeps webserver alive
  //Art();
  stateMachine();
}


void stateMachine(){
switch (MODE) {
    case 0:
      {
        
        break;
      }
    case 1:
      {
        //artnet_node_loop();
        
      }
    case 2:
      {

      }
   case 3:
      {

      }  
   case 4:
      {

      } 
   case 5:
      {

      }  
    } 
  }