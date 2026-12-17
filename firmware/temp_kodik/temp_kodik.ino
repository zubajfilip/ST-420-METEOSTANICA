/*
  ESP32 Weather Station - landscape UI (TFT_eSPI + Debounced Rotary Encoder)
  Display: 2.8" 240x320 SPI TFT (ILI9341_2_DRIVER in User_Setup.h), LANDSCAPE (rotation 3)
  Buttons: 4-button module connected to GND:
    BTN 1 (GPIO 0)  -> Sensors page
    BTN 2 (GPIO 16) -> OpenWeather forecast for selected Okresne mesto
    BTN 3 (GPIO 17) -> Settings page
    BTN 4 (GPIO 5)  -> Select / Confirm in Settings
  Rotary Encoder:
    CLK -> GPIO 25, DT -> GPIO 26, SW -> GPIO 33, + -> 3.3V, GND -> GND
*/

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <math.h>
#include <time.h>

// -------------------- USER SETTINGS --------------------
const char* WIFI_SSID           = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD       = "YOUR_WIFI_PASSWORD";
const char* OPENWEATHER_API_KEY = "YOUR_OPENWEATHER_API_KEY";

// -------------------- PIN CONFIGURATION ----------------
#define BUTTON_1_PIN 0
#define BUTTON_2_PIN 16
#define BUTTON_3_PIN 17
#define BUTTON_4_PIN 5

#define ENCODER_CLK_PIN 25
#define ENCODER_DT_PIN  26
#define ENCODER_SW_PIN  33

const uint8_t buttonPins[4] = {
  BUTTON_1_PIN, BUTTON_2_PIN, BUTTON_3_PIN, BUTTON_4_PIN
};

TFT_eSPI tft = TFT_eSPI();

// -------------------- DISPLAY / BUTTON SETTINGS --------
const uint32_t DEBOUNCE_MS = 35;
//time until next temp and humid refresh in ms
const uint32_t SIMULATED_SENSOR_INTERVAL_MS = 10000;

struct ButtonState {
  bool lastRaw;
  bool stable;
  uint32_t changedAt;
};
ButtonState buttons[4];
ButtonState encoderSwButton;

// -------------------- ROTARY ENCODER ISR ---------------
portMUX_TYPE encMux = portMUX_INITIALIZER_UNLOCKED;
volatile int encStepQueue = 0;
volatile uint32_t lastEncIsrUs = 0;
volatile uint8_t lastStableClk = HIGH;

void IRAM_ATTR encoderISR() {
  uint32_t now = micros();
  // Filter mechanical contact bounce (< 2.5 ms)
  if (now - lastEncIsrUs < 2500) return;

  uint8_t clk = (uint8_t)digitalRead(ENCODER_CLK_PIN);
  uint8_t dt  = (uint8_t)digitalRead(ENCODER_DT_PIN);

  if (clk != lastStableClk) {
    lastStableClk = clk;
    lastEncIsrUs = now;

    // Count 1 step per physical detent on CLK falling edge
    if (clk == LOW) {
      portENTER_CRITICAL_ISR(&encMux);
      encStepQueue += (dt == HIGH) ? 1 : -1;
      portEXIT_CRITICAL_ISR(&encMux);
    }
  }
}

// -------------------- PAGES & SETTINGS STATE -----------
enum Page { PAGE_SENSORS, PAGE_WEATHER, PAGE_SETTINGS, PAGE_SAVER, PAGE_ERROR };
Page currentPage = PAGE_SENSORS;

enum SettingsMode { SETTINGS_MAIN_LIST, SETTINGS_EDIT_VALUE };
SettingsMode settingsMode = SETTINGS_MAIN_LIST;
int settingsCursor = 0;      // 0 = Okresne mesto, 1 = Screensaver
int subMenuCursor = 0;       // Active item inside sub-selection list

const char* okresneMesta[] = {
  "Banovce nad Bebravou",
  "Banska Bystrica",
  "Banska Stiavnica",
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
  "Zarnovica",
  "Ziar nad Hronom",
  "Zilina",
  "Zlate Moravce",
  "Zvolen"
};

const int NUM_CITIES = sizeof(okresneMesta) / sizeof(okresneMesta[0]);
int selectedCityIndex = 0;

const char* saverLabels[] = { "10 sec", "20 sec", "60 sec", "Off" };
const uint32_t saverValuesMs[] = { 10000, 20000, 60000, 0 };
const int NUM_SAVER_OPTIONS = 4;
int selectedSaverIndex = 1;  // Default: 20 sec

