
#include <ETH.h>
#include <ESPmDNS.h>
#include <WebServer.h>  // standard library
#include "HTML_CSS_JS.h"   // .h file that stores html page code

//#include "Webserver.cpp"

//Header files
//#include <artnet_task.h>
#include <sd_card.h>


/*********** Pin definition ***********/
#define PIN_LED 33  

#define ETH_CLK_MODE    ETH_CLOCK_GPIO17_OUT
#define ETH_PHY_POWER   5

/*********** Network credentials ***********/


//The following has to be adapted to your specifications


class WebServerSetup {         // The class
  public:             // Access specifier
   
   static bool ButtonArtnet;
    static bool ButtonLED;
    static int MODE;
    static bool eth_connected;
      
   /* static uint8_t * a(void);
    static void b(void);
    static void c(void);*/
    static int setup_wireless(int state);
    static void setup_pins();
    static void getRSSI();
    static void HandleClient();
    //static void UpdateSlider();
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

