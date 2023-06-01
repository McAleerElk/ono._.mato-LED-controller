/*
  OK, ya ready for some fun? HTML + CSS styling + javascript all in and undebuggable environment
  one trick I've learned to how to debug HTML and CSS code.
  get all your HTML code (from html to /html) and past it into this test site
  muck with the HTML and CSS code until it's what you want
  https://www.w3schools.com/html/tryit.asp?filename=tryhtml_intro
  No clue how to debug javascrip other that write, compile, upload, refresh, guess, repeat
  I'm using class designators to set styles and id's for data updating
  for example:
  the CSS class .tabledata defines with the cell will look like
  <td><div class="tabledata" id = "switch"></div></td>
  the XML code will update the data where id = "switch"
  java script then uses getElementById
  document.getElementById("switch").innerHTML="Switch is OFF";
  .. now you can have the class define the look AND the class update the content, but you will then need
  a class for every data field that must be updated, here's what that will look like
  <td><div class="switch"></div></td>
  the XML code will update the data where class = "switch"
  java script then uses getElementsByClassName
  document.getElementsByClassName("switch")[0].style.color=text_color;
  the main general sections of a web page are the following and used here
  <html>
    <style>
    // dump CSS style stuff in here
    </style>
    <body>
      <header>
      // put header code for cute banners here
      </header>
      <main>
      // the buld of your web page contents
      </main>
      <footer>
      // put cute footer (c) 2021 xyz inc type thing
      </footer>
    </body>
    <script>
    // you java code between these tags
    </script>
  </html>
*/

// note R"KEYWORD( html page code )KEYWORD"; 
// again I hate strings, so char is it and this method let's us write naturally


//Seb note: A lot of HTML code has been commented out with <!-- and --> to simplify interface while keeping data