// -------------------- RUNTIME VARIABLES ----------------
uint32_t lastActivityMs = 0;
uint32_t lastSensorUpdateMs = 0;
uint32_t lastSaverFrameMs = 0;
int saverX = 8;
int saverY = 100;
int saverDX = 2;
int saverDY = 1;

float outsideTemp = 8.4;
float outsideHumidity = 72;
float insideTemp = 21.6;
float insideHumidity = 43;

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
String lastError;

int prevDebugClk = -1;
int prevDebugDt  = -1;

// -------------------- COMMON DISPLAY HELPERS ------------
void drawHeader(const char* title, uint16_t color = TFT_DARKCYAN) {
  tft.fillRect(0, 0, 320, 30, color);
  tft.setTextWrap(false);
  tft.setTextColor(TFT_WHITE, color);
  tft.setTextSize(2);
  tft.setCursor(8, 7);
  tft.print(title);
}

void drawFooter(const char* text) {
  tft.fillRect(0, 222, 320, 18, TFT_BLACK);
  tft.setTextSize(1);
  tft.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
  tft.setCursor(8, 228);
  tft.print(text);
}

void updateEncoderDebugFooter() {
  int clk = digitalRead(ENCODER_CLK_PIN);
  int dt  = digitalRead(ENCODER_DT_PIN);
  if (clk == prevDebugClk && dt == prevDebugDt) return;

  prevDebugClk = clk;
  prevDebugDt  = dt;

  tft.fillRect(235, 222, 85, 18, TFT_BLACK);
  tft.setTextSize(1);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setCursor(238, 228);
  tft.printf("CLK:%d DT:%d", clk, dt);
}

void updateSensorCardValues(int x, float temp, float humidity, uint16_t bgColor) {
  const int y = 43;

  tft.fillRect(x + 10, y + 66, 128, 26, bgColor);
  tft.setTextColor(TFT_WHITE, bgColor);
  tft.setTextSize(3);
  tft.setCursor(x + 10, y + 66);
  tft.print(temp, 1);
  tft.setTextSize(2);
  tft.print("C");

  tft.fillRect(x + 10, y + 128, 128, 26, bgColor);
  tft.setTextColor(TFT_WHITE, bgColor);
  tft.setTextSize(3);
  tft.setCursor(x + 10, y + 128);
  tft.print(humidity, 0);
  tft.setTextSize(2);
  tft.print("%");
}

void drawSensorCard(int x, const char* title, float temp, float humidity,
                    uint16_t color) {
  const int y = 43, w = 148, h = 163;
  tft.fillRoundRect(x, y, w, h, 8, color);
  tft.drawRoundRect(x, y, w, h, 8, TFT_WHITE);

  tft.setTextColor(TFT_WHITE, color);
  tft.setTextSize(2);
  tft.setCursor(x + 10, y + 10);
  tft.print(title);
  tft.drawFastHLine(x + 9, y + 36, w - 18, TFT_LIGHTGREY);

  tft.setTextColor(TFT_YELLOW, color);
  tft.setTextSize(1);
  tft.setCursor(x + 10, y + 49);
  tft.print("TEMPERATURE");

  tft.setTextColor(TFT_YELLOW, color);
  tft.setTextSize(1);
  tft.setCursor(x + 10, y + 112);
  tft.print("HUMIDITY");

  updateSensorCardValues(x, temp, humidity, color);
}

void updateSimulatedSensors() {
  outsideTemp = random(30, 53) / 10.0;
  outsideHumidity = random(70, 75);
  insideTemp = random(195, 221) / 10.0;
  insideHumidity = random(30, 35);
  lastSensorUpdateMs = millis();
}

void drawSensorPage() {
  currentPage = PAGE_SENSORS;
  tft.fillScreen(TFT_BLACK);
  drawHeader("WEATHER STATION");
  drawSensorCard(8, "OUTSIDE", outsideTemp, outsideHumidity, TFT_DARKGREEN);
  drawSensorCard(164, "INSIDE", insideTemp, insideHumidity, TFT_NAVY);
  drawFooter("1:SENSORS   2:WEATHER   3:SETTINGS");
}

void drawMessagePage(const char* title, const char* line1, const char* line2 = "") {
  tft.fillScreen(TFT_BLACK);
  drawHeader(title);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(12, 75);
  tft.print(line1);
  tft.setCursor(12, 105);
  tft.print(line2);
}

