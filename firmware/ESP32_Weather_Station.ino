/*
  ESP32 Weather Station
  ---------------------
  Assumed hardware:
    - ESP32 DevKit / ESP32-WROOM board
    - 2 x DHT22 temperature + humidity sensors
    - SSD1306 128x64 I2C OLED, address 0x3C
    - WS2812B / NeoPixel-compatible addressable LED strip
    - 4 momentary push buttons
    - Rotary encoder with CLK, DT and push switch

  Controls:
    Button 1 (WEATHER): short press = fetch next-24-hour forecast;
                        hold >= 1 second = open town picker.
    Rotary encoder:     rotate = choose town; press = confirm town and
                        fetch its forecast.
    Button 2 (LED):     cycle BOTH / INDOOR / OUTDOOR / OFF LED modes.
    Button 3 (UNITS):   toggle Celsius / Fahrenheit.
    Button 4 (PAGE):    switch HOME / FORECAST page.

  Install libraries from Arduino Library Manager:
    - DHT sensor library by Adafruit
    - Adafruit Unified Sensor
    - Adafruit GFX Library
    - Adafruit SSD1306
    - Adafruit NeoPixel
    - ArduinoJson (v6 or v7)

  IMPORTANT:
    - Edit WIFI_SSID and WIFI_PASSWORD below.
    - Adjust pin assignments and LED_COUNT to match your hardware.
    - This sketch assumes a 128x64 SSD1306 OLED and a 3-wire WS2812B-style
      addressable LED strip. It will not directly drive a 4-pin analogue RGB strip.
    - The HTTPS client uses setInsecure() to keep this beginner example simple.
      That skips certificate verification; use certificate validation in a
      production / security-sensitive project.
*/

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <Adafruit_NeoPixel.h>
#include <Preferences.h>
#include <math.h>

// ---------------- USER SETTINGS ----------------
const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// ---------------- PIN ASSIGNMENTS ----------------
#define DHT_INDOOR_PIN   16
#define DHT_OUTDOOR_PIN  17
#define DHT_TYPE         DHT22

#define OLED_SDA         21
#define OLED_SCL         22
#define OLED_ADDRESS     0x3C

#define LED_PIN          18
#define LED_COUNT        30       

#define BTN_WEATHER_PIN  25
#define BTN_LED_PIN      26
#define BTN_UNITS_PIN    27
#define BTN_PAGE_PIN     14

#define ENCODER_CLK_PIN  32
#define ENCODER_DT_PIN   33
#define ENCODER_SW_PIN   13

// ---------------- OBJECTS ----------------
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

DHT dhtIndoor(DHT_INDOOR_PIN, DHT_TYPE);
DHT dhtOutdoor(DHT_OUTDOOR_PIN, DHT_TYPE);
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);
Preferences preferences;

//okresne mesta
const char* CITY_NAMES[] = {
  "Banska Bystrica",
  "Banska Stiavnica",
  "Banovce nad Bebravou",
  "Bardejov",
  "Bratislava",
  "Brezno",
  "Bytca",
  "Cadca",
  "Detva",
  "Dolny Kubin",
  "Dunajska Streda",
  "Galanta",
  "Gelnica",
  "Hlohovec",
  "Humenne",
  "Ilava",
  "Kezmarok",
  "Komarno",
  "Kosice",
  "Krupina",
  "Kysucke Nove Mesto",
  "Levice",
  "Levoca",
  "Liptovsky Mikulas",
  "Lucenec",
  "Malacky",
  "Martin",
  "Medzilaborce",
  "Michalovce",
  "Myjava",
  "Namestovo",
  "Nitra",
  "Nove Mesto nad Vahom",
  "Nove Zamky",
  "Partizanske",
  "Pezinok",
  "Piestany",
  "Poltar",
  "Poprad",
  "Povazska Bystrica",
  "Presov",
  "Prievidza",
  "Puchov",
  "Revuca",
  "Rimavska Sobota",
  "Roznava",
  "Ruzomberok",
  "Sabinov",
  "Sala",
  "Senec",
  "Senica",
  "Skalica",
  "Snina",
  "Sobrance",
  "Spisska Nova Ves",
  "Stara Lubovna",
  "Stropkov",
  "Svidnik",
  "Topolcany",
  "Trebisov",
  "Trencin",
  "Trnava",
  "Turcianske Teplice",
  "Tvrdosin",
  "Velky Krtis",
  "Vranov nad Toplou",
  "Zlate Moravce",
  "Zvolen",
  "Zarnovica",
  "Ziar nad Hronom",
  "Zilina"
};
const int CITY_COUNT = sizeof(CITY_NAMES) / sizeof(CITY_NAMES[0]);

