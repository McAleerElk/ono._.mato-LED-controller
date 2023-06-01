
#include "pixel.hpp"
#include <WebServerSetup.hpp>
#include "artnetStream.hpp"
#include <sd_card.hpp>
#include <ArtnetESP32.h>
#include "preferences.hpp"


/*********** Network credentials ***********/

//#define LOCAL_SSID "TP-Link_44FD"
//#define LOCAL_PASS "88713748"

//#define LOCAL_SSID "Apple Network da6ff7"
//#define LOCAL_PASS "jeanie18"

//#define LOCAL_SSID "RebellaWifi"
//#define LOCAL_PASS "getyourownwifi"

//#define LOCAL_SSID "McA"
//#define LOCAL_PASS "kodeneret"

//#define LOCAL_SSID "Fibernet-60630060"
//#define LOCAL_PASS "617dL3kW"

//#define LOCAL_SSID "Waoo4920_4H44"
//#define LOCAL_PASS "hnpp4498"

#define LOCAL_SSID "Musiknet"
#define LOCAL_PASS "Musik1234"



/*********** soft AP credentials ***********/
#define AP_SSID "Hackspot" //   "Hackstage <•> HackSpot"
#define AP_PASS "023456789"
IPAddress PageIP(192, 168, 1, 1);   // for wireess? 
IPAddress ip;                           // used for serial prints
const char* SSIDname;           //SSID name sent to webserver

signed int rssi;     //signal intensity variable

//Global variables
int WebServerSetup::MODE=3;           // 0 = off, 1 = artnet, 2 = DMX, 3 = Standalone, 4 = playback, 5 = record
bool WebServerSetup::eth_connected=false;

//Local variables
int HSVint = 0;

//Actual junk - to be cleaned up...
int BitsA1 = 0; 
float VoltsA0 = 0, VoltsA1 = 0;     

/*********** WebServer Button Variables ***********/
bool WebServerSetup::ButtonLED = false;     
bool ButtonArtnet;                            

/************ Buffers ***************/
char XML[2048];                                       // OBS: the XML array size needs to be bigger that your maximum expected size. 2048 is way too big for this example
char buf[32];                                         // buffer holder for char operations

/****** Webserver json inputs *******/
StaticJsonDocument<300> WebServerSetup::doc;          //For parsing incoming json objects

/************ IP Configs ************/
WebServer server(80);                   // Creating server

IPAddress Actual_IP;                    // read from: ETH.localIP()

IPAddress local_ip(169, 254, 1, 110);   // DEFAULT boot config 
IPAddress subnet(255, 255, 0, 0); 
IPAddress gateway(0,0,0,0);


IPAddress staticIP(192, 168, 1, 90);
IPAddress gatewayS(192, 168, 1, 1);
IPAddress subnetS(255, 255, 0, 0);
IPAddress dnsS(192, 168, 1, 1);

uint8_t WebServerSetup::IP1;            // For storing to EEPROM and booting with new config
uint8_t WebServerSetup::IP2;
uint8_t WebServerSetup::IP3;
uint8_t WebServerSetup::IP4;

uint8_t WebServerSetup::gate1;          // -||-   (not yet in use)
uint8_t WebServerSetup::gate2;
uint8_t WebServerSetup::gate3;
uint8_t WebServerSetup::gate4;

uint8_t WebServerSetup::route1;         // -||-   (not yet in use)
uint8_t WebServerSetup::route2;
uint8_t WebServerSetup::route3;
uint8_t WebServerSetup::route4;


#define USE_STATIC_IP
// This here wil change the behaviour o the code, if it doesn't get past MDNS:
//  -> Try to pull out the eth and replug. 


/************ FUNCTIONS  ************/
void WebServerSetup::setup_pins()     //initialize Built-in LED
{
  pinMode(PIN_LED, OUTPUT);   // turn off led to begin with
  digitalWrite(PIN_LED, WebServerSetup::ButtonLED);
}