// -------------------- SETTINGS PAGE ---------------------
void drawSettingsMainList(bool clearFullScreen = false) {
  if (clearFullScreen) {
    tft.fillScreen(TFT_BLACK);
    drawHeader("SETTINGS", TFT_DARKCYAN);
    tft.setTextSize(1);
    tft.setTextColor(TFT_CYAN, TFT_BLACK);
    tft.setCursor(12, 186);
    tft.print("Rotate encoder to move, press BTN 4 to edit");
    drawFooter("1:SENS 2:WEATH 3:SETT 4:SEL");
    prevDebugClk = -1;
    updateEncoderDebugFooter();
  }

  const char* itemTitles[2] = { "Okresne mesto", "Screensaver" };
  const char* itemValues[2] = {
    okresneMesta[selectedCityIndex],
    saverLabels[selectedSaverIndex]
  };

  for (int i = 0; i < 2; i++) {
    int y = 44 + i * 66;
    bool selected = (settingsCursor == i);
    uint16_t cardBg = selected ? TFT_NAVY : 0x18E3;
    uint16_t border = selected ? TFT_YELLOW : TFT_DARKGREY;

    tft.fillRoundRect(10, y, 300, 56, 6, cardBg);
    tft.drawRoundRect(10, y, 300, 56, 6, border);
    if (selected) {
      tft.drawRoundRect(11, y + 1, 298, 54, 5, border);
    }

    tft.setTextSize(1);
    tft.setTextColor(selected ? TFT_YELLOW : TFT_LIGHTGREY, cardBg);
    tft.setCursor(22, y + 10);
    tft.print(selected ? "> " : "  ");
    tft.print(itemTitles[i]);

    tft.setTextSize(2);
    tft.setTextColor(TFT_WHITE, cardBg);
    tft.setCursor(34, y + 28);
    tft.print(itemValues[i]);
  }
}

void drawSettingsSubMenu(bool clearFullScreen = false) {
  const char** options = (settingsCursor == 0) ? okresneMesta : saverLabels;
  int totalItems = (settingsCursor == 0) ? NUM_CITIES : NUM_SAVER_OPTIONS;

  if (clearFullScreen) {
    tft.fillScreen(TFT_BLACK);
    drawFooter("ROTATE: SCROLL  BTN 4: CONFIRM");
    prevDebugClk = -1;
    updateEncoderDebugFooter();
  }

  char headerBuf[32];
  snprintf(headerBuf, sizeof(headerBuf), "%s (%d/%d)",
           (settingsCursor == 0) ? "OKRESNE MESTO" : "SCREENSAVER",
           subMenuCursor + 1, totalItems);
  drawHeader(headerBuf, TFT_DARKCYAN);

  const int visibleRows = 4;
  int startIdx = 0;
  if (subMenuCursor >= visibleRows) {
    startIdx = subMenuCursor - visibleRows + 1;
  }

  for (int row = 0; row < visibleRows; row++) {
    int idx = startIdx + row;
    int y = 38 + row * 44;

    if (idx >= totalItems) {
      tft.fillRect(10, y, 300, 38, TFT_BLACK);
      continue;
    }

    bool isCursor = (idx == subMenuCursor);
    bool isCurrentSaved = (settingsCursor == 0)
                            ? (idx == selectedCityIndex)
                            : (idx == selectedSaverIndex);

    uint16_t rowBg = isCursor ? TFT_NAVY : 0x10A2;
    uint16_t border = isCursor ? TFT_YELLOW : TFT_DARKGREY;

    tft.fillRoundRect(10, y, 300, 38, 5, rowBg);
    tft.drawRoundRect(10, y, 300, 38, 5, border);

    tft.setTextSize(2);
    tft.setTextColor(isCursor ? TFT_YELLOW : TFT_WHITE, rowBg);
    tft.setCursor(20, y + 11);
    tft.print(isCursor ? "> " : "  ");
    tft.print(options[idx]);

    if (isCurrentSaved) {
      tft.setTextSize(1);
      tft.setTextColor(TFT_GREEN, rowBg);
      tft.setCursor(255, y + 15);
      tft.print("[ACTIVE]");
    }
  }
}

void openSettingsPage() {
  currentPage = PAGE_SETTINGS;
  settingsMode = SETTINGS_MAIN_LIST;
  drawSettingsMainList(true);
}