// ---------------- STATE ----------------
float indoorTempC = NAN;
float indoorHumidity = NAN;
float outdoorTempC = NAN;
float outdoorHumidity = NAN;

bool useFahrenheit = false;
bool hasForecast = false;
bool forecastPage = false;
bool cityMenuOpen = false;

int selectedCityIndex = 4;  //default bratislava
int menuCityIndex = 4;
float selectedLatitude = 0.0f;
float selectedLongitude = 0.0f;

const int MAX_FORECAST_HOURS = 24;
float forecastTemps[MAX_FORECAST_HOURS];
int forecastRain[MAX_FORECAST_HOURS];
String forecastTimes[MAX_FORECAST_HOURS];
int forecastCount = 0;
int forecastMaxRain = 0;

unsigned long lastSensorRead = 0;
unsigned long lastDisplayUpdate = 0;
unsigned long lastLedUpdate = 0;
unsigned long lastEncoderMove = 0;
int lastEncoderCLK = HIGH;

String statusMessage = "";

// ---------------- BUTTON DEBOUNCING ----------------
struct ButtonState {
  uint8_t pin;
  bool stableHigh;
  bool lastRawHigh;
  unsigned long lastChange;
  unsigned long pressedAt;
  bool longActionDone;
  bool justPressed;
  bool justReleased;
};

ButtonState weatherButton;
ButtonState ledButton;
ButtonState unitsButton;
ButtonState pageButton;
ButtonState encoderButton;

const unsigned long DEBOUNCE_MS = 30;
const unsigned long WEATHER_HOLD_MS = 1000;

void beginButton(ButtonState &button, uint8_t pin) {
  button.pin = pin;
  pinMode(pin, INPUT_PULLUP);
  bool initial = digitalRead(pin);
  button.stableHigh = initial;
  button.lastRawHigh = initial;
  button.lastChange = millis();
  button.pressedAt = 0;
  button.longActionDone = false;
  button.justPressed = false;
  button.justReleased = false;
}

void pollButton(ButtonState &button) {
  button.justPressed = false;
  button.justReleased = false;

  bool rawHigh = digitalRead(button.pin);
  if (rawHigh != button.lastRawHigh) {
    button.lastRawHigh = rawHigh;
    button.lastChange = millis();
  }

  if ((millis() - button.lastChange) >= DEBOUNCE_MS && rawHigh != button.stableHigh) {
    button.stableHigh = rawHigh;
    if (!rawHigh) {
      button.justPressed = true;
      button.pressedAt = millis();
      button.longActionDone = false;
    } else {
      button.justReleased = true;
    }
  }
}

// ---------------- DISPLAY HELPERS ----------------
int getLedMode();
void showStatus(const String &line1, const String &line2 = "") {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 18);
  display.println(line1);
  if (line2.length()) {
    display.setCursor(0, 32);
    display.println(line2);
  }
  display.display();
}

float displayedTemperature(float celsius) {
  if (isnan(celsius)) return NAN;
  return useFahrenheit ? (celsius * 9.0f / 5.0f + 32.0f) : celsius;
}

void printTemperature(float celsius) {
  if (isnan(celsius)) {
    display.print("--.-");
  } else {
    display.print(displayedTemperature(celsius), 1);
  }
  display.print(useFahrenheit ? "F" : "C");
}

