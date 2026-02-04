// https://github.com/mikalhart/TinyGPSPlus/blob/master/src/TinyGPS%2B%2B.h

#include <TinyGPS++.h>

// === CONSTANTS ===
const uint32_t SERIAL_MONITOR_BAUD = 115200;
const uint32_t GPS_BAUD = 9600;
const uint8_t GPS_RX_PIN = 16;
const uint8_t GPS_TX_PIN = 17;
const uint8_t GPS_UART_NUM = 2;
const uint8_t COORD_DECIMALS = 6;

const uint8_t PIN_LED_RED = 25;
const uint8_t PIN_LED_GREEN = 26;
const uint8_t PIN_LED_BLUE = 27;

const uint32_t CHECK_IN_INTERVAL = 1 * 60 * 1000;   // for test (ask user if ok)
const uint32_t CHECK_IN_TIMEOUT = 0.5 * 60 * 1000;  // for test (time to respond)
const uint32_t BLINK_INTERVAL = 500;                // ms


// === LED COLOR ENUM ===
enum LedColor {
  OFF,
  RED,
  GREEN,
  BLUE,
  YELLOW
};

// === GPS MODULE ===
class GPSModule {
  TinyGPSPlus gps;
  HardwareSerial gpsSerial;
public:
  GPSModule()
    : gpsSerial(GPS_UART_NUM) {}

  void begin() {
    gpsSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);  // (rx, tx)
  }

  void update() {
    while (gpsSerial.available()) {
      char c = gpsSerial.read();
      gps.encode(c);  // process one character received from gps
    }
  }

  bool hasValidFix() {
    return gps.location.isValid();
  }

  bool isUpdated() {
    return gps.location.isUpdated();
  }

  float getLat() {
    return gps.location.lat();
  }

  float getLon() {
    return gps.location.lng();
  }

  uint32_t getSatellites() {
    return gps.satellites.value();
  }

  float getSpeedKmh() {
    return gps.speed.kmph();
  }

  // uint32_t getCharsProcessed() {
  //   return gps.charsProcessed();
  // }
};


// === LED INDICATOR ===
class LedIndicator {
  uint8_t pinRed, pinGreen, pinBlue;
  uint32_t lastBlink;
  bool blinkState;
  bool isCommonAnode;

public:
  LedIndicator(uint8_t r, uint8_t g, uint8_t b, bool commonAnode = true)
    : pinRed(r), pinGreen(g), pinBlue(b),
      lastBlink(0), blinkState(false), isCommonAnode(commonAnode) {}

  void begin() {
    pinMode(PIN_LED_RED, OUTPUT);
    pinMode(PIN_LED_GREEN, OUTPUT);
    pinMode(PIN_LED_BLUE, OUTPUT);
    setColor(OFF);
  }


  // Common Anode: HIGH = OFF, LOW = ON
  void setColor(LedColor color) {
    bool offState = isCommonAnode ? HIGH : LOW;
    bool onState = !offState;

    digitalWrite(PIN_LED_RED, offState);
    digitalWrite(PIN_LED_GREEN, offState);
    digitalWrite(PIN_LED_BLUE, offState);

    switch (color) {
      case RED: digitalWrite(PIN_LED_RED, onState); break;
      case GREEN: digitalWrite(PIN_LED_GREEN, onState); break;
      case BLUE: digitalWrite(PIN_LED_BLUE, onState); break;
      case YELLOW:
        digitalWrite(PIN_LED_RED, onState);
        digitalWrite(PIN_LED_GREEN, onState);
        break;
      case OFF:
      default: break;
    }
  }

  void blink(LedColor color) {
    uint32_t now = millis();
    if (now - lastBlink >= BLINK_INTERVAL) {
      lastBlink = millis();
      blinkState = !blinkState;

      setColor(blinkState ? color : OFF);
    }
  }
};


// === STATE MACHINE ===
enum SystemState {
  IDLE,           // Wait. GPS tracking passive
  CHECK_IN,       // "Are you ok?"
  SENDING_ALERT,  // Send alert
  LOW_POWER_MODE
};

class StateMachine {
  SystemState currentState;
  uint32_t stateStartTime;
public:
  StateMachine()
    : currentState(IDLE), stateStartTime(0) {}

  void setState(SystemState state) {
    if (state != currentState) {
      currentState = state;
      stateStartTime = millis();
      Serial.println(getStateName());
    }
  }

  uint32_t timeInState() {
    return millis() - stateStartTime;
  }

  SystemState getState() {
    return currentState;
  }

  String getStateName() {
    switch (currentState) {
      case IDLE: return "IDLE";
      case CHECK_IN: return "CHECK_IN";
      case SENDING_ALERT: return "ALERT";
      default: return "UNKNOWN";
    }
  }
};


// === OBJECTS ===
GPSModule gpsModule;
// HardwareSerial GPSSerial(GPS_UART_NUM);
LedIndicator led(PIN_LED_RED, PIN_LED_GREEN, PIN_LED_BLUE, true);
StateMachine fsm;


uint32_t lastCheckIn = 0;

void setup() {
  Serial.begin(SERIAL_MONITOR_BAUD);
  gpsModule.begin();
  led.begin();
  fsm.setState(IDLE);
  lastCheckIn = millis();
}

void loop() {

  gpsModule.update();
  // buttons.update();

  // FSM Logic
  switch (fsm.getState()) {
    case IDLE:
      // Normal gps tracker
      if (gpsModule.hasValidFix()) {
        led.setColor(GREEN);
        if (gpsModule.isUpdated()) {

          Serial.print("Lat: ");
          Serial.println(gpsModule.getLat(), COORD_DECIMALS);

          Serial.print("Long: ");
          Serial.println(gpsModule.getLon(), COORD_DECIMALS);

          Serial.print("Satellites: ");
          Serial.println(gpsModule.getSatellites());

          Serial.print("Speed km/h: ");
          Serial.println(gpsModule.getSpeedKmh());
        }
      } else led.setColor(RED);

      // Check panic button

      // Check check-in timer
      if (millis() - lastCheckIn > CHECK_IN_INTERVAL) {
        fsm.setState(CHECK_IN);
        Serial.println("Check-in time!");
      }
      break;

    case CHECK_IN:
      led.blink(YELLOW);
      // Check ok button

      // Timeout check
      if (fsm.timeInState() > CHECK_IN_TIMEOUT) {
        fsm.setState(SENDING_ALERT);
        Serial.println("No response");
      }
      break;

    case SENDING_ALERT:
      led.blink(RED);
      if (gpsModule.hasValidFix()) {

        Serial.println("SENDING ALERT");
        Serial.print("Location: ");
        Serial.print(gpsModule.getLat(), 6);
        Serial.print(", ");
        Serial.println(gpsModule.getLon(), 6);

        // TODO: Send via WiFi/BLE
        // wifi.sendAlert(lat, lon, "NO_RESPONSE");

        // Simulate send delay
        delay(2000);
        Serial.println("Alert sent!");

        lastCheckIn = millis();
        fsm.setState(IDLE);
      }
      break;

    case LOW_POWER_MODE:
      break;

    default: break;
  }
}