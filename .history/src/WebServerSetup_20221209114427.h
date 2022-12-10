int APorWIFI(int state);
void setup_pins();
void getRSSI();
void HandleClient();
void Art();

/*********** WebServer Variables ***********/
extern bool ButtonArtnet;
extern bool ButtonLED;
extern int MODE;


//void ArtnetSetup();

//Not used outside WebServerSetup.cpp
//void ProcessButton_0();
//void ProcessButton_1();
//void printWifiStatus();
//void SendWebsite();
//void SendXML();
//void UpdateSlider();

