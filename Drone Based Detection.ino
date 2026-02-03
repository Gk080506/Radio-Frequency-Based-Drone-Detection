#include <SPI.h>
#include <RF24.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define CE_PIN 4
#define CSN_PIN 15

#define BUZZER_PIN 16
#define LED_PIN 2

RF24 radio(CE_PIN, CSN_PIN);

int threshold = 3;

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println("\n=== ESP8266 RF DRONE DETECTION ===");

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  Wire.begin(0, 5);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not detected");
    while (1);
  }

  display.setTextColor(WHITE);

  showOLED("RF DRONE SYSTEM", "Initializing");
  delay(2000);

  if (!radio.begin()) {
    Serial.println("nRF24L01 not detected");
    showOLED("nRF24 ERROR", "Check Wiring");
    while (1);
  }

  radio.setAutoAck(false);
  radio.startListening();

  Serial.println("System Ready");
  showStatus("AREA CLEAR");
}

void loop() {
  int detectedChannels = 0;

  for (int ch = 0; ch < 125; ch++) {
    radio.setChannel(ch);
    delayMicroseconds(130);
    if (radio.testCarrier()) {
      detectedChannels++;
    }
  }

  Serial.print("Active RF Channels: ");
  Serial.println(detectedChannels);

  if (detectedChannels > threshold) {
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
    Serial.println("DRONE DETECTED");
    showStatus("DRONE DETECTED");
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    Serial.println("AREA CLEAR");
    showStatus("AREA CLEAR");
  }

  Serial.println("-----------------------");
  delay(1000);
}

void showOLED(String line1, String line2) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 10);
  display.println(line1);
  display.setTextSize(2);
  display.setCursor(0, 35);
  display.println(line2);
  display.display();
}

void showStatus(String status) {
  showOLED("RF DRONE SYSTEM", status);
}
