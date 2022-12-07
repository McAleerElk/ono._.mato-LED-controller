//Webserver
#include <WiFi.h>       // standard library
#include <WebServer.h>  // standard library
#include "SuperMon.h"   // .h file that stores html page code

//Header files
#include <WebServerSetup.h>
#include <artnet_task.h>
#include <sd_card.h>

//#define LOCAL_SSID "Apple Network da6ff7"
//#define LOCAL_PASS "jeanie18"
//#define LOCAL_SSID "McA"
//#define LOCAL_PASS "kodeneret"

#define LOCAL_SSID "TP-Link_44FD"
#define LOCAL_PASS "88713748"
#define AP_SSID "Hackspot" //   "Hackstage <•> HackSpot"
#define AP_PASS "023456789"

// start your defines for pins for sensors, outputs etc.
#define PIN_LED 33     //On board LED

/*********** WebServer Variables ***********/
int BitsA1 = 0;
float VoltsA0 = 0, VoltsA1 = 0;
int FanSpeed = 0;
bool ButtonLED = false;   // Formerly: LED0
bool ButtonArtnet;  // Formerly: ButtonArtnet
uint32_t SensorUpdate = 0;
int FanRPM = 0;
signed int rssi;              //signal intensity variable
const char* SSID_forXML;      //SSID name sent to webserver



char XML[2048];               // the XML array size needs to be bigger that your maximum expected size. 2048 is way too big for this example
char buf[32];                 // just some buffer holder for char operations
IPAddress Actual_IP;                    // variable for the IP reported when you connect to your homes intranet (during debug mode)
IPAddress PageIP(192, 168, 1, 1);       // definitions of your desired intranet created by the ESP32
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);
IPAddress ip; 
WebServer server(80);  // gotta create a server


/*        FUNCTIONS          */

//initialize pins
void pinInit(){
    // turn off led
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, ButtonLED);
}

// xxx
void UpdateSlider() {
  String t_state = server.arg("VALUE");
  // conver the string sent from the web page to an int
  FanSpeed = t_state.toInt();
  Serial.print("UpdateSlider"); Serial.println(FanSpeed);
  ledcWrite(0, FanSpeed);
  FanRPM = map(FanSpeed, 0, 255, 0, 2400);
  strcpy(buf, "");                      // i avoid strings at all caost, hence all the code to start with "" in the buffer and build a
  sprintf(buf, "%d", FanRPM);           // %d is signed interger
  sprintf(buf, buf);
  server.send(200, "text/plain", buf); //Send web page  // now send it back
}

// xxx
void ProcessButton_0() {
  ButtonLED = !ButtonLED;
  digitalWrite(PIN_LED, ButtonLED);
  //Serial.print("Button 0 "); Serial.println(ButtonLED);  
    if (ButtonLED) {
    server.send(200, "text/plain", "1"); //Send web page
    }
    else {
    server.send(200, "text/plain", "0"); //Send web page
    }
}

// xxx
void ProcessButton_1() {
  Serial.println("Button 1 press");
  ButtonArtnet = !ButtonArtnet;
  Serial.print("Button 1 "); 
  Serial.println(ButtonLED);
  server.send(200, "text/plain", ""); //Send web page
}

// code to send the main web page
void SendWebsite() 
{
  Serial.println("sending web page");
  server.send(200, "text/html", PAGE_MAIN);   // PAGE_MAIN is a large char defined in SuperMon.h
}

