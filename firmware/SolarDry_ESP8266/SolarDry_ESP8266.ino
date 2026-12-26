/*
 * SolarDry — Smart Solar Agarbatti Drying & Monitoring System
 * Team 10: Leonhard Euler (RNSIT CSE-D | BSDL101 / BFYSL001)
 *
 * Hardware (CIMS-MXNGIJRW + Fan/Relay Extension):
 *   - NodeMCU ESP8266
 *   - DHT11 Temp & Humidity Sensor -> D2 (GPIO4)
 *   - 5V Relay Module (Fan Control) -> D5 (GPIO14)  [optional until attached]
 *   - Red LED (+ 220 ohm to GND)   -> D6 (GPIO12)  [ON = Humid / Drying Active]
 *   - Green LED (+ 220 ohm to GND) -> D7 (GPIO13)  [ON = Sticks Dry / Ready]
 *   - SPST Switch (to GND)         -> D1 (GPIO5)   [Closed = Manual Fan Boost]
 *
 * Libraries required (Arduino IDE Library Manager):
 *   1. "DHT sensor library" by Adafruit (+ Adafruit Unified Sensor)
 *   2. "ThingSpeak" by MathWorks
 *   Board: NodeMCU 1.0 (ESP-12E Module)
 */

#include <ESP8266WiFi.h>
#include <DHT.h>
#include <ThingSpeak.h>

// -------------------- Pin Configuration --------------------
#define DHTPIN         D2   // GPIO4  - DHT11 Data Pin
#define DHTTYPE        DHT11
#define SWITCH_PIN     D1   // GPIO5  - SPST Switch to GND (INPUT_PULLUP)
#define RELAY_PIN      D5   // GPIO14 - 5V Relay IN (controls DC exhaust fan)
#define RED_LED_PIN    D6   // GPIO12 - Drying / High Humidity indicator
#define GREEN_LED_PIN  D7   // GPIO13 - Dry / Ready indicator

// Most blue 5V 1-channel relay boards are Active-LOW (LOW = ON).
// Change to false if your relay turns ON with HIGH.
#define RELAY_ACTIVE_LOW true

// -------------------- Drying Thresholds --------------------
// Hysteresis prevents rapid relay chatter near the threshold.
const float HUMIDITY_FAN_ON  = 65.0;  // % RH: turn fan ON above this
const float HUMIDITY_FAN_OFF = 58.0;  // % RH: mark dry & turn fan OFF below this

// -------------------- WiFi & ThingSpeak --------------------
// At ComedKares Hub: "learning center-1_2.4g" / "Comedkares@123"
// At RNSIT Demo-Day: switch to your phone's 2.4 GHz hotspot!
const char* WIFI_SSID     = "learning center-1_2.4g";
const char* WIFI_PASSWORD = "Comedkares@123";

unsigned long THINGSPEAK_CHANNEL_ID = 3593664;
const char*   THINGSPEAK_WRITE_KEY  = "I4TEXRT3QI4S937E";

const unsigned long UPLOAD_INTERVAL_MS = 15000;  // ThingSpeak min: 15 seconds

// -------------------- Globals --------------------
DHT dht(DHTPIN, DHTTYPE);
WiFiClient client;

bool fanActive = false;
unsigned long lastUploadMs = 0;

void setRelay(bool on) {
  if (RELAY_ACTIVE_LOW) {
    digitalWrite(RELAY_PIN, on ? LOW : HIGH);
  } else {
    digitalWrite(RELAY_PIN, on ? HIGH : LOW);
  }
}

void updateStatusLEDs(bool drying) {
  digitalWrite(RED_LED_PIN, drying ? HIGH : LOW);
  digitalWrite(GREEN_LED_PIN, drying ? LOW : HIGH);
}

void ensureWiFiConnected() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 12000) {
    delay(400);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("WiFi Connected! IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("WiFi connection timed out; running local control & retrying next cycle.");
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== SolarDry: Agarbatti Drying Monitor ===");

  pinMode(SWITCH_PIN, INPUT_PULLUP);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);

  setRelay(false);
  updateStatusLEDs(false);

  dht.begin();
  ThingSpeak.begin(client);
  ensureWiFiConnected();
}

void loop() {
  // 1. Read SPST manual boost switch (LOW when closed to GND)
  bool manualBoost = (digitalRead(SWITCH_PIN) == LOW);

  // 2. Read DHT11 sensor
  float temperature = dht.readTemperature();
  float humidity    = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11 read failed! Check VCC(3.3V), GND, and DATA(D2).");
    // Blink Red LED briefly to signal sensor fault
    digitalWrite(RED_LED_PIN, !digitalRead(RED_LED_PIN));
    delay(2000);
    return;
  }

  // 3. Decide drying / fan state (manual boost OR humidity hysteresis)
  if (manualBoost) {
    fanActive = true;
  } else if (!fanActive && humidity >= HUMIDITY_FAN_ON) {
    fanActive = true;
  } else if (fanActive && humidity <= HUMIDITY_FAN_OFF) {
    fanActive = false;
  }

  setRelay(fanActive);
  updateStatusLEDs(fanActive);

  // 4. Print live diagnostics to Serial Monitor
  Serial.println("----------------------------------------");
  Serial.printf("Temp: %.1f C | Humidity: %.1f %%\n", temperature, humidity);
  Serial.printf("Mode: %s | Fan/Relay: %s | Status: %s\n",
                manualBoost ? "MANUAL BOOST" : "AUTO",
                fanActive ? "ON" : "OFF",
                fanActive ? "DRYING (Red LED)" : "DRY / READY (Green LED)");

  // 5. Upload to ThingSpeak every 15 seconds
  if (millis() - lastUploadMs >= UPLOAD_INTERVAL_MS || lastUploadMs == 0) {
    ensureWiFiConnected();
    if (WiFi.status() == WL_CONNECTED) {
      ThingSpeak.setField(1, temperature);
      ThingSpeak.setField(2, humidity);
      ThingSpeak.setField(3, fanActive ? 1 : 0);

      int code = ThingSpeak.writeFields(THINGSPEAK_CHANNEL_ID, THINGSPEAK_WRITE_KEY);
      Serial.print("ThingSpeak HTTP response: ");
      Serial.println(code);
      lastUploadMs = millis();
    }
  }

  delay(2000);
}
