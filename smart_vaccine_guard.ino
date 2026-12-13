#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// COMPONENT PIN CONFIGURATION

#define TEMP_SENSOR 4
#define BUZZER 25
#define RED_LED 26
#define GREEN_LED 27
#define BUTTON 18

// OLED CONFIGURATION

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// TEMPERATURE SENSOR

OneWire oneWire(TEMP_SENSOR);
DallasTemperature sensors(&oneWire);

// DEMONSTRATION LIMITS

const float MIN_TEMP = 2.0;
const float MAX_TEMP = 8.0;

// VARIABLES

float temperature = 0.0;

bool sensorValid = false;
bool alarmAcknowledged = false;

bool previousButtonState = HIGH;

unsigned long lastReadTime = 0;
unsigned long lastButtonTime = 0;

const unsigned long READ_INTERVAL = 1000;
const unsigned long DEBOUNCE_TIME = 200;

// SETUP

void setup() {

  Serial.begin(115200);

  pinMode(BUZZER, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  pinMode(BUTTON, INPUT_PULLUP);

  digitalWrite(BUZZER, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);

  // Start temperature sensor

  sensors.begin();

  // Start OLED

  Wire.begin(21, 22);

  if (!display.begin(
    SSD1306_SWITCHCAPVCC, 0x3C)) {

    Serial.println("OLED ERROR");

    while (true) {
      delay(100);
    }
  }

  // Startup screen

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);

  display.setCursor(5, 10);
  display.println("SMART");

  display.setCursor(5, 32);
  display.println("COLD BOX");

  display.display();

  delay(2000);
}

// READ TEMPERATURE

void readTemperature() {

  sensors.requestTemperatures();

  float value = sensors.getTempCByIndex(0);

  if (value == DEVICE_DISCONNECTED_C ||
      value < -55 || value > 125) {

    sensorValid = false;

  } else {

    temperature = value;
    sensorValid = true;

  }
}

// CHECK TEMPERATURE

bool checkAlarm() {

  if (!sensorValid) {
    return true;
  }

  if (temperature < MIN_TEMP ||
      temperature > MAX_TEMP) {

    return true;
  }

  return false;
}

// READ PUSH BUTTON

void readButton() {

  bool currentState = digitalRead(BUTTON);

  if (previousButtonState == HIGH &&
      currentState == LOW &&
      millis() - lastButtonTime > DEBOUNCE_TIME) {

    lastButtonTime = millis();

    if (checkAlarm()) {
      alarmAcknowledged = true;
    }
  }

  previousButtonState = currentState;
}

// CONTROL LED AND BUZZER

void controlIndicators() {

  bool alarm = checkAlarm();

  if (alarm) {

    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);

    digitalWrite(
      BUZZER,
      alarmAcknowledged ? LOW : HIGH
    );

  } else {

    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);

    digitalWrite(BUZZER, LOW);

    alarmAcknowledged = false;
  }
}

// OLED DISPLAY

void displayTemperature() {

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("SMART COLD BOX");

  display.drawLine(0, 12, 127, 12,
                   SSD1306_WHITE);

  if (!sensorValid) {

    display.setTextSize(2);

    display.setCursor(0, 25);
    display.println("SENSOR");

    display.println("ERROR");

  } else {

    display.setTextSize(1);

    display.setCursor(0, 17);
    display.println("TEMPERATURE");

    display.setTextSize(2);

    display.setCursor(0, 29);
    display.print(temperature, 1);
    display.print(" C");

    display.setTextSize(1);

    display.setCursor(0, 49);
    display.println("LIMIT: 2 - 8 C");

    display.setCursor(0, 57);

    if (checkAlarm()) {

      display.println("WARNING!");

    } else {

      display.println("STATUS: NORMAL");

    }
  }

  display.display();
}

// MAIN LOOP

void loop() {

  // Read temperature periodically

  if (millis() - lastReadTime >= READ_INTERVAL) {

    lastReadTime = millis();

    readTemperature();

    // New readings require fresh acknowledgement

    alarmAcknowledged = false;

    Serial.print("Temperature: ");

    if (sensorValid) {
      Serial.print(temperature);
      Serial.println(" C");
    } else {
      Serial.println("SENSOR ERROR");
    }
  }

  // Read user button

  readButton();

  // Update indicators

  controlIndicators();

  // Update OLED

  displayTemperature();

  delay(20);
}