void SliderH() // Slider Hue
{
  String t_state = server.arg("VALUE");
  // conver the string sent from the web page to an int
  HSVint = t_state.toInt();
  Pixel::Hue  = HSVint;
  Serial.print("UpdateSlider"); Serial.println(HSVint);
  strcpy(buf, "");                      // i avoid strings at all caost, hence all the code to start with "" in the buffer and build a
  sprintf(buf, "%d", HSVint);           // %d is signed interger
  sprintf(buf, buf);
  server.send(200, "text/plain", buf); //Send web page  // now send it back
}

void SliderS() // Slider saturatio 
{
  String t_state = server.arg("VALUE");
  // conver the string sent from the web page to an int
  HSVint = t_state.toInt();
  Pixel::Sat  = HSVint;
  Serial.print("UpdateSlider"); Serial.println(HSVint);
  strcpy(buf, "");                      // i avoid strings at all caost, hence all the code to start with "" in the buffer and build a
  sprintf(buf, "%d", HSVint);           // %d is signed interger
  sprintf(buf, buf);
  server.send(200, "text/plain", buf); //Send web page  // now send it back
}

void SliderV() // Slider Value
{
  String t_state = server.arg("VALUE");
  // conver the string sent from the web page to an int
  HSVint = t_state.toInt();
  Pixel::Val  = HSVint;
  Serial.print("UpdateSlider"); Serial.println(HSVint);
  strcpy(buf, "");                      // i avoid strings at all caost, hence all the code to start with "" in the buffer and build a
  sprintf(buf, "%d", HSVint);           // %d is signed interger
  sprintf(buf, buf);
  server.send(200, "text/plain", buf); //Send web page  // now send it back
}

void WebServerSetup::ProcessButtonLED() // LED Button press 
{
  Serial.println("ButtonLED press");
  WebServerSetup::ButtonLED = !WebServerSetup::ButtonLED;
  digitalWrite(PIN_LED, WebServerSetup::ButtonLED); 
  if (WebServerSetup::ButtonLED) 
  {server.send(200, "text/plain", "1");} //Send web page
  else 
  {server.send(200, "text/plain", "0");} //Send web page
}

 void ArtnetConfig()   // This is just a placeholder - Prints input, does nothing else
 {
  String jsonstr  = server.arg("message"); //look for variable state 
  DeserializationError error = deserializeJson(WebServerSetup::doc, jsonstr);

  if (error) {    // Test if parsing succeeds.
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.c_str());
    return;
  }
  int start = WebServerSetup::doc["start"];
  int amt = WebServerSetup::doc["amt"];
  int uni = WebServerSetup::doc["uni"];
  Serial.println("LED config is: ");
  Serial.println(start);
  Serial.println(amt);
  Serial.println(uni);
  server.send(200, "text/plain", "0");
   /*DynamicJsonDocument doc(1024); deserializeJson (doc,jsonstr);  JsonObject obj = doc.as<JsonObject>(); Serial.println("**** Succeded ****");Serial.println(jsonstr);Serial.println("message = ");int start = obj[String("start")];int amt = obj[String("amt")];int uni = obj[String("uni")];  Serial.println("JSON: 2);Serial.println(start); Serial.println(amt); Serial.println(uni);*/
 }

