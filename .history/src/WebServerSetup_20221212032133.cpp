
//#define USE_COFIG

//#include <WiFi.h>       // standard library

#include <ETH.h>
#include <ESPmDNS.h>

#include <WebServer.h>  // standard library
#include "HTML_CSS_JS.h"   // .h file that stores html page code

//Header files
#include <WebServerSetup.h>
#include <artnet_task.h>
#include <sd_card.h>

/*********** Network credentials ***********/
#define LOCAL_SSID "TP-Link_44FD"
#define LOCAL_PASS "88713748"
//#define LOCAL_SSID "Apple Network da6ff7"
//#define LOCAL_PASS "jeanie18"
//#define LOCAL_SSID "RebellaWifi"
//#define LOCAL_PASS "getyourownwifi"
//#define LOCAL_SSID "McA"
//#define LOCAL_PASS "kodeneret"
//#define LOCAL_SSID "Fibernet-60630060"
//#define LOCAL_PASS "617dL3kW"

/*********** soft AP credentials ***********/

#define AP_SSID "Hackspot" //   "Hackstage <•> HackSpot"
#define AP_PASS "023456789"


/*********** Pin definition ***********/
#define PIN_LED 33     

/*********** WebServer Variables ***********/
bool eth_connected = false;
int MODE = 0;  // 0 = off, 1 = artnet, 2 = DMX
               // 3 = Standalone, 4 = playback, 5 = recording

int BitsA1 = 0; 
float VoltsA0 = 0, VoltsA1 = 0;
int FanSpeed = 0;
signed int rssi;     //signal intensity variable

/*********** WebServer Button Variables ***********/
bool ButtonLED = false;         // Formerly: LED0
bool ButtonArtnet;              // Formerly: ArtnetWifiBool

int FanRPM = 0;  
const char* SSIDname;           //SSID name sent to webserver

/*********** Timers ***********/
uint32_t RSSIUpdate = 0;

/************ Buffers ************/
char XML[2048];               // OBS: the XML array size needs to be bigger that your maximum expected size. 2048 is way too big for this example
char buf[32];                 // buffer holder for char operations

/************ IP Configs ************/
IPAddress Actual_IP;                    // variable for the IP reported when you connect to your homes intranet (during debug mode)

//WIfi
IPAddress PageIP(192, 168, 1, 1);       // definitions of your desired intranet created by the ESP32
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);     // how many available IP's

//ETH
//IPAddress loacal_ip(169, 254, 1, 110);
//IPAddress subnet(255, 255, 0, 0);
//IPAddress gateway(0,0,0,0);

IPAddress ip;                           // used for serial prints
WebServer server(80);                   // gotta create a server

/************ Functions ************/
void setup_pins() //initialize Built-in LED
{
  pinMode(PIN_LED, OUTPUT);   // turn off led to begin with
  digitalWrite(PIN_LED, ButtonLED);
}

void UpdateSlider() // Slider 
{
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

void ProcessButtonLED() // LED Button press (activated via Webserver)
{
  Serial.println("ButtonLED press");
  ButtonLED = !ButtonLED;
  digitalWrite(PIN_LED, ButtonLED); 
    if (ButtonLED) 
    {server.send(200, "text/plain", "1");} //Send web page
    else 
    {server.send(200, "text/plain", "0");} //Send web page
}

void ModeFunction() //(activated via .on call)
{
 String modestr = server.arg("state"); //look for variable state 
 MODE = modestr.toInt(); // String to interger
  Serial.println("Mode = ");
  Serial.println(MODE);
  server.send(200, "text/plain", modestr); //Send web page  // now send it back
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
  /*
  sprintf(buf, "<IP0>%d</IP0>\n", Actual_IP[0]);
  strcat(XML, buf);
  sprintf(buf, "<IP1>%d</IP1>\n", Actual_IP[1]);
  strcat(XML, buf);
  sprintf(buf, "<IP2>%d</IP2>\n", Actual_IP[2]);
  strcat(XML, buf);
  sprintf(buf, "<IP3>%d</IP3>\n", Actual_IP[3]);
  strcat(XML, buf);
  sprintf(buf, "<SSID>%s</SSID>\n", SSIDname); 
  strcat(XML, buf);*/
  sprintf(buf, "<RSSI>%d</RSSI>\n", rssi);
  strcat(XML, buf);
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
    if ((millis() - RSSIUpdate) >= 50) 
    {
    RSSIUpdate = millis();
    rssi = WiFi.RSSI();   //Læser signalstyrke, som sendes til webserver
    }
 }

// Keeps webserver alive
 void HandleClient(){
  server.handleClient();
 }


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

// Start wifi connection, initialize webserver and create .on page requests
int setup_wireless (int state) 
{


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

  state = 2;

/*
 if (state == 2)  // Connect to ETH
    {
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

      state = 2;
    }



 if (state == 1)  // Connect to wifi
    {
    Serial.println("starting server on WiFi");
    SSIDname = LOCAL_SSID; 
    WiFi.disconnect();
    WiFi.begin(LOCAL_SSID, LOCAL_PASS);
    while (WiFi.status() != WL_CONNECTED) 
    {
      delay(200);
      Serial.print(".");
    }
    Serial.print("IP address: "); Serial.println(WiFi.localIP());
    Actual_IP = WiFi.localIP();
    state = 1;
  }
  if (state == 0) // Access point
  {
    Serial.println("starting server as Acces Point");
    SSIDname = AP_SSID; 
    WiFi.disconnect(); 
    WiFi.softAP(AP_SSID, AP_PASS);
    delay(100);
    WiFi.softAPConfig(PageIP, gateway, subnet);
    delay(100);
    Actual_IP = WiFi.softAPIP();
    Serial.print("IP address: "); Serial.println(Actual_IP);
    state = 0;
  }

  printWifiStatus(); // For debugging and knowing IP address in serial monitor 
  */
  // Page request: 
  server.on("/", SendWebsite);
  server.on("/xml", SendXML);                   // upon ESP getting a specific /xxxxxx string, the ESP will 
  server.on("/UPDATE_SLIDER", UpdateSlider);    // execute the .on call which triggers a function
  server.on("/BUTTON_0", ProcessButtonLED);     // a function accordingly
  server.on("/led_set", ModeFunction);           //indian
  
  //Start server
  server.begin();                           // finally begin the server
  return state;
}


  //* 
  // this one is a page request, upon ESP getting / string the web page will be sent
  // these calls will handle data coming back from your web page 
  // upon esp getting /XML string, ESP will build and send the XML, this is how we refresh
  // just parts of the web page
  // upon ESP getting /UPDATE_SLIDER string, ESP will execute the UpdateSlider function
  // same notion for the following .on calls
  // add as many as you need to process incoming strings from your web page
  // as you can imagine you will need to code some javascript in your web page to send such strings
  // this process will be documented in the SuperMon.h web page code