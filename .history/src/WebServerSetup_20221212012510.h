/*********** WebServer Functionsa ***********/
int setup_wireless(int state);
void setup_pins();
void getRSSI();
void HandleClient();
void Art();

/*********** WebServer Variables ***********/
extern bool ButtonArtnet;
extern bool ButtonLED;
extern int MODE;
extern int eth_connected;