void drawHomePage() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  String heading = "HOME: ";
  heading += CITY_NAMES[selectedCityIndex];
  if (heading.length() > 17) heading = heading.substring(0, 17);
  display.setCursor(0, 0);
  display.print(heading);
  display.setCursor(112, 0);
  display.print(WiFi.status() == WL_CONNECTED ? "Wi" : "--");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  display.setCursor(0, 16);
  display.print("IN : ");
  printTemperature(indoorTempC);
  display.print(" RH ");
  if (isnan(indoorHumidity)) display.print("--");
  else display.print((int)round(indoorHumidity));
  display.print("%");

  display.setCursor(0, 29);
  display.print("OUT: ");
  printTemperature(outdoorTempC);
  display.print(" RH ");
  if (isnan(outdoorHumidity)) display.print("--");
  else display.print((int)round(outdoorHumidity));
  display.print("%");

  display.setCursor(0, 43);
  display.print("DIF ");
  if (isnan(indoorTempC) || isnan(outdoorTempC)) {
    display.print("--.-");
  } else {
    float difference = indoorTempC - outdoorTempC;
    if (useFahrenheit) difference *= 9.0f / 5.0f;
    display.print(difference, 1);
  }
  display.print(useFahrenheit ? "F LED:" : "C LED:");
  switch (getLedMode()) {
    case 0: display.print("BOTH"); break;
    case 1: display.print("IN"); break;
    case 2: display.print("OUT"); break;
    default: display.print("OFF"); break;
  }

  display.drawLine(0, 55, 127, 55, SSD1306_WHITE);
  display.setCursor(0, 56);
  display.print("B1 tap=wx hold=city");
  display.display();
}

void drawForecastPage() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  String heading = "NEXT 24H: ";
  heading += CITY_NAMES[selectedCityIndex];
  if (heading.length() > 21) heading = heading.substring(0, 21);
  display.setCursor(0, 0);
  display.print(heading);
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  if (!hasForecast || forecastCount == 0) {
    display.setCursor(0, 25);
    display.print("No forecast loaded.");
    display.setCursor(0, 39);
    display.print("Press WEATHER button.");
    display.display();
    return;
  }

  float minTemp = forecastTemps[0];
  float maxTemp = forecastTemps[0];
  for (int i = 1; i < forecastCount; i++) {
    if (forecastTemps[i] < minTemp) minTemp = forecastTemps[i];
    if (forecastTemps[i] > maxTemp) maxTemp = forecastTemps[i];
  }
  if (fabs(maxTemp - minTemp) < 0.5f) {
    maxTemp += 0.5f;
    minTemp -= 0.5f;
  }

  // Temperature graph. The full width represents the next 24 hourly points.
  const int xLeft = 19;
  const int xRight = 125;
  const int yTop = 17;
  const int yBottom = 47;

  display.setCursor(0, 13);
  display.print((int)round(maxTemp));
  display.setCursor(0, 43);
  display.print((int)round(minTemp));

  if (forecastCount == 1) {
    int y = yBottom - (int)((forecastTemps[0] - minTemp) / (maxTemp - minTemp) * (yBottom - yTop));
    display.fillCircle(xLeft, y, 2, SSD1306_WHITE);
  } else {
    for (int i = 0; i < forecastCount - 1; i++) {
      int x1 = xLeft + (int)((float)i * (xRight - xLeft) / (forecastCount - 1));
      int x2 = xLeft + (int)((float)(i + 1) * (xRight - xLeft) / (forecastCount - 1));
      int y1 = yBottom - (int)((forecastTemps[i] - minTemp) / (maxTemp - minTemp) * (yBottom - yTop));
      int y2 = yBottom - (int)((forecastTemps[i + 1] - minTemp) / (maxTemp - minTemp) * (yBottom - yTop));
      display.drawLine(x1, y1, x2, y2, SSD1306_WHITE);
    }
  }

  display.setCursor(19, 49);
  display.print(forecastTimes[0]);
  display.setCursor(98, 49);
  display.print(forecastTimes[forecastCount - 1]);

  display.setCursor(0, 57);
  display.print("Open-Meteo Rain:");
  display.print(forecastMaxRain);
  display.print("%");
  display.display();
}