void handleSettingsConfirm() {
  if (settingsMode == SETTINGS_MAIN_LIST) {
    settingsMode = SETTINGS_EDIT_VALUE;
    subMenuCursor = (settingsCursor == 0) ? selectedCityIndex : selectedSaverIndex;
    drawSettingsSubMenu(true);
  } else {
    if (settingsCursor == 0) {
      selectedCityIndex = subMenuCursor;
    } else {
      selectedSaverIndex = subMenuCursor;
    }
    settingsMode = SETTINGS_MAIN_LIST;
    drawSettingsMainList(true);
  }
}

void handleSettingsRotation(int delta) {
  if (settingsMode == SETTINGS_MAIN_LIST) {
    settingsCursor = (settingsCursor + delta + 2) % 2;
    drawSettingsMainList(false);
  } else {
    int totalItems = (settingsCursor == 0) ? NUM_CITIES : NUM_SAVER_OPTIONS;
    subMenuCursor = (subMenuCursor + delta + totalItems) % totalItems;
    drawSettingsSubMenu(false);
  }
}

// -------------------- SCREEN SAVER ----------------------
void enterScreenSaver() {
  currentPage = PAGE_SAVER;
  tft.fillScreen(TFT_BLACK);
  tft.drawRect(2, 2, 316, 236, TFT_DARKGREY);
  tft.setTextColor(TFT_DARKCYAN, TFT_BLACK);
  tft.setTextSize(1);
  tft.setCursor(10, 12);
  tft.print("ESP32 WEATHER STATION");
  tft.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
  tft.setCursor(10, 222);
  tft.print("PRESS ANY BUTTON TO WAKE");
  saverX = 8;
  saverY = 100;
  lastSaverFrameMs = 0;
}

void animateScreenSaver() {
  if (millis() - lastSaverFrameMs < 35) return;
  lastSaverFrameMs = millis();

  tft.fillRect(saverX - 2, saverY - 3, 190, 24, TFT_BLACK);
  saverX += saverDX;
  saverY += saverDY;
  if (saverX < 5 || saverX > 135) saverDX = -saverDX;
  if (saverY < 55 || saverY > 190) saverDY = -saverDY;

  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(saverX, saverY);
  tft.print("WEATHER");
}

// -------------------- INPUT HANDLING --------------------
void initialiseInputs() {
  for (int i = 0; i < 4; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
    bool state = digitalRead(buttonPins[i]);
    buttons[i] = { state, state, millis() };
  }

  pinMode(ENCODER_CLK_PIN, INPUT_PULLUP);
  pinMode(ENCODER_DT_PIN, INPUT_PULLUP);
  pinMode(ENCODER_SW_PIN, INPUT_PULLUP);

  lastStableClk = (uint8_t)digitalRead(ENCODER_CLK_PIN);
  attachInterrupt(digitalPinToInterrupt(ENCODER_CLK_PIN), encoderISR, CHANGE);

  bool swState = digitalRead(ENCODER_SW_PIN);
  encoderSwButton = { swState, swState, millis() };
}

bool checkDebouncedPress(uint8_t pin, ButtonState &btn) {
  bool raw = digitalRead(pin);
  if (raw != btn.lastRaw) {
    btn.lastRaw = raw;
    btn.changedAt = millis();
  }
  if (millis() - btn.changedAt >= DEBOUNCE_MS && raw != btn.stable) {
    btn.stable = raw;
    return btn.stable == LOW;
  }
  return false;
}

bool buttonPressed(int index) {
  return checkDebouncedPress(buttonPins[index], buttons[index]);
}

int readRotaryEncoder() {
  int step = 0;
  portENTER_CRITICAL(&encMux);
  if (encStepQueue > 0) {
    step = 1;
    encStepQueue--;
  } else if (encStepQueue < 0) {
    step = -1;
    encStepQueue++;
  }
  portEXIT_CRITICAL(&encMux);
  return step;
}

// -------------------- OPENWEATHER -----------------------
bool connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return true;

  drawMessagePage("CONNECTING TO WIFI", "Please wait...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  uint32_t started = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - started < 15000) {
    delay(250);
  }
  return WiFi.status() == WL_CONNECTED;
}