void HSVjson()    //Saves HSV to EEPROM will boot with these settings
 {
  String jsonstr  = server.arg("message"); //look for variable state 
  
  Serial.println("Updated Preferences: HSV");
  Pref::SaveEEPROM(Pref::namespaceHSV,Pref::keyH,Pixel::Hue);
  Pref::SaveEEPROM(Pref::namespaceHSV,Pref::keyS,Pixel::Sat);
  Pref::SaveEEPROM(Pref::namespaceHSV,Pref::keyV,Pixel::Val);
  
  Serial.println("HSV IS: ");
  Serial.println(Pixel::Hue);
  Serial.println(Pixel::Sat);
  Serial.println(Pixel::Val);
  server.send(200, "text/plain", "0");
 }


 //This function will store NEW IP in EEPROM
 //NEW IP is used when changing IP settings
 
  void IPConfig()
 {
  String jsonstr  = server.arg("message"); //look for variable state 
  DeserializationError error = deserializeJson(WebServerSetup::doc, jsonstr);

  if (error) {  // Test if parsing succeeds.
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.c_str());
    return;
  }
  WebServerSetup::IP1 = WebServerSetup::doc["IP1"];
  WebServerSetup::IP2 = WebServerSetup::doc["IP2"];
  WebServerSetup::IP3 = WebServerSetup::doc["IP3"];
  WebServerSetup::IP4 = WebServerSetup::doc["IP4"];

  if (WebServerSetup::IP1 <= 255 && WebServerSetup::IP2 <= 255 && WebServerSetup::IP3 <= 255 && WebServerSetup::IP4 <= 255 )
  {
      if (0 <= WebServerSetup::IP1 && 0 <= WebServerSetup::IP2 &&0 <= WebServerSetup::IP3 && 0 <= WebServerSetup::IP4 ){
  
        Serial.println("IP IS: ");
        Serial.print(WebServerSetup::IP1+ ".");
        Serial.print(WebServerSetup::IP2+ ".");
        Serial.print(WebServerSetup::IP3+ ".");
        Serial.print(WebServerSetup::IP4);

        Serial.println("Updated Preferences: IP");
        Pref::SaveEEPROM(Pref::namespaceIP,Pref::keyIP1,WebServerSetup::IP1);
        Pref::SaveEEPROM(Pref::namespaceIP,Pref::keyIP2,WebServerSetup::IP2);
        Pref::SaveEEPROM(Pref::namespaceIP,Pref::keyIP3,WebServerSetup::IP3);
        Pref::SaveEEPROM(Pref::namespaceIP,Pref::keyIP4,WebServerSetup::IP4);

      }else
      {
        Serial.println("Not an IP");
      }
  }else
  {
    Serial.println("Not an IP");
  }
  server.send(200, "text/plain", "0");
 }

//function sets EEPROM data to reboot mode
void IPBoot()
 {
  String jsonstr  = server.arg("message"); //look for variable state 
  Pref::SaveEEPROM(Pref::namespaceIP,Pref::BoolIP,1);   
  server.send(200, "text/plain", "0");
  ESP.restart();
 }

void DefaultBoot()
 {
  String jsonstr  = server.arg("message"); //look for variable state 
  server.send(200, "text/plain", "0");
  ESP.restart();
 }

/*
  void HSV()
 {
  String jsonstr  = server.arg("message"); //look for variable state 
  int str_len = jsonstr.length() + 1; 
  char char_array[str_len];
  jsonstr.toCharArray(char_array, str_len);
  
  DeserializationError error = deserializeJson(doc, char_array);
  // Test if parsing succeeds.
  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.f_str());
    return;
  }
  Serial.println("**** Succeded ****");
  int H = doc["H"];
  int S = doc["S"];
  int V = doc["V"];
  Serial.println("HSV IS: ");
  Serial.println(H);
  Serial.println(S);
  Serial.println(V);
  server.send(200, "text/plain", "0");
   //DynamicJsonDocument doc(1024); deserializeJson (doc,jsonstr);  JsonObject obj = doc.as<JsonObject>(); Serial.println("**** Succeded ****");Serial.println(jsonstr);Serial.println("message = ");int start = obj[String("start")];int amt = obj[String("amt")];int uni = obj[String("uni")];  Serial.println("JSON: 2);Serial.println(start); Serial.println(amt); Serial.println(uni);
 }
*/

/*
void SetMode(int mode){
  Serial.print ("Ran SetMode - nada");
  //WebServerSetup::MODE = mode; 
    //Pref::SaveEEPROM(Pref::namespaceModeBoot,Pref::keyMODE,WebServerSetup::doc["V"]);
} */

