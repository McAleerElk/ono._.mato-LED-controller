
#include <ETH.h>
#include <ESPmDNS.h>
#include <WebServer.h>  // standard library
#include "HTML_CSS_JS.h"   // .h file that stores html page code
#include <ArduinoJson.h>
//#include "Webserver.cpp"

//Header files
//#include <artnet_task.h>
//#include <sd_card.hpp>
#define PIN_LED 33  

/*********** Pin definition ***********/

/*********** Network credentials ***********/


//The following has to be adapted to your specifications


class WebServerSetup {         // The class
  public:             // Access specifier
   
    static bool ButtonArtnet;
    static bool ButtonLED;
    static int MODE;
    static bool eth_connected;
    
    static int setup_wireless(int state);
    static void setup_pins();
    static void getRSSI();
    static void HandleClient();
    static void ProcessButtonLED();
    static void SetMode(int mode);

    static StaticJsonDocument<300> doc; 

    static int IP1;
    static int IP2;
    static int IP3;
    static int IP4;

    static int gate1;
    static int gate1;
    static int gate1;
    static int gate1;

    static int route1;
    static int route2;
    static int route3;
    static int route4;

};


/*********** WebServer Functionsa ***********/
//int setup_wireless(int state);
//void setup_pins();
//void getRSSI();
//void HandleClient();
//void Art();
//void Artnetloop();
/*********** WebServer Variables ***********/
//extern bool ButtonArtnet;
//extern bool ButtonLED;
//extern int MODE;

