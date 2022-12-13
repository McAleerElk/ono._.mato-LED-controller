
#include <ETH.h>
#include <ESPmDNS.h>
#include <WebServer.h>  // standard library
#include "HTML_CSS_JS.h"   // .h file that stores html page code


//#include "Webserver.cpp"
#include <sd_card.h>


//Header files
//#include <artnet_task.h>
#include <sd_card.h>

/*********** Network credentials ***********/

/*********** Pin definition ***********/
#define PIN_LED 33  

#define ETH_CLK_MODE    ETH_CLOCK_GPIO17_OUT
#define ETH_PHY_POWER   5

//The following has to be adapted to your specifications
extern bool ButtonArtnet;
extern bool ButtonLED;
extern int MODE;

class WebServerSetup {         // The class
  public:             // Access specifier
   /* static uint8_t * a(void);
    static void b(void);
    static void c(void);*/
    static int setup_wireless(int state);
    static void setup_pins();
    static void getRSSI();
    static void HandleClient();
    static void Art();
    static void Artnetloop();  
    static void UpdateSlider();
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

