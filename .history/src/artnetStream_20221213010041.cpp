#include "artnetStream.hpp"
#include "pixel.hpp"

#define ETH_CLK_MODE    ETH_CLOCK_GPIO17_OUT
#define ETH_PHY_POWER   5


#define ARTNET_DEBUG
//#define USE_CONFIG


#include <ETH.h>
//#include <WebServer.h>
#include <ESPmDNS.h>
#include <ArtnetESP32.h>

// Enter a MAC address and IP address for your controller below.
// The IP address will be dependent on your local network:

IPAddress loacal_ip(169, 254, 1, 110);
IPAddress subnet(255, 255, 0, 0);
IPAddress gateway(0,0,0,0);

#define UNIVERSE_SIZE 170 //my setup is 170 leds per universe no matter if the last universe is not full.


ArtnetESP32 artnet;

void ArtnetStream::displayfunction()
{
  if (artnet.frameslues%100==0)
   Serial.printf("nb frames read: %d  nb of incomplete frames:%d lost:%.2f %%\n",artnet.frameslues,artnet.lostframes,(float)(artnet.lostframes*100)/artnet.frameslues);
   //here the buffer is the led array hence a simple FastLED.show() is enough to display the array
   Pixel::display();
}

bool eth_connected = false;

void WiFiEvent(WiFiEvent_t event)
{
  switch (event) {
    case ARDUINO_EVENT_ETH_START:
      Serial.println("ETH Started");
      //set eth hostname here
      ETH.setHostname("esp32-ethernet");
      break;
    case ARDUINO_EVENT_ETH_CONNECTED:
      Serial.println("ETH Connected");
      break;
    case ARDUINO_EVENT_ETH_GOT_IP:
      Serial.print("ETH MAC: ");
      Serial.print(ETH.macAddress());
      Serial.print(", IPv4: ");
      Serial.print(ETH.localIP());
      if (ETH.fullDuplex()) {
        Serial.print(", FULL_DUPLEX");
      }
      Serial.print(", ");
      Serial.print(ETH.linkSpeed());
      Serial.println("Mbps");
      eth_connected = true;
      break;
    case ARDUINO_EVENT_ETH_DISCONNECTED:
      Serial.println("ETH Disconnected");
      eth_connected = false;
      break;
    case ARDUINO_EVENT_ETH_STOP:
      Serial.println("ETH Stopped");
      eth_connected = false;
      break;
    default:
      break;
  }
}
  
void ArtnetStream::setup() {
  Serial.begin(115200);
  WiFi.onEvent(WiFiEvent);
  
  ETH.begin();

  delay(2000);

  #ifdef USE_COFIG
  if (!ETH.config(loacal_ip, gateway, subnet)) {
    Serial.println("STA Failed to configure");
  }
  #endif USE_COFIG

  if (MDNS.begin("esp32")) {
    Serial.println("MDNS responder started");
  }

  while (eth_connected == false){
    delay(1000);
  }

  artnet.setFrameCallback(&displayfunction); //set the function that will be called back a frame has been received
  
  uint8_t* leds = Pixel::getHandle();
  artnet.setLedsBuffer(leds); //set the buffer to put the frame once a frame has been received

  artnet.begin(NUM_LEDS,UNIVERSE_SIZE); //configure artnet
}

void ArtnetStream::loop() {
    if (eth_connected == true){
      artnet.readFrame(); //ask to read a full frame
    }
}
