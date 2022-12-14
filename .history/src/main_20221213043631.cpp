
//#include <Arduino.h>

#define ETH_CLK_MODE    ETH_CLOCK_GPIO17_OUT
#define ETH_PHY_POWER   5

#include "pixel.hpp"
#include "artnetStream.hpp"
#include "WebServerSetup.hpp"

//Libs
#include <WebServer.h>  // standard library
//#include <FastLED.h>

//Header files
#include <sd_card.hpp>

int ServerState = 2;  // 0 = softAP //1 = wifi //Etherne = off
int modeState = 0; 



//
uint32_t record_duration2=0;
File myFile;


//Timers
uint32_t MODEdebug = 0; // Milliseconds. run through state machine once a second to print 

/*********** Function declaration ***********/
void stateMachine();

void setup() {
  Serial.begin(115200);
  delay(500);
  WebServerSetup::setup_wireless(ServerState);  //Serverstate:   0 = AP, 1 = WiFi, 2 = off
  SD_card::setup_SD_MMC();
  WebServerSetup::setup_pins();  
  Pixel::setup();
  ArtnetStream::setup();
  //disableCore0WDT(); //related to artnet¨

   myFile=SD_MMC.open("/filename",FILE_WRITE);

}

void loop() {
  WebServerSetup::HandleClient();     // keeps webserver alive
  stateMachine(); 
}

void stateMachine(){
switch (WebServerSetup::MODE) {
    case 0:
      {
        //Serial.println("CASE 0"); //Off
        break;
      }
    case 1:
      {
        //Serial.println("CASE 1"); //Art
        ArtnetStream::loop();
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
      Serial.print("CASE: "+ WebServerSetup::MODE);
    }
  }





/*
void initRecord(){

  if(sd_card_present){  
      artnet.startArtnetrecord(myFile);
    }       

      //Just The Test // Write to function
    int countRec = 0;
    while (countRec < 400){
    artnet.readFrameRecord();
    countRec++;
    }
  artnet.stopArtnetRecord();
  //myFile.close();   // important?  Doesn't seem like it!!
}
*/
