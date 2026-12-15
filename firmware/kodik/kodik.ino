/*
  ESP32 Weather Station
  Board: ESP32 NodeMCU 38-pin (ESP-WROOM-32)
  Display: 2.8 inch 240x320 SPI TFT, ILI9341
  Sensors: 2x DHT22
  Buttons: 4 individual momentary buttons connected to GND

  Libraries to install using Arduino IDE > Library Manager:
    - Adafruit GFX Library
    - Adafruit ILI9341
    - DHT sensor library (by Adafruit)
    - Adafruit Unified Sensor
    - ArduinoJson (version 6 or 7)

  IMPORTANT:
    This sketch uses the pin numbers from the wiring description.
    GPIO12 is an ESP32 boot-strapping pin. A DHT22 breakout's pull-up
    resistor may hold it HIGH while the ESP32 resets and prevent booting.
    If this happens, move the OUTSIDE DHT22 data wire from GPIO12 to GPIO27
    and change DHT_OUTSIDE_PIN below to 27.

    GPIO0 is also a boot-mode pin. Do not hold button 1 while powering on
    or resetting the ESP32. For a more robust final build, move button 1
    from GPIO0 to GPIO25 and change BUTTON_1_PIN below to 25.

  TFT SPI wiring in this sketch uses the ESP32 default VSPI pins:
    MOSI = GPIO23, SCK = GPIO18.
*/

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <DHT.h>
#include <time.h>
#include <math.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

// -----------------------------------------------------------------------------
// 1. USER SETTINGS - ENTER YOUR WIFI AND OPENWEATHER DETAILS HERE
// -----------------------------------------------------------------------------

const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* OPENWEATHER_API_KEY = "YOUR_OPENWEATHER_API_KEY";

// -----------------------------------------------------------------------------
// 2. PIN CONFIGURATION - MATCHES THE WIRING IN YOUR MESSAGE
// -----------------------------------------------------------------------------

// TFT ILI9341
#define TFT_CS    2
#define TFT_RST   4
#define TFT_DC    15
#define TFT_MOSI  23
#define TFT_SCLK  18

// DHT22 sensors
#define DHT_OUTSIDE_PIN 25
#define DHT_INSIDE_PIN  26
#define DHT_TYPE DHT22

// Buttons 1 to 4
#define BUTTON_1_PIN 0
#define BUTTON_2_PIN 16
#define BUTTON_3_PIN 17
#define BUTTON_4_PIN 5

// Button inputs are assumed to connect the GPIO to GND when pressed.
const uint8_t buttonPins[4] = {
  BUTTON_1_PIN, BUTTON_2_PIN, BUTTON_3_PIN, BUTTON_4_PIN
};

// -----------------------------------------------------------------------------
// 3. OBJECTS AND GLOBAL STATE
// -----------------------------------------------------------------------------

// Hardware SPI uses the ESP32 default VSPI pins (SCK=18, MOSI=23).
Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

DHT dhtOutside(DHT_OUTSIDE_PIN, DHT_TYPE);
DHT dhtInside(DHT_INSIDE_PIN, DHT_TYPE);

struct ButtonState {
  bool lastRawState;
  bool stableState;
  unsigned long lastChangeMs;
};
ButtonState buttons[4];

struct ForecastPeriod {
  char timeLabel[18];
  char description[32];
  float temperature;
  int humidity;
  int rainPercent;
  float windSpeed;
};

ForecastPeriod forecast[3];
int forecastCount = 0;

float outsideTemperature = NAN;
float outsideHumidity = NAN;
float insideTemperature = NAN;
float insideHumidity = NAN;

const unsigned long SENSOR_INTERVAL_MS = 2500;
const unsigned long BUTTON_DEBOUNCE_MS = 35;
unsigned long lastSensorReadMs = 0;

enum ScreenPage {
  PAGE_HOME,
  PAGE_WEATHER,
  PAGE_ERROR
};
ScreenPage currentPage = PAGE_HOME;

String lastErrorMessage;

// -----------------------------------------------------------------------------
// 4. DISPLAY HELPERS
// -----------------------------------------------------------------------------