void ModeFunction() //(activated via .on call)
{
String modestr = server.arg("state"); //look for variable state 
int modeInt = modestr.toInt(); // String to interger

  if (ArtnetStream::flag_recordedFile == 2 )  // If recording is happening...
  {                                           //  we stop it before changing modes
    WebServerSetup::MODE = 0;                 // Set mode to 0 so no more frames are recorded
    ArtnetStream::endrecord();
    ArtnetStream::flag_recordedFile = 1;
    SD_card::myFile.close();   
  }


switch (modeInt) {
    case 0:
      {
         // set buffer to null before calling blackout... in order to 
        
        Pixel::blackout();
        break;
      }
    case 1:
      {
        //Art
        
        break;
      }
    case 2:
      {
        //DMX
        //Pixel::blueout();
        break;
      }
   case 3:
      {
        //Standalone 
       
        break;
      }  
   case 4:
      {
        //Playback  
           SD_card::myFile=SD_MMC.open("/filename");

        break;
      } 
   case 5:
      {
        //Record
        ArtnetStream::flag_recordedFile = 2;
        ArtnetStream::startrecord(); 
        break;
      }  
    } 

  WebServerSetup::MODE = modeInt;
  Serial.println("Mode = "); Serial.println(WebServerSetup::MODE);


  server.send(200, "text/plain", modestr); //Send web page  // now send it back
}


// The logic must be that this ends recording if recording was going, and It then will have flag = 1 to show that theres a file. 
// If file could be deleted, it would then be 0. 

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
  sprintf(buf, "<IP0>%d</IP0>\n", Actual_IP[0]);    
  strcat(XML, buf);
  sprintf(buf, "<IP1>%d</IP1>\n", Actual_IP[1]);
  strcat(XML, buf);
  sprintf(buf, "<IP2>%d</IP2>\n", Actual_IP[2]);
  strcat(XML, buf);
  sprintf(buf, "<IP3>%d</IP3>\n", Actual_IP[3]);
  strcat(XML, buf);
  sprintf(buf,          "<IP1_config>%d</IP1_config>\n", WebServerSetup::IP1);
  strcat(XML, buf);
  sprintf(buf,          "<IP2_config>%d</IP2_config>\n", WebServerSetup::IP2);
  strcat(XML, buf);
  sprintf(buf,           "<IP3_config>%d</IP3_config>\n", WebServerSetup::IP3);
  strcat(XML, buf);
  sprintf(buf,          "<IP4_config>%d</IP4_config>\n", WebServerSetup::IP4);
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
  if (WebServerSetup::ButtonLED) 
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

// Keeps webserver alive
void WebServerSetup::HandleClient(){
  server.handleClient();
 }

// Ethernet connection & debug serial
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
      Actual_IP = ETH.localIP();
      if (ETH.fullDuplex()) {
        Serial.print(", FULL_DUPLEX");
      }
      Serial.print(", ");
      Serial.print(ETH.linkSpeed());
      
      Serial.println("Mbps");
      WebServerSetup::eth_connected = true;
      break;
    case ARDUINO_EVENT_ETH_DISCONNECTED:
      Serial.println("ETH Disconnected");
      WebServerSetup::eth_connected = false;
      break;
    case ARDUINO_EVENT_ETH_STOP:
      Serial.println("ETH Stopped");
      WebServerSetup::eth_connected = false;
      break;
    default:
      break;
  }
}

//Start internet connection
//Select IP
//Initialize webserver  
//create .on page requests

