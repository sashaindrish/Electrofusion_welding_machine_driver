# Electrofusion_welding_machine_driver
# Электромуфтовый сварочный аппарат на ESP32 / Electrofusion Welding Machine on ESP32

[![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP32-blue)](https://platformio.org/)
[![Arduino](https://img.shields.io/badge/Arduino-ESP32-green)](https://www.arduino.cc/)

**Ru** | [En](#english-version)

## 🇷🇺 Русская версия

### О проекте
Прошивка для микроконтроллера ESP32 (DevKit V1), превращающая его в систему управления электромуфтовым сварочным аппаратом. Устройство создаёт точку доступа Wi‑Fi и предоставляет веб‑интерфейс для запуска сварки в ручном или автоматическом режиме с обратным отсчётом. Состояние отображается на двух каскадированных 8‑разрядных 7‑сегментных индикаторах (драйвер TM74HC595/74HC595).

### Возможности
- **Ручной режим** – включение/выключение сварки кнопкой в веб‑интерфейсе.
- **Автоматический режим (таймер)** – сварка длится заданное количество секунд, с обратным отсчётом на дисплее. По окончании автоматически отключается.
- **Кнопка «Стоп/Сброс»** – немедленная остановка таймера и выключение сварки.
- **Индикация на дисплее**:
  - IP-адрес точки доступа (`192.168.4.1`) при включении.
  - `CONNECT` при подключении клиента.
  - `Ready` в режиме ожидания.
  - `Manual` при ручной сварке.
  - `T-###` во время автоматического отсчёта.
  - `End` по завершении таймера.
  - `StoP` при ручной остановке.
- **Выходы управления**: встроенный светодиод (GPIO2) и внешний пин (GPIO27) для управления трансформатором/реле.

### Аппаратное подключение
| Пин ESP32 | Назначение                |
|-----------|---------------------------|
| GPIO2     | Встроенный светодиод (индикация) |
| GPIO27    | Управление сварочным трансформатором (выход HIGH при сварке) |
| GPIO14    | DATA (DIO) модулей индикации |
| GPIO12    | CLOCK (SCLK) модулей индикации |
| GPIO13    | LATCH (RCLK) модулей индикации |

Индикаторы: два модуля 8‑разрядных 7‑сегментных дисплеев на TM74HC595, соединённые последовательно.

### Программные зависимости
- [GyverSegment](https://github.com/GyverLibs/GyverSegment) (автор AlexGyver) – для управления индикаторами.
- Стандартные библиотеки Arduino: `WiFi.h`, `WebServer.h`.

### Как использовать
1. Загрузите прошивку в ESP32.
2. После включения на дисплее отобразится IP‑адрес (`192.168.4.1`).
3. Подключитесь к Wi‑Fi сети `ESP32_Welder` (пароль `12345678`).
4. Откройте браузер по адресу `192.168.4.1`.
5. **Ручной режим:** нажмите «ВКЛ/ВЫКЛ сварки» – сварка включится (на дисплее `Manual`), оба выходных пина перейдут в HIGH.
6. **Автоматический режим:** введите время в секундах и нажмите «Запустить». Начнётся обратный отсчёт, сварка включится на заданное время. Для досрочной остановки используйте кнопку «Стоп/Сброс».
7. После завершения сварки система возвращается в состояние `Ready`.

---

## 🇬🇧 English Version

### About
Firmware for ESP32 (DevKit V1) that turns it into an electrofusion welding machine controller. The device creates a Wi‑Fi access point and provides a web interface to start welding in manual or automatic (timer) mode with a countdown. Status is shown on two cascaded 8‑digit 7‑segment displays (TM74HC595/74HC595 driver).

### Features
- **Manual mode** – toggle welding on/off via a web button.
- **Automatic mode (timer)** – welding runs for a preset number of seconds with a countdown on the display. Automatically turns off when the timer expires.
- **Stop/Reset button** – instantly stops the timer and turns off welding.
- **Display indications**:
  - Access point IP address (`192.168.4.1`) on boot.
  - `CONNECT` when a client connects.
  - `Ready` in idle state.
  - `Manual` during manual welding.
  - `T-###` during automatic countdown.
  - `End` when the timer finishes.
  - `StoP` when manually stopped.
- **Control outputs**: built-in LED (GPIO2) and an external pin (GPIO27) to drive a welding transformer/relay.

### Hardware connections
| ESP32 Pin | Function                  |
|-----------|---------------------------|
| GPIO2     | Built-in LED (indicator)  |
| GPIO27    | Welding transformer control (HIGH when welding) |
| GPIO14    | DATA (DIO) of the display modules |
| GPIO12    | CLOCK (SCLK) of the display modules |
| GPIO13    | LATCH (RCLK) of the display modules |

Displays: two cascaded 8‑digit 7‑segment modules based on TM74HC595.

### Dependencies
- [GyverSegment](https://github.com/GyverLibs/GyverSegment) by AlexGyver – for display control.
- Standard Arduino libraries: `WiFi.h`, `WebServer.h`.

### How to use
1. Flash the firmware to your ESP32.
2. After boot, the display shows the IP address (`192.168.4.1`).
3. Connect to the Wi‑Fi network `ESP32_Welder` (password `12345678`).
4. Open a browser and navigate to `192.168.4.1`.
5. **Manual mode:** click the “Toggle welding” button – the display shows `Manual`, both output pins go HIGH.
6. **Automatic mode:** enter the duration in seconds and press “Start”. The countdown begins and welding is active for the set time. Use the “Stop/Reset” button to abort early.
7. After welding stops, the system returns to the `Ready` state.

---

## Лицензия / License
MIT License.