void drawCityMenu() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("SELECT DISTRICT TOWN");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  for (int row = 0; row < 5; row++) {
    int offset = row - 2;
    int cityIndex = (menuCityIndex + offset + CITY_COUNT) % CITY_COUNT;
    display.setCursor(0, 14 + row * 9);
    display.print(cityIndex == menuCityIndex ? "> " : "  ");
    String label = CITY_NAMES[cityIndex];
    if (label.length() > 19) label = label.substring(0, 19);
    display.print(label);
  }

  display.drawLine(0, 59, 127, 59, SSD1306_WHITE);
  display.setCursor(0, 60);
  display.print("Press encoder to select");
  display.display();
}

void renderDisplay() {
  if (cityMenuOpen) drawCityMenu();
  else if (forecastPage) drawForecastPage();
  else drawHomePage();
}

// ---------------- LED STRIP ----------------
// 0 = both halves, 1 = indoor across whole strip, 2 = outdoor across whole strip,
// 3 = off.
int ledMode = 0;
int getLedMode() { return ledMode; }

uint32_t temperatureColor(float tempC) {
  float bounded = constrain(tempC, -10.0f, 35.0f);
  // NeoPixel HSV hue: about 2/3 = blue, 1/3 = green, 0 = red.
  uint16_t hue = (uint16_t)map((int)round(bounded * 10.0f), -100, 350, 43690, 0);
  return strip.gamma32(strip.ColorHSV(hue));
}

void drawTemperatureBar(int start, int length, float tempC) {
  if (length <= 0 || isnan(tempC)) return;
  float bounded = constrain(tempC, -10.0f, 35.0f);
  int lit = (int)round(((bounded + 10.0f) / 45.0f) * length);
  lit = constrain(lit, 0, length);
  uint32_t color = temperatureColor(tempC);
  for (int i = 0; i < length; i++) {
    strip.setPixelColor(start + i, i < lit ? color : 0);
  }
}

void updateLedStrip() {
  strip.clear();
  if (ledMode == 0) {
    int indoorCount = LED_COUNT / 2;
    int outdoorCount = LED_COUNT - indoorCount;
    drawTemperatureBar(0, indoorCount, indoorTempC);
    drawTemperatureBar(indoorCount, outdoorCount, outdoorTempC);
  } else if (ledMode == 1) {
    drawTemperatureBar(0, LED_COUNT, indoorTempC);
  } else if (ledMode == 2) {
    drawTemperatureBar(0, LED_COUNT, outdoorTempC);
  }
  strip.show();
}

// ---------------- SENSORS ----------------
void readSensors() {
  float t = dhtIndoor.readTemperature();
  float h = dhtIndoor.readHumidity();
  if (!isnan(t)) indoorTempC = t;
  if (!isnan(h)) indoorHumidity = h;

  t = dhtOutdoor.readTemperature();
  h = dhtOutdoor.readHumidity();
  if (!isnan(t)) outdoorTempC = t;
  if (!isnan(h)) outdoorHumidity = h;
}

// ---------------- NETWORK / OPEN-METEO ----------------
String urlEncode(const String &input) {
  const char hex[] = "0123456789ABCDEF";
  String output;
  for (size_t i = 0; i < input.length(); i++) {
    uint8_t c = (uint8_t)input[i];
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~') {
      output += (char)c;
    } else if (c == ' ') {
      output += "%20";
    } else {
      output += '%';
      output += hex[(c >> 4) & 0x0F];
      output += hex[c & 0x0F];
    }
  }
  return output;
}

bool getJsonFromUrl(const String &url, DynamicJsonDocument &doc) {
  WiFiClientSecure secureClient;
  secureClient.setInsecure(); // Prototype only: does not verify server certificate.

  HTTPClient http;
  http.setTimeout(15000);
  if (!http.begin(secureClient, url)) {
    statusMessage = "Could not start HTTPS";
    return false;
  }

  int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) {
    statusMessage = "HTTP error: " + String(httpCode);
    http.end();
    return false;
  }

  DeserializationError error = deserializeJson(doc, http.getStream());
  http.end();
  if (error) {
    statusMessage = "JSON parse error";
    return false;
  }
  bool apiError = doc["error"] | false;
  if (apiError) {
    statusMessage = doc["reason"] | "API error";
    return false;
  }
  return true;
}