/*
void WebServerSetup::setupETH()      
{
  WiFi.onEvent(WiFiEvent);
  ETH.begin();
  delay(2000);
  

  // *******   Booting IP   *********            // Will boot from New IP - only if pressed via webbrowser. 
                                                    // Otherwise it will boot with default IP address to avoid ***loosing the device***.

  uint8_t  lol = 0;  // does litterally nothing... but necessary

  // Checking boot mode
  if (1 == Pref::ReadEEPROM(Pref::namespaceIP, Pref::BoolIP, lol))  
  {
      Serial.println("NEW IP: ");
      Serial.print (Pref::ReadEEPROM(Pref::namespaceIP, Pref::keyIP1, lol));Serial.print(".");
      Serial.print (Pref::ReadEEPROM(Pref::namespaceIP, Pref::keyIP2, lol));Serial.print(".");
      Serial.print (Pref::ReadEEPROM(Pref::namespaceIP, Pref::keyIP3, lol));Serial.print(".");
      Serial.print (Pref::ReadEEPROM(Pref::namespaceIP, Pref::keyIP4, lol));
      Serial.println();

      // define new local_IP
      IPAddress local_ip(   
      Pref::ReadEEPROM(Pref::namespaceIP, Pref::keyIP1, lol), 
      Pref::ReadEEPROM(Pref::namespaceIP, Pref::keyIP2, lol), 
      Pref::ReadEEPROM(Pref::namespaceIP, Pref::keyIP3, lol), 
      Pref::ReadEEPROM(Pref::namespaceIP, Pref::keyIP4, lol));
      if (!ETH.config(local_ip, gateway, subnet)) {
        Serial.println("STA Failed to configure");}
  }else
  {
      Serial.println("DEFAULT IP");
      Serial.println();
      if (!ETH.config(local_ip, gateway, subnet)) {
        Serial.println("STA Failed to configure");}
      
  }
  Pref::SaveEEPROM(Pref::namespaceIP,Pref::BoolIP, 0);         // return boot state to DEFAULT no matter what...
  //*******   Booting IP END  *****

  if (MDNS.begin("esp32")) 
  {Serial.println("MDNS responder started");}

  while (WebServerSetup::eth_connected == false){
    delay(1000);  // This here will fuck the entire system - especially webserver!!!!  Edit: Really?
  }

  server.on("/",                  SendWebsite);                // Loads entire webpage (e.g. when hitting [refresh] in browser  )

  server.on("/xml",               SendXML);                    // upon ESP getting a specific /xxxxxx string, the ESP will 
  server.on("/UPDATE_SLIDER1",    SliderH);                    // execute the .on call which triggers a corresponding function()
  server.on("/UPDATE_SLIDER2",    SliderS); 
  server.on("/UPDATE_SLIDER3",    SliderV); 
  server.on("/BUTTON_0",          ProcessButtonLED);          
  server.on("/led_set",           ModeFunction);            
  server.on("/artnet_config",     ArtnetConfig);   
  server.on("/HSV",               HSVjson);   
  server.on("/IPCONFIG",          IPConfig);   
  server.on("/IPBOOT",            IPBoot);  
  server.on("/DefaultBOOT",       DefaultBoot);   
  
  //Start server
  server.begin();  
}

*/


// I think I got this code from the wifi example
void WebServerSetup:: printWifiStatus() {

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


int WebServerSetup::setup_wireless (int state) 
{
 if (state == 1)  // Connect to wifi
  {
    Serial.println("starting server on WiFi");
    SSIDname = LOCAL_SSID; 
    WiFi.disconnect();


    if (WiFi.config(staticIP, gatewayS, subnetS, dnsS, dnsS) == false) 
    {
      Serial.println("Configuration failed.");
    }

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
  

  server.on("/",                  SendWebsite);                // Loads entire webpage (e.g. when hitting [refresh] in browser  )

  server.on("/xml",               SendXML);                    // upon ESP getting a specific /xxxxxx string, the ESP will 
  server.on("/UPDATE_SLIDER1",    SliderH);                    // execute the .on call which triggers a corresponding function()
  server.on("/UPDATE_SLIDER2",    SliderS); 
  server.on("/UPDATE_SLIDER3",    SliderV); 
  server.on("/BUTTON_0",          ProcessButtonLED);          
  server.on("/led_set",           ModeFunction);            
  server.on("/artnet_config",     ArtnetConfig);   
  server.on("/HSV",               HSVjson);   
  server.on("/IPCONFIG",          IPConfig);   
  server.on("/IPBOOT",            IPBoot);  
  server.on("/DefaultBOOT",       DefaultBoot);   
  
  //Start server
  server.begin();  
    return state;
}