void drawHeader(const char* title) {
  tft.fillRect(0, 0, 320, 34, ILI9341_DARKCYAN);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setTextWrap(false);
  tft.setCursor(9, 9);
  tft.print(title);
}

void drawSensorCard(int x, int y, int w, int h,
                    const char* title, float temperature, float humidity,
                    uint16_t cardColor) {
  tft.fillRoundRect(x, y, w, h, 8, cardColor);
  tft.drawRoundRect(x, y, w, h, 8, ILI9341_WHITE);

  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(x + 10, y + 10);
  tft.print(title);

  tft.drawFastHLine(x + 9, y + 37, w - 18, ILI9341_LIGHTGREY);

  tft.setTextSize(3);
  tft.setCursor(x + 10, y + 49);
  if (isfinite(temperature)) {
    tft.print(temperature, 1);
  } else {
    tft.print("--.-");
  }
  tft.setTextSize(2);
  tft.print(" C");

  tft.setTextSize(1);
  tft.setCursor(x + 10, y + 82);
  tft.setTextColor(ILI9341_YELLOW);
  tft.print("TEMPERATURE");

  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(x + 10, y + 99);
  if (isfinite(humidity)) {
    tft.print(humidity, 0);
    tft.print(" %");
  } else {
    tft.print("-- %");
  }

  tft.setTextSize(1);
  tft.setCursor(x + 10, y + 123);
  tft.setTextColor(ILI9341_YELLOW);
  tft.print("HUMIDITY");
}

void drawHomeScreen() {
  tft.fillScreen(ILI9341_BLACK);
  drawHeader("ESP32 WEATHER STATION");

  drawSensorCard(10, 46, 145, 144, "OUTSIDE",
                 outsideTemperature, outsideHumidity, ILI9341_DARKCYAN);
  drawSensorCard(165, 46, 145, 144, "INSIDE",
                 insideTemperature, insideHumidity, ILI9341_MAROON);

  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(1);
  tft.setCursor(10, 207);
  tft.print("BTN 1: BRATISLAVA WEATHER");
  tft.setCursor(10, 222);
  tft.setTextColor(ILI9341_LIGHTGREY);
  tft.print("DHT22 readings update every 2.5 seconds");
}

void drawStatusScreen(const char* title, const char* message) {
  tft.fillScreen(ILI9341_BLACK);
  drawHeader(title);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(12, 75);
  tft.print(message);
}

void drawErrorScreen(const String& message) {
  currentPage = PAGE_ERROR;
  tft.fillScreen(ILI9341_BLACK);
  drawHeader("WEATHER ERROR");
  tft.setTextColor(ILI9341_RED);
  tft.setTextSize(2);
  tft.setCursor(12, 62);
  tft.print("Could not get");
  tft.setCursor(12, 86);
  tft.print("the forecast.");

  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(1);
  tft.setCursor(12, 130);
  tft.print(message.substring(0, 45));
  tft.setCursor(12, 220);
  tft.print("Press button 1 to return home");
}

void drawWeatherScreen() {
  currentPage = PAGE_WEATHER;
  tft.fillScreen(ILI9341_BLACK);
  drawHeader("BRATISLAVA FORECAST");

  for (int i = 0; i < forecastCount; i++) {
    const int y = 39 + (i * 59);

    tft.fillRoundRect(8, y, 304, 54, 6, ILI9341_NAVY);
    tft.drawRoundRect(8, y, 304, 54, 6, ILI9341_LIGHTGREY);

    tft.setTextColor(ILI9341_YELLOW);
    tft.setTextSize(1);
    tft.setCursor(17, y + 8);
    tft.print(forecast[i].timeLabel);

    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(2);
    tft.setCursor(112, y + 5);
    tft.print(forecast[i].temperature, 1);
    tft.print(" C");

    tft.setTextColor(ILI9341_CYAN);
    tft.setTextSize(1);
    tft.setCursor(205, y + 10);
    String description = forecast[i].description;
    if (description.length() > 18) {
      description = description.substring(0, 17) + "...";
    }
    if (description.length() > 0) {
      description[0] = (char)toupper(description[0]);
    }
    tft.print(description);

    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(1);
    tft.setCursor(17, y + 34);
    tft.print("RH ");
    tft.print(forecast[i].humidity);
    tft.print("%   Rain ");
    tft.print(forecast[i].rainPercent);
    tft.print("%   Wind ");
    tft.print(forecast[i].windSpeed, 1);
    tft.print(" m/s");
  }

  tft.setTextColor(ILI9341_LIGHTGREY);
  tft.setTextSize(1);
  tft.setCursor(10, 222);
  tft.print("Forecast: next 3 x 3-hour periods | BTN 1: HOME");
}