bool fetchForecast() {
  if (strlen(OPENWEATHER_API_KEY) == 0) {
    lastError = "Add your OpenWeather API key";
    return false;
  }
  if (!connectWiFi()) {
    lastError = "WiFi connection failed";
    return false;
  }

  const char* chosenCity = okresneMesta[selectedCityIndex];
  char loadingTitle[32];
  snprintf(loadingTitle, sizeof(loadingTitle), "%s WEATHER", chosenCity);
  for (int i = 0; loadingTitle[i]; i++) loadingTitle[i] = toupper(loadingTitle[i]);
  drawMessagePage(loadingTitle, "Downloading forecast...");

  String encodedCity = String(chosenCity);
  encodedCity.replace(" ", "%20");

  String url = "https://api.openweathermap.org/data/2.5/forecast?q=" +
               encodedCity + ",SK&units=metric&cnt=3&lang=en&appid=" +
               OPENWEATHER_API_KEY;

  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.setTimeout(15000);
  if (!http.begin(client, url)) {
    lastError = "Could not start HTTPS request";
    return false;
  }

  int code = http.GET();
  if (code != HTTP_CODE_OK) {
    lastError = "OpenWeather HTTP error: " + String(code);
    http.end();
    return false;
  }

  DynamicJsonDocument filter(1200);
  filter["city"]["timezone"] = true;
  for (int i = 0; i < 3; i++) {
    filter["list"][i]["dt"] = true;
    filter["list"][i]["main"]["temp"] = true;
    filter["list"][i]["main"]["humidity"] = true;
    filter["list"][i]["weather"][0]["description"] = true;
    filter["list"][i]["wind"]["speed"] = true;
    filter["list"][i]["pop"] = true;
  }

  DynamicJsonDocument doc(8192);
  DeserializationError err = deserializeJson(
    doc, http.getStream(), DeserializationOption::Filter(filter));
  http.end();

  if (err) {
    lastError = String("JSON error: ") + err.c_str();
    return false;
  }

  JsonArray entries = doc["list"].as<JsonArray>();
  if (entries.isNull() || entries.size() == 0) {
    lastError = "No forecast data received";
    return false;
  }

  long tzOffset = doc["city"]["timezone"] | 0L;
  forecastCount = 0;
  for (JsonObject entry : entries) {
    if (forecastCount >= 3) break;
    ForecastPeriod &p = forecast[forecastCount];

    time_t localTs = (time_t)(entry["dt"] | 0UL) + tzOffset;
    struct tm *tmInfo = gmtime(&localTs);
    if (tmInfo) {
      snprintf(p.timeLabel, sizeof(p.timeLabel), "%02d/%02d %02d:%02d",
               tmInfo->tm_mday, tmInfo->tm_mon + 1,
               tmInfo->tm_hour, tmInfo->tm_min);
    } else {
      snprintf(p.timeLabel, sizeof(p.timeLabel), "Period %d", forecastCount + 1);
    }

    p.temperature = entry["main"]["temp"] | 0.0f;
    p.humidity = entry["main"]["humidity"] | 0;
    p.windSpeed = entry["wind"]["speed"] | 0.0f;
    p.rainPercent = (int)roundf((entry["pop"] | 0.0f) * 100.0f);
    const char *desc = entry["weather"][0]["description"] | "n/a";
    snprintf(p.description, sizeof(p.description), "%s", desc);
    forecastCount++;
  }
  return forecastCount > 0;
}

void drawWeatherPage() {
  currentPage = PAGE_WEATHER;
  tft.fillScreen(TFT_BLACK);

  char headerTitle[32];
  snprintf(headerTitle, sizeof(headerTitle), "%s FORECAST", okresneMesta[selectedCityIndex]);
  for (int i = 0; headerTitle[i]; i++) headerTitle[i] = toupper(headerTitle[i]);
  drawHeader(headerTitle, TFT_DARKCYAN);

  for (int i = 0; i < forecastCount; i++) {
    int y = 36 + i * 60;
    tft.fillRoundRect(7, y, 306, 55, 6, TFT_NAVY);
    tft.drawRoundRect(7, y, 306, 55, 6, TFT_DARKCYAN);

    tft.setTextSize(1);
    tft.setTextColor(TFT_YELLOW, TFT_NAVY);
    tft.setCursor(15, y + 7);
    tft.print(forecast[i].timeLabel);

    tft.setTextColor(TFT_WHITE, TFT_NAVY);
    tft.setTextSize(2);
    tft.setCursor(112, y + 4);
    tft.print(forecast[i].temperature, 1);
    tft.print("C");

    tft.setTextSize(1);
    tft.setTextColor(TFT_CYAN, TFT_NAVY);
    tft.setCursor(190, y + 9);
    String desc = forecast[i].description;
    if (desc.length() > 19) desc = desc.substring(0, 19);
    tft.print(desc);

    tft.setTextColor(TFT_WHITE, TFT_NAVY);
    tft.setCursor(15, y + 35);
    tft.print("RH ");
    tft.print(forecast[i].humidity);
    tft.print("%  Rain ");
    tft.print(forecast[i].rainPercent);
    tft.print("%  Wind ");
    tft.print(forecast[i].windSpeed, 1);
    tft.print("m/s");
  }
  drawFooter("1:SENSORS   2:REFRESH   3:SETTINGS");
}

