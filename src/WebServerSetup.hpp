
#include <ETH.h>
#include <ESPmDNS.h>
#include <WebServer.h>  
#include "HTML_CSS_JS.h"   // .h file that stores html page code
#include <ArduinoJson.h>

/*********** Pin definition ***********/
#define PIN_LED 33  

class WebServerSetup {         // The class
  public:             // Access specifier
   
    static bool ButtonArtnet;
    static bool ButtonLED;
    static int MODE;
    static bool eth_connected;
    
    static void setupETH();
    static int setup_wireless(int state);
    static void printWifiStatus();

    static void setup_pins();
    static void getRSSI();
    static void HandleClient();
    static void ProcessButtonLED();
    static void SetMode(int mode);

    static StaticJsonDocument<300> doc; 

    static uint8_t IP1;
    static uint8_t IP2;
    static uint8_t IP3;
    static uint8_t IP4;

    static uint8_t gate1;
    static uint8_t gate2;
    static uint8_t gate3;
    static uint8_t gate4;

    static uint8_t route1;
    static uint8_t route2;
    static uint8_t route3;
    static uint8_t route4;

};