// -----------------------------------------------------------------------------
// 5. DHT22 SENSOR READING
// -----------------------------------------------------------------------------

void readSensors() {
  // DHT22 needs at least about 2 seconds between readings.
  float outT = dhtOutside.readTemperature();
  float outH = dhtOutside.readHumidity();
  float inT  = dhtInside.readTemperature();
  float inH  = dhtInside.readHumidity();

  outsideTemperature = isfinite(outT) ? outT : NAN;
  outsideHumidity    = isfinite(outH) ? outH : NAN;
  insideTemperature  = isfinite(inT) ? inT : NAN;
  insideHumidity     = isfinite(inH) ? inH : NAN;

  lastSensorReadMs = millis();

  if (currentPage == PAGE_HOME) {
    drawHomeScreen();
  }
}

// -----------------------------------------------------------------------------
// 6. BUTTON HANDLING
// -----------------------------------------------------------------------------

void initialiseButtons() {
  for (int i = 0; i < 4; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
    bool initialState = digitalRead(buttonPins[i]);
    buttons[i].lastRawState = initialState;
    buttons[i].stableState = initialState;
    buttons[i].lastChangeMs = millis();
  }
}

// Returns true once for each new press. Buttons are active LOW.
bool buttonWasPressed(int index) {
  bool rawState = digitalRead(buttonPins[index]);

  if (rawState != buttons[index].lastRawState) {
    buttons[index].lastRawState = rawState;
    buttons[index].lastChangeMs = millis();
  }

  if ((millis() - buttons[index].lastChangeMs) >= BUTTON_DEBOUNCE_MS &&
      rawState != buttons[index].stableState) {
    buttons[index].stableState = rawState;
    if (buttons[index].stableState == LOW) {
      return true;
    }
  }

  return false;
}

// -----------------------------------------------------------------------------
// 7. WIFI AND OPENWEATHER FORECAST
// -----------------------------------------------------------------------------

bool connectToWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return true;
  }

  drawStatusScreen("CONNECTING TO WIFI", "Please wait...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  const unsigned long startMs = millis();
  while (WiFi.status() != WL_CONNECTED &&
         millis() - startMs < 15000UL) {
    delay(250);
  }

  return WiFi.status() == WL_CONNECTED;
}