const char PAGE_MAIN[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="en" class="js-focus-visible">
<title>Web Page Update Demo</title>
  <style>
    table {
      position: relative;
      width:100%;
      border-spacing: 0px;
    }
    tr {
      border: 1px solid white;
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 20px;
    }
    th {
      height: 20px;
      padding: 3px 15px;
      background-color: #343a40;
      color: #FFFFFF !important;
      }
    td {
      height: 20px;
       padding: 3px 15px;
    }
    form label {
      display: inline-block;
      width: 100px;
    }
    form div {
      margin-bottom: 10px;
    }
    .tabledata {
      font-size: 24px;
      position: relative;
      padding-left: 5px;
      padding-top: 5px;
      height:   25px;
      border-radius: 5px;
      color: #FFFFFF;
      line-height: 20px;
      transition: all 200ms ease-in-out;
      background-color: #00AA00;
    }

    .fanrpmslider {
      width: 100%;
      height: 200px;
      outline: none;
      height: 100px;
    }

    .DOPEslider {
      width: 100%;
      height: 200px;
      outline: none;
      height: 100px;
    }

    .bodytext {
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 24px;
      text-align: left;
      font-weight: light;
      border-radius: 5px;
      display:inline;
    }

      .smallbodytext {
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 19px;
      text-align: left;
      font-weight: light;
      border-radius: 5px;
      display:inline;
    }

    .button {
      background-color: #4CAF50; /* Green */
      border: none;
      color: white;
      padding: 15px 32px;
      text-align: center;
      text-decoration: none;
      display: inline-block;
      font-size: 16px;
    }
    .navbar {
      width: 100%;
      height: 50px;
      margin: 0;
      padding: 10px 0px;
      background-color: #FFF;
      color: #000000;
      border-bottom: 5px solid #293578;
    }
    .fixed-top {
      position: fixed;
      top: 0;
      right: 0;
      left: 0;
      z-index: 1030;
    }
    .navtitle {
      float: left;
      height: 50px;
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 50px;
      font-weight: bold;
      line-height: 50px;
      padding-left: 20px;
    }
   .navheading {
     position: fixed;
     left: 60%;
     height: 50px;
     font-family: "Verdana", "Arial", sans-serif;
     font-size: 20px;
     font-weight: bold;
     line-height: 20px;
     padding-right: 20px;
   }
   .navdata {
      justify-content: flex-end;
      position: fixed;
      left: 70%;
      height: 50px;
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 20px;
      font-weight: bold;
      line-height: 20px;
      padding-right: 20px;
   }
    .category {
      font-family: "Verdana", "Arial", sans-serif;
      font-weight: bold;
      font-size: 32px;
      line-height: 50px;
      padding: 20px 10px 0px 10px;
      color: #000000;
    }
    .heading {
      font-family: "Verdana", "Arial", sans-serif;
      font-weight: normal;
      font-size: 28px;
      text-align: left;
    }
  
    .btn {
      background-color: #000000;
      border: none;
      color: white;
      border-radius: 10px;
      padding: 10px 20px;
      text-align: center;
      text-decoration: none;
      display: inline-block;
      font-size: 16px;
      margin: 4px 2px;
      cursor: pointer;
    }
    .btnserious {
      background-color: #2E0606;
      border: none;
      color: white;
      border-radius: 10px;
      padding: 10px 20px;
      text-align: center;
      text-decoration: none;
      display: inline-block;
      font-size: 16px;
      margin: 4px 2px;
      cursor: pointer;
    }
    .btngood {
      background-color: #274E13;
      border: none;
      color: white;
      border-radius: 10px;
      padding: 10px 20px;
      text-align: center;
      text-decoration: none;
      display: inline-block;
      font-size: 16px;
      margin: 4px 2px;
      cursor: pointer;
    }
    .foot {
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 20px;
      position: relative;
      height:   30px;
      text-align: center;   
      color: #AAAAAA;
      line-height: 20px;
    }
    .container {
      max-width: 1800px;
      margin: 0 auto;
    }
    table tr:first-child th:first-child {
      border-top-left-radius: 5px;
    }
    table tr:first-child th:last-child {
      border-top-right-radius: 5px;
    }
    table tr:last-child td:first-child {
      border-bottom-left-radius: 5px;
    }
    table tr:last-child td:last-child {
      border-bottom-right-radius: 5px;
    }


    <!-- start

    DOPEslider

    -->

    input[type=range] {
  height: 65px;
  -webkit-appearance: none;
  margin: 10px 0;
  width: 100%;
}
input[type=range]:focus {
  outline: none;
}
input[type=range]::-webkit-slider-runnable-track {
  width: 100%;
  height: 22px;
  cursor: pointer;
  animate: 0.2s;
  box-shadow: 1px 1px 1px #000000;
  background: #0A000F;
  border-radius: 36px;
  border: 1px solid #000000;
}
input[type=range]::-webkit-slider-thumb {
  box-shadow: 1px 1px 1px #000000;
  border: 8px solid #000000;
  height: 50px;
  width: 42px;
  border-radius: 50px;
  background: #FFFFFF;
  cursor: pointer;
  -webkit-appearance: none;
  margin-top: -18.5px;
}
input[type=range]:focus::-webkit-slider-runnable-track {
  background: #0A000F;
}
input[type=range]::-moz-range-track {
  width: 100%;
  height: 22px;
  cursor: pointer;
  animate: 0.2s;
  box-shadow: 1px 1px 1px #000000;
  background: #0A000F;
  border-radius: 36px;
  border: 1px solid #000000;
}
input[type=range]::-moz-range-thumb {
  box-shadow: 1px 1px 1px #000000;
  border: 8px solid #000000;
  height: 50px;
  width: 42px;
  border-radius: 50px;
  background: #FFFFFF;
  cursor: pointer;
}
input[type=range]::-ms-track {
  width: 100%;
  height: 22px;
  cursor: pointer;
  animate: 0.2s;
  background: transparent;
  border-color: transparent;
  color: transparent;
}
input[type=range]::-ms-fill-lower {
  background: #0A000F;
  border: 1px solid #000000;
  border-radius: 72px;
  box-shadow: 1px 1px 1px #000000;
}
input[type=range]::-ms-fill-upper {
  background: #0A000F;
  border: 1px solid #000000;
  border-radius: 72px;
  box-shadow: 1px 1px 1px #000000;
}
input[type=range]::-ms-thumb {
  margin-top: 1px;
  box-shadow: 1px 1px 1px #000000;
  border: 8px solid #000000;
  height: 50px;
  width: 42px;
  border-radius: 50px;
  background: #FFFFFF;
  cursor: pointer;
}
input[type=range]:focus::-ms-fill-lower {
  background: #0A000F;
}
input[type=range]:focus::-ms-fill-upper {
  background: #0A000F;
}


    <!-- end

    DOPEslider

    -->

  </style>
  <body style="background-color: #efefef" onload="process()">
  
    <header>
      <div class="navbar fixed-top">
          <div class="container">
            <div class="navtitle">The Studio Pendant</div>
            <div class="navdata" id = "date">mm/dd/yyyy</div>
            <div class="navheading">DATE</div><br>
            <div class="navdata" id = "time">00:00:00</div>
            <div class="navheading">TIME</div>
            
          </div>
      </div>
    </header>
<!--
    <main class="container" style="margin-top:70px">
      <div class="category">Ethernet</div>
      <!br>
      <div style="border-radius: 10px !important;">
      <table style="width:50%">
      <colgroup>
        <col span="1" style="background-color:rgb(230,230,230); width: 20%; color:#000000 ;">
        <col span="1" style="background-color:rgb(200,200,200); width: 25%; color:#000000 ;">
      </colgroup>
        <col span="2"style="background-color:rgb(0,0,0); color:#FFFFFF">
        <col span="2"style="background-color:rgb(0,0,0); color:#FFFFFF">
      <tr>
        <th colspan="1"><div class="heading">IP address</div></th>
        <th colspan="1"><div class="heading">Subnet mask</div></th>
      </tr>
      <tr>
        <td><div class="bodytext"><span id="IP0"></span>.<span id="IP1"></span>.<span id="IP2"></span>.<span id="IP3"></span></div></td>
        <td><div class="bodytext">255.255.0.0</div></td>
      </table>
-->

<!--
    <header>
      <main class="container" style="margin-top:5px">
        <div class="category">Configure IP</div>
          <form class="bodytext" onSubmit = "event.preventDefault(); IP_CONFIG(this);">
            <input type = "text" class="bodytext" input size="3" name = "IP1" placeholder="000"/> 
            . <input type = "text" class="bodytext" input size="3" name = "IP2" placeholder="000"/>
            . <input type = "text" class="bodytext" input size="3" name = "IP3" placeholder="000"/>
            . <input type = "text" class="bodytext" input size="3" name = "IP4" placeholder="000"/>
            <input type="submit" button class="btn" value="Save IP preferences">
          </form>
  
        <td><div class="bodytext">Stored IP: <span id="IP1_config"></span>.<span id="IP2_config"></span>.<span id="IP3_config"></span>.<span id="IP4_config"></span></div></td>
        <br>

         <td><div class="bodytext">Reboot with: </div></td> 
         <br>
         <button type="button" class = "btnserious" id = "rebootIP" onclick="rebootIP()">Stored IP</button>
        <td><div class="bodytext"> or </div></td>
         <button type="button" class = "btngood" id = "defaultIP" onclick="defaultIP()">Default IP</button>
    </header>
-->


<!--
    <div class="category">Mode <span id="displaymode"></span> </div>
     
    <div>
      <button class="btn" onclick="send(0)">OFF        </button>
      <button class="btn" onclick="send(1)">Artnet     </button>
      <button class="btn" onclick="send(2)">DMX        </button>
      <button class="btn" onclick="send(3)">Standalone </button>
      <button class="btn" onclick="send(4)">Playback   </button>
      <button class="btn" onclick="send(5)">Record    </button>
    </div>
-->


    <header>
       <main class="container" style="margin-top:70px">
        <div class="category">Accent</div>  
    </header>
    <div class="bodytext">Hue <span id="HueRange"></span></div>
    <br>
    <input type="range" class="fanrpmslider" min="0" max="255" value = "0" width = "0%" oninput="SliderH(this.value)"/>
    <br>
    <div class="bodytext">Saturation <span id="SatRange"></span></div>
    <br>
    <input type="range" class="fanrpmslider" min="0" max="255" value = "0" width = "0%" oninput="SliderS(this.value)"/>
    <br>
    <div class="bodytext">Intensity <span id="ValRange"></span></div>
    <br>
    <input type="range" class="fanrpmslider" min="0" max="255" value = "0" width = "0%" oninput="SliderV(this.value)"/>
    <br>
    <button type="button" class = "btn" id = "saveHSV" onclick="SaveHSV()">Save HSV preferences</button>
    <div class="bodytext"></div>

<!--
    <header>
      <main class="container" style="margin-top:10px">
        <div class="category">Configure Art-net</div>
    <form onSubmit = "event.preventDefault(); formToJson(this);">
        <label class="label">Start universe</label>
        <input type = "text" name = "start" placeholder="[0 - limit]"/>
        <input type="submit" value="Submit">
        <br/>
        <label>LEDs</label>
        <input type = "text" name = "amt" placeholder="[0 - limit]"/>
        <br/>
        <label class="label">LEDs/universe</label>
        <input type = "text" name = "uni" placeholder="[0 - 170]"/>
    </form>
 </header>
-->


<!--
    <div class="category">Other controls</div>
    <button type="button" class = "btn" id = "btn0" onclick="ButtonBuiltIn()">Toggle</button>
    <div class="bodytext">Built-in LED</div>
    </div>
-->



  </main>
  <footer div class="foot" id = "temp" >Z i n g</div></footer>
  
  </body>
  <script type = "text/javascript">

    // global variable visible to all java functions
    var xmlHttp=createXmlHttpObject();
    // function to create XML object
    function createXmlHttpObject(){
      if(window.XMLHttpRequest){
        xmlHttp=new XMLHttpRequest();
      }
      else{
        xmlHttp=new ActiveXObject("Microsoft.XMLHTTP");
      }
      return xmlHttp;
    }

    //Button LED
    function ButtonBuiltIn() {
    var xhttp = new XMLHttpRequest(); 
    var message;

    xhttp.onreadystatechange = function() {
      if (this.readyState == 4 && this.status == 200) {
        message = this.responseText;
        // update some HTML data
      }
      }
      xhttp.open("PUT", "BUTTON_0", false);
      xhttp.send();
    }
    

    function rebootIP() {
    var xhttp = new XMLHttpRequest(); 
    var message;

    xhttp.onreadystatechange = function() {
      if (this.readyState == 4 && this.status == 200) {
        message = this.responseText;
        // update some HTML data
      }
      }
      xhttp.open("PUT", "IPBOOT", false);
      xhttp.send();
    }

    function defaultIP() {
    var xhttp = new XMLHttpRequest(); 
    var message;
    xhttp.onreadystatechange = function() {
      if (this.readyState == 4 && this.status == 200) {
        message = this.responseText;
        // update some HTML data
      }
      }
      xhttp.open("PUT", "DefaultBOOT", false);
      xhttp.send();
    }
    
    
   function SaveHSV() {
    var xhttp = new XMLHttpRequest(); 
    var message;

    xhttp.onreadystatechange = function() {
      if (this.readyState == 4 && this.status == 200) {
        message = this.responseText;
        // update some HTML data
      }
      }
      xhttp.open("PUT", "HSV", false);
      xhttp.send();
    }
    

    function formToJson(form){
      var start = form.start.value;   
      var amt = form.amt.value;
      var uni = form.uni.value;
      var jsonFormInfo = JSON.stringify({
          start:start, 
          amt:amt,
          uni:uni
        });
      var xhttp = new XMLHttpRequest();
      xhttp.open("GET", "artnet_config?message="+jsonFormInfo, false);
      xhttp.send();
    }


  
    function IP_CONFIG(form){
      var IP1 = parseInt(form.IP1.value); //Parse Int will ignore any spaces 
      var IP2 =parseInt(form.IP2.value);  //Parse Int will ignore any spaces 
      var IP3 = parseInt(form.IP3.value); //Parse Int will ignore any spaces 
      var IP4 = parseInt(form.IP4.value); //Parse Int will ignore any spaces 

      var jsonFormInfo = JSON.stringify({
          IP1:IP1, 
          IP2:IP2,
          IP3:IP3,
          IP4:IP4
      });
      var xhttp = new XMLHttpRequest();
      xhttp.open("GET", "IPCONFIG?message="+jsonFormInfo, false);
      xhttp.send();
    }


    function send(led_sts) 
    {
      var xhttp = new XMLHttpRequest();
      xhttp.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
            document.getElementById("displaymode").innerHTML = this.responseText;
          }
        };
      xhttp.open("GET", "led_set?state="+led_sts, true);
      xhttp.send();
}

    function SliderH(value) {
      var xhttp = new XMLHttpRequest();
      xhttp.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
          // update the web based on reply from  ESP
          document.getElementById("HueRange").innerHTML=this.responseText;
        }
      }
      xhttp.open("PUT", "UPDATE_SLIDER1?VALUE="+value, true);
      xhttp.send();
    }

    function SliderS(value) {
      var xhttp = new XMLHttpRequest();
      xhttp.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
          // update the web based on reply from  ESP
          document.getElementById("SatRange").innerHTML=this.responseText;
        }
      }
      xhttp.open("PUT", "UPDATE_SLIDER2?VALUE="+value, true);
      xhttp.send();
    }

    function SliderV(value) {
      var xhttp = new XMLHttpRequest();
      xhttp.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
          // update the web based on reply from  ESP
          document.getElementById("ValRange").innerHTML=this.responseText;
        }
      }
      xhttp.open("PUT", "UPDATE_SLIDER3?VALUE="+value, true);
      xhttp.send();
    }


    // function to handle the response from the ESP
    function response(){
      var message;
      var barwidth;
      var currentsensor;
      var xmlResponse;
      var xmldoc;
      var dt = new Date();
      var color = "#e8e8e8";
     
      // get the xml stream
      xmlResponse=xmlHttp.responseXML;
  
      // get host date and time
      document.getElementById("time").innerHTML = dt.toLocaleTimeString();
      document.getElementById("date").innerHTML = dt.toLocaleDateString();

      //actual_IP
      xmldoc = xmlResponse.getElementsByTagName("IP0");
      message = xmldoc[0].firstChild.nodeValue;
      document.getElementById("IP0").innerHTML=message;
      
      xmldoc = xmlResponse.getElementsByTagName("IP1");
      message = xmldoc[0].firstChild.nodeValue;
      document.getElementById("IP1").innerHTML=message;

      xmldoc = xmlResponse.getElementsByTagName("IP2");
      message = xmldoc[0].firstChild.nodeValue;
      document.getElementById("IP2").innerHTML=message;

      xmldoc = xmlResponse.getElementsByTagName("IP3");
      message = xmldoc[0].firstChild.nodeValue;
      document.getElementById("IP3").innerHTML=message;

      //IP_config
      xmldoc = xmlResponse.getElementsByTagName("IP1_config");
      message = xmldoc[0].firstChild.nodeValue;
      document.getElementById("IP1_config").innerHTML=message;
      
      xmldoc = xmlResponse.getElementsByTagName("IP2_config");
      message = xmldoc[0].firstChild.nodeValue;
      document.getElementById("IP2_config").innerHTML=message;
      
      xmldoc = xmlResponse.getElementsByTagName("IP3_config");
      message = xmldoc[0].firstChild.nodeValue;
      document.getElementById("IP3_config").innerHTML=message;
      
      xmldoc = xmlResponse.getElementsByTagName("IP4_config");
      message = xmldoc[0].firstChild.nodeValue;
      document.getElementById("IP4_config").innerHTML=message;

    

      //SSID
      xmldoc = xmlResponse.getElementsByTagName("SSID");
      message = xmldoc[0].firstChild.nodeValue;
      document.getElementById("SSID").innerHTML=message;

      //IPtrue
      xmldoc = xmlResponse.getElementsByTagName("SSID");
      message = xmldoc[0].firstChild.nodeValue;
      document.getElementById("SSID").innerHTML=message;
      
      // RSSI
      xmldoc = xmlResponse.getElementsByTagName("RSSI"); //bits for A0
      message = xmldoc[0].firstChild.nodeValue;
      if (message > 2048){
      color = "#aa0000";
      }
      else {
        color = "#0000aa";
      }
      barwidth = message / 40.95;
      document.getElementById("rssi").innerHTML=message;
      document.getElementById("rssi").style.width=(barwidth+"%");     
    
      xmldoc = xmlResponse.getElementsByTagName("LED");
      message = xmldoc[0].firstChild.nodeValue;

      if (message == 0){
        document.getElementById("btn0").innerHTML="Turn ON";
      }
      else{
        document.getElementById("btn0").innerHTML="Turn OFF";
      }
        
      xmldoc = xmlResponse.getElementsByTagName("SWITCH");
      message = xmldoc[0].firstChild.nodeValue;
      document.getElementById("switch").style.backgroundColor="rgb(180,180,180)";
      // update the text in the table
      if (message == 0){
        document.getElementById("switch").innerHTML="ArtnetWifi is OFF";
        document.getElementById("btn1").innerHTML="Turn ON";
        document.getElementById("switch").style.color="#0000AA"; 
      }
      else {
        document.getElementById("switch").innerHTML="ArtnetWifi is ON";
        document.getElementById("btn1").innerHTML="Turn OFF";
        document.getElementById("switch").style.color="#00AA00";
      }
     }
  
    // general processing code for the web page to ask for an XML steam
    // this is actually why you need to keep sending data to the page to 
    // force this call with stuff like this
    // server.on("/xml", SendXML);
    // otherwise the page will not request XML from the ESP, and updates will not happen
    function process(){
     
     if(xmlHttp.readyState==0 || xmlHttp.readyState==4) {
        xmlHttp.open("PUT","xml",true);
        xmlHttp.onreadystatechange=response;
        xmlHttp.send(null);
      }       
        // you may have to play with this value, big pages need more porcessing time, and hence
        // a longer timeout
        setTimeout("process()",100);
    }
  </script>
</html>
)=====";