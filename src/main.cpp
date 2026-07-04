#include <WiFi.h>
#include <WebServer.h>
#include <GyverSegment.h>

// ----------------- Настройки -----------------
#define LED_PIN      2      // встроенный светодиод
#define WELD_PIN     27     // управление трансформатором
#define DIO_PIN      14
#define CLK_PIN      12
#define LAT_PIN      13

Disp595_8 disp(DIO_PIN, CLK_PIN, LAT_PIN);

const char* ssid     = "ESP32_Welder";
const char* password = "12345678";
WebServer server(80);

bool weldingActive = false;
bool timerLedForced = false;

String currentText = "Ready";
bool showIP = true;                // флаг показа IP-адреса
bool showConnected = false;
unsigned long connectStartTime = 0;

bool timerActive = false;
unsigned long timerStartTime = 0;
unsigned long timerDuration = 0;

// ---------- Вспомогательные функции ----------
void showReady() {
  disp.setCursor(0);
  disp.print("Ready   ");
  disp.update();
  currentText = "Ready";
}

void clearDisplay() {
  disp.setCursor(0);
  disp.print("        ");   // 8 пробелов
  disp.update();
}

void setWelding(bool state) {
  weldingActive = state;
  digitalWrite(LED_PIN, state);
  digitalWrite(WELD_PIN, state);
}

void stopTimerAndReady() {
  timerActive = false;
  setWelding(false);
  timerLedForced = false;
  showReady();
}

// Обработчик подключения клиента к точке доступа
void onStationConnected(WiFiEvent_t event, WiFiEventInfo_t info) {
  showIP = false;                  // прекращаем показ IP
  showConnected = true;
  connectStartTime = millis();
  if (timerActive) {
    timerActive = false;
    setWelding(false);
    timerLedForced = false;
  }
}

// ---------- Веб-интерфейс (без изменений) ----------
void handleRoot() {
  String html = "<!DOCTYPE html><html><head><meta charset=\"UTF-8\">";
  html += "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">";
  html += "<title>Управление сваркой</title></head><body>";
  html += "<h1>Сварочный аппарат</h1>";
  html += "<p>Состояние сварки: <b>" + String(weldingActive ? "ВКЛ" : "ВЫКЛ") + "</b></p>";
  html += "<form action=\"/toggle\" method=\"get\">";
  html += "<button type=\"submit\">ВКЛ/ВЫКЛ сварки (ручной)</button>";
  html += "</form><hr>";

  html += "<h2>Автоматический режим (таймер)</h2>";
  html += "<form action=\"/timer\" method=\"get\">";
  html += "Время сварки (сек): <input type=\"number\" name=\"seconds\" min=\"1\" placeholder=\"Секунды\" style=\"width:80px;\">";
  html += "<button type=\"submit\">Запустить</button>";
  html += "</form>";

  if (timerActive) {
    unsigned long elapsed = (millis() - timerStartTime) / 1000;
    long remaining = timerDuration - elapsed;
    html += "<p>Осталось: " + String(remaining > 0 ? remaining : 0) + " сек.</p>";
    html += "<form action=\"/stop\" method=\"get\">";
    html += "<button type=\"submit\" style=\"color:red;\">Стоп / Сброс</button>";
    html += "</form>";
  }

  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleToggle() {
  if (timerActive) {
    stopTimerAndReady();
    server.sendHeader("Location", "/", true);
    server.send(303);
    return;
  }

  if (weldingActive) {
    setWelding(false);
    timerLedForced = false;
    showReady();
  } else {
    setWelding(true);
    timerLedForced = false;
    disp.setCursor(0);
    disp.print("Manual  ");
    disp.update();
    currentText = "Manual";
  }
  server.sendHeader("Location", "/", true);
  server.send(303);
}

void handleTimer() {
  String secStr = server.arg("seconds");
  if (secStr.length() > 0) {
    int sec = secStr.toInt();
    if (sec > 0) {
      if (timerActive) {
        timerActive = false;
        setWelding(false);
      }
      showConnected = false;
      timerActive = true;
      timerDuration = sec;
      timerStartTime = millis();

      setWelding(true);
      timerLedForced = true;

      clearDisplay();
      disp.setCursor(0);
      disp.print("T-" + String(sec));
      disp.update();
    }
  }
  server.sendHeader("Location", "/", true);
  server.send(303);
}

void handleStop() {
  stopTimerAndReady();
  server.sendHeader("Location", "/", true);
  server.send(303);
}

// ---------- Настройка ----------
void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(WELD_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(WELD_PIN, LOW);

  clearDisplay();                // начальная очистка

  WiFi.softAP(ssid, password);
  Serial.println("Точка доступа запущена");
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  // Вывод IP-адреса с использованием точек
  showIP = true;
  disp.setCursor(0);
  disp.print("19216841");        // цифры без точек
  // зажигаем десятичные точки после 2-го, 5-го и 6-го разрядов (индексы 2,5,6)
  disp.point(2, true);          // точка после '2' (192.)
  disp.point(5, true);          // точка после '8' (168.)
  disp.point(6, true);          // точка после '4' (4.)
  disp.update();

  WiFi.onEvent(onStationConnected, ARDUINO_EVENT_WIFI_AP_STACONNECTED);

  server.on("/", handleRoot);
  server.on("/toggle", handleToggle);
  server.on("/timer", handleTimer);
  server.on("/stop", handleStop);
  server.begin();
  Serial.println("HTTP-сервер готов");
}

void loop() {
  server.handleClient();
  disp.tick();

  // Пока идёт показ IP, блокируем любые другие обновления дисплея
  if (showIP) return;

  // ---------- Приоритет 1: приветствие CONNECT ----------
  if (showConnected) {
    if (millis() - connectStartTime >= 1000) {
      showConnected = false;
      if (!timerActive && weldingActive) {
        disp.setCursor(0);
        disp.print("Manual  ");
        disp.update();
        currentText = "Manual";
      } else {
        showReady();
      }
    } else {
      clearDisplay();                      // стираем IP / остатки
      disp.setCursor(0);
      disp.print("CONNECT");
      disp.update();
    }
  }
  // ---------- Приоритет 2: таймер ----------
  else if (timerActive) {
    unsigned long now = millis();
    unsigned long elapsed = (now - timerStartTime) / 1000;
    long remaining = timerDuration - elapsed;

    if (remaining <= 0) {
      stopTimerAndReady();
    } else {
      static unsigned long lastUpdate = 0;
      if (now - lastUpdate >= 1000) {
        lastUpdate = now;
        clearDisplay();
        disp.setCursor(0);
        disp.print("T-" + String(remaining));
        disp.update();
      }
    }
  }
  // Если нет активных режимов, дисплей уже находится в Ready или Manual, обновлённый предыдущими функциями
}