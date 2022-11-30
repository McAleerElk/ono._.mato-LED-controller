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

/*
TaskHandle_t Task1;
//Master loop on core 0
void Task1code( void * parameter) {
  for(;;) {
    //Code for task 0 - infinite loop
   // (...)  
    if (ArtnetWifiBool==true){
      artnet.read();
    }
    // Now turn the LED off, then pause
    if (ArtnetWifiBool==false){
      for(int i=0;i<numLeds;i++)
        {
        leds[i] = CRGB::Black;
        }
      FastLED.show();
      }
  }
}
*/

void setup() {

  // standard stuff here
  Serial.begin(115200);
  allServerStuff();
  JustTheTest();
  setupSD_MMC();
  pinInit();
  disableCore0WDT();
  artnet_setup();

  APorWIFI(ServerState);  //Serverstate:   0 = AP, 1 = WiFi

  /*
  xTaskCreatePinnedToCore(
      Task1code, // Function to implement the task 
      "Task1", // Name of the task 
      10000,  // Stack size in words 
      NULL,  // Task input parameter 
      0,  // Priority of the task 
      &Task1,  // Task handle. 
      0); // Core where the task should run */
}

void loop() {

  getRSSI(); //Get signal strength value
  //Art(); //Artnet
  HandleClient(); // keeps webserver alive
  
  
}