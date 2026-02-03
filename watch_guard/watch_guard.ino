// https://github.com/mikalhart/TinyGPSPlus/blob/master/src/TinyGPS%2B%2B.h

#include <TinyGPS++.h>

// === CONSTANTS ===
constexpr uint32_t SERIAL_MONITOR_BAUD = 115200;
constexpr uint32_t GPS_BAUD = 9600;

constexpr int GPS_RX_PIN = 16;
constexpr int GPS_TX_PIN = 17;

constexpr uint8_t GPS_UART_NUM = 2;

constexpr uint8_t COORD_DECIMALS = 6;

constexpr int LED_RED_PIN = 25;
constexpr int LED_GREEN_PIN = 26;
constexpr int LED_BLUE_PIN = 27;

// === OBJECTS ===
TinyGPSPlus gps;
HardwareSerial GPSSerial(GPS_UART_NUM);

// === LED BLINK TIMING ===
unsigned long lastBlink = 0;
bool blinkState = false;
constexpr int BLINK_INTERVAL = 500;  // ms

// === LED FUNCTIONS ===
enum LedColor {
  OFF,
  RED,
  GREEN,
  BLUE
};

// Common Anode: HIGH = OFF, LOW = ON
void setLed(LedColor color) {
  digitalWrite(LED_RED_PIN, HIGH);
  digitalWrite(LED_GREEN_PIN, HIGH);
  digitalWrite(LED_BLUE_PIN, HIGH);

  switch (color) {
    case RED: digitalWrite(LED_RED_PIN, LOW); break;
    case GREEN: digitalWrite(LED_GREEN_PIN, LOW); break;
    case BLUE: digitalWrite(LED_BLUE_PIN, LOW); break;
    case OFF:
    default: break;
  }
}

void ledBlink() {
}

void setup() {
  Serial.begin(SERIAL_MONITOR_BAUD);  // Monitor serial
  GPSSerial.begin(GPS_BAUD,
                  SERIAL_8N1,
                  GPS_RX_PIN,
                  GPS_TX_PIN);  // (rx, tx)

  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN, OUTPUT);
  pinMode(LED_BLUE_PIN, OUTPUT);

  setLed(OFF);

  Serial.println("Test GPS...");
}

void loop() {
  while (GPSSerial.available()) {
    char c = GPSSerial.read();
    gps.encode(c);  // process one character received from gps
  }

  if (gps.location.isValid()) {
    setLed(GREEN);
    if (gps.location.isUpdated()) {

      Serial.print("Lat: ");
      Serial.println(gps.location.lat(), COORD_DECIMALS);

      Serial.print("Long: ");
      Serial.println(gps.location.lng(), COORD_DECIMALS);

      Serial.print("Satellites: ");
      Serial.println(gps.satellites.value());

      Serial.print("Speed km/h: ");
      Serial.println(gps.speed.kmph());
    } else if (millis() > 5000 && gps.charsProcessed() < 10) {
      setLed(BLUE);
    }
  } else {
    setLed(RED);
  }
}