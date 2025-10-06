#include <WiFiNINA.h>
#include <PDM.h>
#include <Arduino_Threads.h>
#include <SPI.h>

///////please enter your sensitive data in the Secret tab/arduino_secrets.h
char ssid[] = "KabelBox-8678";        // your network SSID (name)
char pass[] = "23424078856569487096";    // your network password (use for WPA, or use as key for WEP)
int keyIndex = 0;                 // your network key index number (needed only for WEP)

int status = WL_IDLE_STATUS;
WiFiServer server(80);

void setup() {
  pinMode(LEDR, OUTPUT);
  pinMode(LEDG, OUTPUT);
  pinMode(LEDB, OUTPUT);
  Serial.begin(9600);      // initialize serial communication

  // check for the WiFi module:
  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("Communication with WiFi module failed!");
    // don't continue
    while (true);
  }

  String fv = WiFi.firmwareVersion();
  if (fv < WIFI_FIRMWARE_LATEST_VERSION) {
    Serial.println("Please upgrade the firmware");
  }

  // attempt to connect to WiFi network:
  while (status != WL_CONNECTED) {
    Serial.print("Attempting to connect to Network named: ");
    Serial.println(ssid);                   // print the network name (SSID);

    // Connect to WPA/WPA2 network. Change this line if using open or WEP network:
    status = WiFi.begin(ssid, pass);
    // wait 10 seconds for connection:
    delay(10000);
  }
  server.begin();                           // start the web server on port 80
  printWifiStatus();                        // you're connected now, so print out the status
  Thread_1.start();
}


void loop() {
  WiFiClient client = server.available();   // listen for incoming clients

  if (client) {                             // if you get a client,
    Serial.println("new client");           // print a message out the serial port
    String currentLine = "";                // make a String to hold incoming data from the client
    while (client.connected()) {            // loop while the client's connected
      if (client.available()) {             // if there's bytes to read from the client,
        char c = client.read();             // read a byte, then
        Serial.write(c);                    // print it out the serial monitor
        if (c == '\n') {                    // if the byte is a newline character

          // if the current line is blank, you got two newline characters in a row.
          // that's the end of the client HTTP request, so send a response:
          if (currentLine.length() == 0) {
            // HTTP headers always start with a response code (e.g. HTTP/1.1 200 OK)
            // and a content-type so the client knows what's coming, then a blank line:
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println();

            // the content of the HTTP response follows the header:
            client.print("<style>");
            client.print(".container {margin: 0 auto; text-align: center; margin-top: 100px;}");
            client.print("button {color: white; width: 100px; height: 100px;");
            client.print("border-radius: 50%; margin: 20px; border: none; font-size: 20px; outline: none; transition: all 0.2s;}");
            client.print(".red{background-color: rgb(196, 39, 39);}");
            client.print(".green{background-color: rgb(39, 121, 39);}");
            client.print(".blue {background-color: rgb(5, 87, 180);}");
            client.print(".off{background-color: grey;}");
            client.print("button:hover{cursor: pointer; opacity: 0.7;}");
            client.print("</style>");

            client.print("<div class='container'>");

            client.print("<h2>Sensor Data</h2>");
            client.print("<p>Gx: <span id='gx_value'>0.00</span></p>");
            client.print("<p>Gy: <span id='gy_value'>0.00</span></p>");
            client.print("<p>Gz: <span id='gz_value'>0.00</span></p>");
            client.print("<hr style='width:50%; margin:20px auto;'>");

            client.print("<div>");
            client.print("<button class='red' onclick=\"sendCommand('/RH')\">ON</button>");
            client.print("<button class='off' onclick=\"sendCommand('/RL')\">OFF</button><br>");
            client.print("<button class='green' onclick=\"sendCommand('/GH')\">ON</button>");
            client.print("<button class='off' onclick=\"sendCommand('/GL')\">OFF</button><br>");
            client.print("<button class='blue' onclick=\"sendCommand('/BH')\">ON</button>");
            client.print("<button class='off' onclick=\"sendCommand('/BL')\">OFF</button>");
            client.print("</div>");

            client.print("<script>");
            client.print("function sendCommand(cmd){fetch(cmd).catch(e=>console.log(e));}");
            client.print("function updateSensor(){");                         //automatiacally request /sensor to get new values
            client.print("fetch('/sensor').then(r=>r.json()).then(data=>{");  //change r(response) to text, then fill it into span
            client.print("document.getElementById('gx_value').innerText=data.Gx;");
            client.print("document.getElementById('gy_value').innerText=data.Gy;");
            client.print("document.getElementById('gz_value').innerText=data.Gz;");
            client.print("});}");
            client.print("setInterval(updateSensor, 500);");
            client.print("</script>");

            client.print("</div>");

            // The HTTP response ends with another blank line:
            client.println();
            // break out of the while loop:
            break;
          } else {    // if you got a newline, then clear currentLine:
            currentLine = "";
          }
        } else if (c != '\r') {  // if you got anything else but a carriage return character,
          currentLine += c;      // add it to the end of the currentLine
        }

        // Check to see if the client request was /X
        if (currentLine.endsWith("GET /RH")) {
          digitalWrite(LEDR, HIGH);
        }
        if (currentLine.endsWith("GET /RL")) {
          digitalWrite(LEDR, LOW);              
        }
        if (currentLine.endsWith("GET /GH")) {
          digitalWrite(LEDG, HIGH);              
        }
        if (currentLine.endsWith("GET /GL")) {
          digitalWrite(LEDG, LOW);           
        }
        if (currentLine.endsWith("GET /BH")) {
          digitalWrite(LEDB, HIGH);              
        }
        if (currentLine.endsWith("GET /BL")) {
          digitalWrite(LEDB, LOW);             
        }
        if (currentLine.endsWith("GET /sensor")) {
          client.println("HTTP/1.1 200 OK");
          client.println("Content-type: application/json");
          client.println();
          client.print("{\"Gx\":");
          client.print(Gx_shared.pop());
          client.print(",\"Gy\":");
          client.print(Gy_shared.pop());
          client.print(",\"Gz\":");
          client.print(Gz_shared.pop());
          client.print("}");
          client.println();
          break;
        }
      }
    }
    // close the connection:
    client.stop();
    Serial.println("client disconnected");
  }
}

void printWifiStatus() {
  // print the SSID of the network you're attached to:
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  // print your board's IP address:
  IPAddress ip = WiFi.localIP();
  Serial.print("IP Address: ");
  Serial.println(ip);

  // print the received signal strength:
  long rssi = WiFi.RSSI();
  Serial.print("signal strength (RSSI):");
  Serial.print(rssi);
  Serial.println(" dBm");
  // print where to go in a browser:
  Serial.print("To see this page in action, open a browser to http://");
  Serial.println(ip);
}