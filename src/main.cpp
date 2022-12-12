//Libs
#include <WebServer.h>  // standard library
//#include <ArtnetWifi.h>
#include <FastLED.h>

//Header files
#include <WebServerSetup.h>
//#include <artnet_task.h>
#include <sd_card.h>

int ServerState = 2;  // 0 = softAP //1 = wifi //Etherne = off
int modeState = 0; 

//Timers
uint32_t MODEdebug = 0; // Milliseconds. run through state machine once a second to print 

/*********** Function declaration ***********/
void stateMachine();

void setup() {
  Serial.begin(115200);
  setup_SD_MMC();
  setup_pins();  
  //disableCore0WDT(); //related to artnet
  setup_wireless(ServerState);  //Serverstate:   0 = AP, 1 = WiFi, 2 = off
  Serial.print("Skipping art-net");
  //artnet_setup();
  //Serial.println("Finished art_net Setup");
  //JustTheTest();
}


void loop() {

  HandleClient();     // keeps webserver alive
  
  stateMachine(); 
}


void stateMachine(){
switch (MODE) {
    case 0:
      {
        //Serial.println("CASE 0"); //Off
        break;
      }
    case 1:
      {
        //Serial.println("CASE 1"); //Art
        Artnetloop();
        FastLED.show();
        break;
      }
    case 2:
      {
        //Serial.println("CASE 2"); //DMX
        break;
      }
   case 3:
      {
        //Serial.println("CASE 3"); //Standalone 
        break;
      }  
   case 4:
      {
        //Serial.println("CASE 4"); //Playback
        break;
      } 
   case 5:
      {
        //Serial.println("CASE 5"); //Record
        break;
      }  
    } 

    if ((millis() - MODEdebug) >= 1000) 
    {
      MODEdebug = millis();
      Serial.print("CASE: "+ MODE);
    }
  }