bool resolveSelectedCity() {
  String city = CITY_NAMES[selectedCityIndex];
  String url = "https://geocoding-api.open-meteo.com/v1/search?name=";
  url += urlEncode(city);
  url += "&count=1&language=sk&countryCode=SK";

  DynamicJsonDocument doc(8192);
  if (!getJsonFromUrl(url, doc)) return false;

  JsonArray results = doc["results"].as<JsonArray>();
  if (results.isNull() || results.size() == 0) {
    statusMessage = "Town not found";
    return false;
  }

  selectedLatitude = results[0]["latitude"] | 0.0f;
  selectedLongitude = results[0]["longitude"] | 0.0f;
  if (selectedLatitude == 0.0f && selectedLongitude == 0.0f) {
    statusMessage = "Invalid town coordinates";
    return false;
  }
  return true;
}

bool downloadForecast() {
  String url = "https://api.open-meteo.com/v1/forecast?latitude=";
  url += String(selectedLatitude, 5);
  url += "&longitude=";
  url += String(selectedLongitude, 5);
  url += "&current=temperature_2m,relative_humidity_2m,weather_code,wind_speed_10m";
  url += "&hourly=temperature_2m,precipitation_probability";
  url += "&forecast_days=2&timezone=Europe%2FBratislava";

  DynamicJsonDocument doc(20000);
  if (!getJsonFromUrl(url, doc)) return false;

  String currentTime = doc["current"]["time"] | "";
  JsonObject hourly = doc["hourly"].as<JsonObject>();
  JsonArray times = hourly["time"].as<JsonArray>();
  JsonArray temps = hourly["temperature_2m"].as<JsonArray>();
  JsonArray rain = hourly["precipitation_probability"].as<JsonArray>();

  if (currentTime.length() < 13 || times.isNull() || temps.isNull()) {
    statusMessage = "Forecast data missing";
    return false;
  }

  int firstFuture = 0;
  while (firstFuture < (int)times.size()) {
    String thisTime = times[firstFuture].as<String>();
    if (thisTime >= currentTime) break;
    firstFuture++;
  }

  forecastCount = 0;
  forecastMaxRain = 0;
  for (int i = firstFuture; i < (int)times.size() && forecastCount < MAX_FORECAST_HOURS; i++) {
    if (temps[i].isNull()) continue;
    int slot = forecastCount++;
    forecastTemps[slot] = temps[i].as<float>();
    forecastRain[slot] = (rain.isNull() || rain[i].isNull()) ? 0 : rain[i].as<int>();
    forecastTimes[slot] = times[i].as<String>().substring(11, 16);
    if (forecastRain[slot] > forecastMaxRain) forecastMaxRain = forecastRain[slot];
  }

  if (forecastCount == 0) {
    statusMessage = "No hourly forecast values";
    return false;
  }

  hasForecast = true;
  forecastPage = true;
  statusMessage = "";
  return true;
}

void fetchWeatherForSelectedCity() {
  if (WiFi.status() != WL_CONNECTED) {
    showStatus("Wi-Fi is not connected", "Check network settings");
    delay(1400);
    return;
  }

  showStatus("Finding town...", CITY_NAMES[selectedCityIndex]);
  if (!resolveSelectedCity()) {
    showStatus("Town lookup failed", statusMessage);
    delay(1800);
    return;
  }

  showStatus("Downloading forecast...", CITY_NAMES[selectedCityIndex]);
  if (!downloadForecast()) {
    showStatus("Forecast failed", statusMessage);
    delay(1800);
    return;
  }
  Serial.println("Forecast updated for " + String(CITY_NAMES[selectedCityIndex]));
}

// ---------------- CITY MENU ----------------
void openCityMenu() {
  cityMenuOpen = true;
  menuCityIndex = selectedCityIndex;
  lastEncoderCLK = digitalRead(ENCODER_CLK_PIN);
  renderDisplay();
}

void confirmCitySelection() {
  selectedCityIndex = menuCityIndex;
  preferences.putUChar("city", (uint8_t)selectedCityIndex);
  cityMenuOpen = false;
  fetchWeatherForSelectedCity();
}

