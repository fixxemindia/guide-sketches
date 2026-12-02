#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* WIFI_NAME = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// The level that lit the LED in led-check.ino.
const int LED_ON = LOW;
const int LED_OFF = (LED_ON == LOW) ? HIGH : LOW;

ESP8266WebServer server(80);
bool ledIsOn = false;

void setLed(bool on) {
  ledIsOn = on;
  digitalWrite(LED_BUILTIN, on ? LED_ON : LED_OFF);
}

String page() {
  String html =
    "<!doctype html><html><head><meta charset=\"utf-8\">"
    "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"
    "<title>NodeMCU LED</title>"
    "<style>body{font-family:sans-serif;text-align:center}"
    "a{display:inline-block;margin:8px;padding:16px 32px;font-size:24px;"
    "border:2px solid #333;border-radius:8px;color:#000;text-decoration:none}</style>"
    "</head><body><h1>The LED is ";
  html += ledIsOn ? "on" : "off";
  html += "</h1><p><a href=\"/on\">Turn on</a></p>"
          "<p><a href=\"/off\">Turn off</a></p></body></html>";
  return html;
}

void handleRoot() {
  server.send(200, "text/html", page());
}

void handleOn() {
  setLed(true);
  server.send(200, "text/html", page());
}

void handleOff() {
  setLed(false);
  server.send(200, "text/html", page());
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  setLed(false);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Open this address on your phone: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.begin();
}

void loop() {
  // Answers any waiting request, then returns at once.
  server.handleClient();
}