bool fetchBratislavaForecast() {
  if (String(OPENWEATHER_API_KEY) == "YOUR_OPENWEATHER_API_KEY" ||
      strlen(OPENWEATHER_API_KEY) == 0) {
    lastErrorMessage = "Add your OpenWeather API key in the sketch";
    return false;
  }

  if (!connectToWiFi()) {
    lastErrorMessage = "WiFi connection failed - check SSID/password";
    return false;
  }

  drawStatusScreen("BRATISLAVA WEATHER", "Downloading forecast...");

  // Three forecast entries = three upcoming 3-hour periods.
  String requestUrl =
    "https://api.openweathermap.org/data/2.5/forecast"
    "?q=Bratislava,SK&units=metric&cnt=3&lang=en&appid=";
  requestUrl += OPENWEATHER_API_KEY;

  WiFiClientSecure secureClient;
  // Convenient for a hobby prototype. For a deployed product, validate the
  // OpenWeather server certificate instead of using setInsecure().
  secureClient.setInsecure();

  HTTPClient http;
  http.setTimeout(15000);

  if (!http.begin(secureClient, requestUrl)) {
    lastErrorMessage = "Could not start HTTPS request";
    return false;
  }

  int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) {
    lastErrorMessage = "OpenWeather HTTP error: " + String(httpCode);
    http.end();
    return false;
  }

  // Keep only the fields this display needs, instead of storing the full
  // OpenWeather response in ESP32 RAM.
  DynamicJsonDocument filter(1024);
  filter["city"]["timezone"] = true;
  filter["list"][0]["dt"] = true;
  filter["list"][0]["main"]["temp"] = true;
  filter["list"][0]["main"]["humidity"] = true;
  filter["list"][0]["weather"][0]["description"] = true;
  filter["list"][0]["wind"]["speed"] = true;
  filter["list"][0]["pop"] = true;

  DynamicJsonDocument jsonDoc(8192);
  DeserializationError jsonError = deserializeJson(
    jsonDoc,
    http.getStream(),
    DeserializationOption::Filter(filter)
  );
  http.end();

  if (jsonError) {
    lastErrorMessage = "JSON parse error: " + String(jsonError.c_str());
    return false;
  }

  if (!jsonDoc["list"].is<JsonArray>()) {
    lastErrorMessage = "No forecast list in API response";
    return false;
  }
  JsonArray list = jsonDoc["list"].as<JsonArray>();
  if (list.size() == 0) {
    lastErrorMessage = "No forecast data in API response";
    return false;
  }

  long timezoneOffsetSeconds = jsonDoc["city"]["timezone"] | 0L;
  forecastCount = 0;

  for (JsonObject period : list) {
    if (forecastCount >= 3) {
      break;
    }

    ForecastPeriod& item = forecast[forecastCount];

    unsigned long utcTimestamp = period["dt"] | 0UL;
    time_t localTimestamp = (time_t)utcTimestamp + timezoneOffsetSeconds;
    struct tm* localTime = gmtime(&localTimestamp);

    if (localTime != nullptr) {
      snprintf(item.timeLabel, sizeof(item.timeLabel), "%02d/%02d %02d:%02d",
               localTime->tm_mday, localTime->tm_mon + 1,
               localTime->tm_hour, localTime->tm_min);
    } else {
      snprintf(item.timeLabel, sizeof(item.timeLabel), "Forecast %d", forecastCount + 1);
    }

    item.temperature = period["main"]["temp"] | NAN;
    item.humidity = period["main"]["humidity"] | 0;
    item.windSpeed = period["wind"]["speed"] | 0.0f;

    float rainProbability = period["pop"] | 0.0f;
    item.rainPercent = (int)roundf(rainProbability * 100.0f);

    const char* description =
      period["weather"][0]["description"] | "not available";
    snprintf(item.description, sizeof(item.description), "%s", description);

    forecastCount++;
  }

  if (forecastCount == 0) {
    lastErrorMessage = "Forecast response contained no usable periods";
    return false;
  }

  return true;
}

void showBratislavaWeather() {
  if (fetchBratislavaForecast()) {
    currentPage = PAGE_WEATHER;
    drawWeatherScreen();
  } else {
    drawErrorScreen(lastErrorMessage);
  }
}

// -----------------------------------------------------------------------------
// 8. ARDUINO SETUP AND MAIN LOOP
// -----------------------------------------------------------------------------

void setup() {
  Serial.begin(115200);

  tft.begin();
  tft.setRotation(1);       // Landscape: 320 x 240
  tft.setTextWrap(false);

  dhtOutside.begin();
  dhtInside.begin();

  initialiseButtons();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);  // Connect in the background.

  drawStatusScreen("WEATHER STATION", "Starting sensors...");
  delay(2000);  // Give the DHT22 sensors time to stabilise.

  readSensors();
}

void loop() {
  // Refresh DHT22 readings periodically, including while the weather page is open.
  if (millis() - lastSensorReadMs >= SENSOR_INTERVAL_MS) {
    readSensors();
  }

  // BUTTON 1: open the forecast from Home; press again to return Home.
  if (buttonWasPressed(0)) {
    if (currentPage == PAGE_HOME) {
      showBratislavaWeather();
    } else {
      currentPage = PAGE_HOME;
      drawHomeScreen();
    }
  }

  // Buttons 2, 3 and 4 are intentionally reserved for future features.
  // Add their actions here when you expand the project.
  if (buttonWasPressed(1)) {
    // TODO: Button 2
  }
  if (buttonWasPressed(2)) {
    // TODO: Button 3
  }
  if (buttonWasPressed(3)) {
    // TODO: Button 4
  }

  delay(5);
}