void handleEncoder() {
  int clk = digitalRead(ENCODER_CLK_PIN);
  if (clk != lastEncoderCLK && clk == LOW) {
    if (millis() - lastEncoderMove > 3) {
      if (digitalRead(ENCODER_DT_PIN) != clk) {
        menuCityIndex++;
        if (menuCityIndex >= CITY_COUNT) menuCityIndex = 0;
      } else {
        menuCityIndex--;
        if (menuCityIndex < 0) menuCityIndex = CITY_COUNT - 1;
      }
      lastEncoderMove = millis();
    }
  }
  lastEncoderCLK = clk;

  if (encoderButton.justPressed) {
    confirmCitySelection();
  }
}

// ---------------- SETUP / LOOP ----------------
void setup() {
  Serial.begin(115200);

  Wire.begin(OLED_SDA, OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("SSD1306 allocation failed. Check display and I2C wiring.");
    while (true) delay(1000);
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.display();

  dhtIndoor.begin();
  dhtOutdoor.begin();

  strip.begin();
  strip.setBrightness(45); // Keep brightness/power consumption modest.
  strip.clear();
  strip.show();

  beginButton(weatherButton, BTN_WEATHER_PIN);
  beginButton(ledButton, BTN_LED_PIN);
  beginButton(unitsButton, BTN_UNITS_PIN);
  beginButton(pageButton, BTN_PAGE_PIN);
  beginButton(encoderButton, ENCODER_SW_PIN);

  pinMode(ENCODER_CLK_PIN, INPUT_PULLUP);
  pinMode(ENCODER_DT_PIN, INPUT_PULLUP);
  lastEncoderCLK = digitalRead(ENCODER_CLK_PIN);

  preferences.begin("weather", false);
  selectedCityIndex = preferences.getUChar("city", 4);
  if (selectedCityIndex >= CITY_COUNT) selectedCityIndex = 4;
  menuCityIndex = selectedCityIndex;

  showStatus("ESP32 Weather Station", "Starting Wi-Fi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long wifiStart = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - wifiStart < 15000) {
    delay(250);
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Wi-Fi connected. IP: ");
    Serial.println(WiFi.localIP());
    showStatus("Wi-Fi connected", WiFi.localIP().toString());
  } else {
    Serial.println("Wi-Fi connection failed. You can still use local sensors.");
    showStatus("Wi-Fi not connected", "Local sensors still work");
  }
  delay(700);

  readSensors();
  updateLedStrip();
  renderDisplay();
}

void loop() {
  pollButton(weatherButton);
  pollButton(ledButton);
  pollButton(unitsButton);
  pollButton(pageButton);
  pollButton(encoderButton);

  // Weather button: long hold opens the city menu; short click fetches forecast.
  if (!weatherButton.stableHigh && !weatherButton.longActionDone &&
      millis() - weatherButton.pressedAt >= WEATHER_HOLD_MS) {
    weatherButton.longActionDone = true;
    openCityMenu();
  }
  if (weatherButton.justReleased && !weatherButton.longActionDone) {
    fetchWeatherForSelectedCity();
  }

  if (cityMenuOpen) {
    handleEncoder();
  } else {
    if (ledButton.justPressed) {
      ledMode = (ledMode + 1) % 4;
      updateLedStrip();
      renderDisplay();
    }

    if (unitsButton.justPressed) {
      useFahrenheit = !useFahrenheit;
      renderDisplay();
    }

    if (pageButton.justPressed) {
      if (hasForecast) forecastPage = !forecastPage;
      else forecastPage = false;
      renderDisplay();
    }
  }

  if (millis() - lastSensorRead >= 2500) {
    lastSensorRead = millis();
    readSensors();
    updateLedStrip();
    if (!cityMenuOpen) renderDisplay();
  }

  if (!cityMenuOpen && millis() - lastDisplayUpdate >= 500) {
    lastDisplayUpdate = millis();
    // Redraw is inexpensive for the small monochrome OLED and keeps UI current.
    renderDisplay();
  }

  // Small yield for ESP32 background Wi-Fi tasks.
  delay(2);
}
