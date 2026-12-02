#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

const char* WIFI_NAME = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const int DHT_PIN = 4;
// The DHT22 gives a new reading at most every 2 seconds.
const unsigned long READ_INTERVAL_MS = 2000;

DHT dht(DHT_PIN, DHT22);
WebServer server(80);

float celsius = 0;
float humidity = 0;
bool hasReading = false;
unsigned long lastReadMs = 0;
unsigned long lastGoodMs = 0;

const char PAGE[] = R"rawliteral(
<!doctype html>
<html>
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP32 weather</title>
<style>
  body { font-family: sans-serif; text-align: center; }
  .value { font-size: 64px; font-weight: bold; }
</style>
</head>
<body>
<h1>Room conditions</h1>
<p>Temperature</p>
<p class="value"><span id="celsius">--</span> &deg;C</p>
<p>Humidity</p>
<p class="value"><span id="humidity">--</span> %</p>
<p id="status">Waiting for the first reading</p>
<script>
async function update() {
  try {
    const response = await fetch("/data.json");
    if (!response.ok) {
      throw new Error("No reading yet");
    }
    const data = await response.json();
    document.getElementById("celsius").textContent = data.celsius.toFixed(1);
    document.getElementById("humidity").textContent = data.humidity.toFixed(1);
    document.getElementById("status").textContent = "Reading taken " + data.ageSeconds + " s ago";
  } catch (error) {
    document.getElementById("status").textContent = "No reading yet";
  }
}
update();
setInterval(update, 5000);
</script>
</body>
</html>
)rawliteral";

void readSensor() {
  float newCelsius = dht.readTemperature();
  float newHumidity = dht.readHumidity();
  if (isnan(newCelsius) || isnan(newHumidity)) {
    Serial.println("DHT22 reading failed");
    return;
  }
  celsius = newCelsius;
  humidity = newHumidity;
  hasReading = true;
  lastGoodMs = millis();
}

void handleRoot() {
  server.send(200, "text/html", PAGE);
}

void handleData() {
  if (!hasReading) {
    server.send(503, "application/json", "{\"error\":\"no reading yet\"}");
    return;
  }
  char json[96];
  snprintf(json, sizeof(json), "{\"celsius\":%.1f,\"humidity\":%.1f,\"ageSeconds\":%lu}",
           celsius, humidity, (millis() - lastGoodMs) / 1000);
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Dashboard: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/data.json", handleData);
  server.begin();
}

void loop() {
  server.handleClient();

  // millis() instead of delay(), so the server never waits on the sensor.
  if (millis() - lastReadMs >= READ_INTERVAL_MS) {
    lastReadMs = millis();
    readSensor();
  }
}
