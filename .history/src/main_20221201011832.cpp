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

int ServerState = 0;  // 0 = access point

void setup() {

  // standard stuff here
  Serial.begin(115200);
 
  Serial.println("HELLO");
  Serial.println("HELLO");
  Serial.println("HELLO");
  Serial.println("HELLO");
  delay(2000);
  JustTheTest();
    Serial.println("HELLO");
  Serial.println("HELLO");
  Serial.println("HELLO");
  Serial.println("HELLO");
  delay(2000);
  setupSD_MMC();
    Serial.println("HELLO");
  Serial.println("HELLO");
  Serial.println("HELLO");
  Serial.println("HELLO");
  delay(2000);
  pinInit();
    Serial.println("HELLO");
  Serial.println("HELLO");
  Serial.println("HELLO");
  Serial.println("HELLO");
  delay(2000);
  disableCore0WDT();
   Serial.println("HELLO");
  Serial.println("HELLO");
  Serial.println("HELLO");
  Serial.println("HELLO");
    delay(2000);
  artnet_setup();
   Serial.println("HELLO");
  Serial.println("HELLO");
  Serial.println("HELLO");
  Serial.println("HELLO");
    delay(2000);
  APorWIFI(ServerState);  //Serverstate:   0 = AP, 1 = WiFi
}

void loop() {

  getRSSI(); //Get signal strength value
  //Art(); //Artnet
  HandleClient(); // keeps webserver alive
  
  
}