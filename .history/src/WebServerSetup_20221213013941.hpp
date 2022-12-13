
#include ""

#include "Webserver.cpp"
#include <ETH.h>
#include <ESPmDNS.h>
#include <WebServer.h>  // standard library
#include "HTML_CSS_JS.h"   // .h file that stores html page code

//Header files
#include <WebServerSetup.h>
//#include <artnet_task.h>
#include <sd_card.h>

/*********** Network credentials ***********/

/*********** Pin definition ***********/
#define PIN_LED 33     

//The following has to be adapted to your specifications
extern bool ButtonArtnet;
extern bool ButtonLED;
extern int MODE;

class Pixel {         // The class
  public:             // Access specifier
    static uint8_t * a(void);
    static void b(void);
    static void c(void);
    int setup_wireless(int state);
    void setup_pins();
    void getRSSI();
    void HandleClient();
    void Art();
    void Artnetloop();  
};




/*********** WebServer Functionsa ***********/
int setup_wireless(int state);
void setup_pins();
void getRSSI();
void HandleClient();
void Art();
void Artnetloop();
/*********** WebServer Variables ***********/
extern bool ButtonArtnet;
extern bool ButtonLED;
extern int MODE;