void showWeather() {
  if (fetchForecast()) {
    drawWeatherPage();
  } else {
    currentPage = PAGE_ERROR;
    drawMessagePage("WEATHER ERROR", lastError.c_str(), "Press BTN 1 for sensors");
    drawFooter("1:SENSORS   2:RETRY   3:SETTINGS");
  }
}

// -------------------- SETUP / LOOP ----------------------
void setup() {
  Serial.begin(115200);
  delay(1000);

  tft.init();
  tft.setRotation(1);  // Landscape mode 3
  tft.setTextWrap(false);

  initialiseInputs();
  randomSeed((uint32_t)esp_random());
  updateSimulatedSensors();

  WiFi.mode(WIFI_STA);
  drawSensorPage();
  lastActivityMs = millis();
  Serial.printf("Ready. Initial CLK=%d DT=%d\n",
                digitalRead(ENCODER_CLK_PIN), digitalRead(ENCODER_DT_PIN));
}

void loop() {
  bool pressed1 = buttonPressed(0);
  bool pressed2 = buttonPressed(1);
  bool pressed3 = buttonPressed(2);
  bool pressed4 = buttonPressed(3);
  bool encoderClicked = checkDebouncedPress(ENCODER_SW_PIN, encoderSwButton);
  int encoderDelta = readRotaryEncoder();

  if (currentPage == PAGE_SETTINGS) {
    updateEncoderDebugFooter();
  }

  if (encoderDelta != 0) {
    Serial.printf("Encoder step: %+d (CLK=%d DT=%d)\n",
                  encoderDelta, digitalRead(ENCODER_CLK_PIN), digitalRead(ENCODER_DT_PIN));
  }
  if (encoderClicked) {
    Serial.println("Encoder SW pressed");
  }

  if (pressed1 || pressed2 || pressed3 || pressed4 || encoderClicked || encoderDelta != 0) {
    lastActivityMs = millis();
  }

  // Button 1: Show outside/inside sensor values
  if (pressed1) {
    updateSimulatedSensors();
    drawSensorPage();
  }

  // Button 2: Fetch and show forecast for selected Okresne mesto
  if (pressed2) {
    showWeather();
  }

  // Button 3: Open Settings page
  if (pressed3) {
    openSettingsPage();
  }

  // Button 4 (or Encoder push-switch): Confirm / Select inside Settings
  if (pressed4 || encoderClicked) {
    if (currentPage == PAGE_SETTINGS) {
      handleSettingsConfirm();
    } else if (currentPage == PAGE_SAVER) {
      drawSensorPage();
    }
  }

  // Rotary Encoder movement
  if (encoderDelta != 0) {
    if (currentPage == PAGE_SETTINGS) {
      handleSettingsRotation(encoderDelta);
    } else if (currentPage == PAGE_SAVER) {
      drawSensorPage();
    }
  }

  // Periodic sensor refresh without redrawing the whole screen
  if (currentPage == PAGE_SENSORS &&
      millis() - lastSensorUpdateMs >= SIMULATED_SENSOR_INTERVAL_MS) {
    updateSimulatedSensors();
    updateSensorCardValues(8, outsideTemp, outsideHumidity, TFT_DARKGREEN);
    updateSensorCardValues(164, insideTemp, insideHumidity, TFT_NAVY);
  }

  // Idle screensaver check
  uint32_t saverTimeout = saverValuesMs[selectedSaverIndex];
  if (saverTimeout > 0 && currentPage != PAGE_SAVER &&
      millis() - lastActivityMs >= saverTimeout) {
    enterScreenSaver();
  }

  if (currentPage == PAGE_SAVER) {
    animateScreenSaver();
  }

  delay(2);
}