/************ VALUES TO WebServer ************/
void SendXML() 
{
  /************ Initialize XML ************/
  strcpy(XML, "<?xml version = '1.0'?>\n<Data>\n");

  /************ Append variables to XML ************/
    
  /************ Initialize XML ************/
  sprintf(buf, "<IP0>%d</IP0>\n", Actual_IP[0]);
  strcat(XML, buf);
  sprintf(buf, "<IP1>%d</IP1>\n", Actual_IP[1]);
  strcat(XML, buf);
  sprintf(buf, "<IP2>%d</IP2>\n", Actual_IP[2]);
  strcat(XML, buf);
  sprintf(buf, "<IP3>%d</IP3>\n", Actual_IP[3]);
  strcat(XML, buf);
  sprintf(buf, "<SSID>%s</SSID>\n", SSID_forXML); 
  strcat(XML, buf);
  sprintf(buf, "<RSSI>%d</RSSI>\n", rssi);
  strcat(XML, buf);

  // send V
  sprintf(buf, "<V0>%d.%d</V0>\n", (int) (VoltsA0), abs((int) (VoltsA0 * 10)  - ((int) (VoltsA0) * 10)));
  strcat(XML, buf);

  // send b
  sprintf(buf, "<B1>%d</B1>\n", BitsA1);
  strcat(XML, buf);
  // send Volts1
  sprintf(buf, "<V1>%d.%d</V1>\n", (int) (VoltsA1), abs((int) (VoltsA1 * 10)  - ((int) (VoltsA1) * 10)));
  strcat(XML, buf);



  /************ BUTTONS ************/

  // show ButtonLED status
  if (ButtonLED) 
  {strcat(XML, "<LED>1</LED>\n");}
  else 
  {strcat(XML, "<LED>0</LED>\n");}

  // show ARTNET status
  if (ButtonArtnet) 
  {strcat(XML, "<SWITCH>1</SWITCH>\n");}
  else 
  {strcat(XML, "<SWITCH>0</SWITCH>\n");}



    /************ Enclose XML & Send ************/
  strcat(XML, "</Data>\n");
  server.send(200, "text/xml", XML);
  //Serial.println(XML);   //print the XML code to the serial monitor   // Adjustment: use some te  xt editor to get the size then pad and adjust char XML[2048]; above
}

// I think I got this code from the wifi example
void printWifiStatus() {

  // print the SSID of the  network you're attached to:
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  // print your WiFi shield's IP address:
  ip = WiFi.localIP();
  Serial.print("IP Address: ");
  Serial.println(ip);

  // print the received signal strength:
  rssi = WiFi.RSSI();
  Serial.print("signal strength (RSSI):");
  Serial.print(rssi);
  Serial.println(" dBm");
  // print where to go in a browser:
  Serial.print("Open http://");
  Serial.println(ip);
}



// Get signal strength
 void getRSSI(){                           
    if ((millis() - SensorUpdate) >= 50) 
    {
    SensorUpdate = millis();
    rssi = WiFi.RSSI();   //Læser signalstyrke, som sendes til webserver
    }
 }

// Keeps webserver alive
 void HandleClient(){
  server.handleClient();
 }








// Start connection and initialize webserver




// Start wifi connection and initialize webserver
int APorWIFI (int state) {
  // if you have this #define USE_INTRANET,  you will connect to your home intranet, again makes debugging easier
  if (state == 1){
    Serial.println("starting server on WiFi");
    SSID_forXML = LOCAL_SSID; 
    WiFi.disconnect();
    WiFi.begin(LOCAL_SSID, LOCAL_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(200);
    Serial.print(".");
  }
  Serial.print("IP address: "); Serial.println(WiFi.localIP());
  Actual_IP = WiFi.localIP();
  state = 1;
  }

  if (state == 0){
    Serial.println("starting server as Acces Point");
      SSID_forXML = AP_SSID; 
      WiFi.disconnect(); 
      WiFi.softAP(AP_SSID, AP_PASS);
      delay(100);
      WiFi.softAPConfig(PageIP, gateway, subnet);
      delay(100);
      Actual_IP = WiFi.softAPIP();
      Serial.print("IP address: "); Serial.println(Actual_IP);
      state = 0;
  }
  
  printWifiStatus();

  // this one is a page request, upon ESP getting / string the web page will be sent
  // these calls will handle data coming back from your web page 
  // upon esp getting /XML string, ESP will build and send the XML, this is how we refresh
  // just parts of the web page
  // upon ESP getting /UPDATE_SLIDER string, ESP will execute the UpdateSlider function
  // same notion for the following .on calls
  // add as many as you need to process incoming strings from your web page
  // as you can imagine you will need to code some javascript in your web page to send such strings
  // this process will be documented in the SuperMon.h web page code
  server.on("/", SendWebsite);
  server.on("/xml", SendXML); 
  server.on("/UPDATE_SLIDER", UpdateSlider);
  server.on("/BUTTON_0", ProcessButton_0);
  server.on("/BUTTON_1", ProcessButton_1);

  //server.on("/IP", updateIP);   // Gonna be necessary for receiving string!!!

  server.begin();                           // finally begin the server
  return state;
}
