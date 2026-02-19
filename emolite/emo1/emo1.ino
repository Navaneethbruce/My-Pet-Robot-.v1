#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define TOUCH_PIN 27

int emotion = 0;
unsigned long lastTouch = 0;
unsigned long lastBlink = 0;
bool eyesClosed = false;

void setup() {
  pinMode(TOUCH_PIN, INPUT_PULLDOWN);
  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    while (true);
  }

  randomSeed(analogRead(0));
  showEmotion();
}

void loop() {

  /* TOUCH → CHANGE EMOTION */
  if (digitalRead(TOUCH_PIN) == HIGH) {
    emotion = (emotion + 1) % 5;
    lastTouch = millis();
    showEmotion();
    delay(400);
  }

  /* IDLE → SLEEPY */
  if (millis() - lastTouch > 20000 && emotion != 2) {
    emotion = 2;
    showEmotion();
  }

  /* BLINK LOGIC */
  if (millis() - lastBlink > random(3000, 6000)) {
    blinkEyes();
    lastBlink = millis();
  }
}

/* ---------- DISPLAY ---------- */

void showEmotion() {
  display.clearDisplay();

  switch (emotion) {
    case 0: drawNormal(); break;
    case 1: drawHappy(); break;
    case 2: drawSleepy(); break;
    case 3: drawAngry(); break;
    case 4: drawCurious(); break;
  }

  display.display();
}

/* ---------- BLINK ---------- */
void blinkEyes() {
  display.clearDisplay();
  display.drawLine(32, 32, 48, 32, SSD1306_WHITE);
  display.drawLine(80, 32, 96, 32, SSD1306_WHITE);
  display.display();
  delay(120);
  showEmotion();
}

/* ---------- EMOTIONS ---------- */

void drawNormal() {
  display.fillCircle(40, 32, 8, SSD1306_WHITE);
  display.fillCircle(88, 32, 8, SSD1306_WHITE);
}

void drawHappy() {
  display.fillCircle(40, 28, 8, SSD1306_WHITE);
  display.fillCircle(88, 28, 8, SSD1306_WHITE);
  display.drawLine(50, 42, 78, 42, SSD1306_WHITE);
  display.drawLine(50, 42, 54, 46, SSD1306_WHITE);
  display.drawLine(78, 42, 74, 46, SSD1306_WHITE);
}

void drawSleepy() {
  display.drawLine(32, 32, 48, 32, SSD1306_WHITE);
  display.drawLine(80, 32, 96, 32, SSD1306_WHITE);
}

void drawAngry() {
  display.fillTriangle(32, 24, 48, 24, 40, 32, SSD1306_WHITE);
  display.fillTriangle(80, 24, 96, 24, 88, 32, SSD1306_WHITE);
}

void drawCurious() {
  display.fillCircle(40, 32, 6, SSD1306_WHITE);
  display.fillCircle(88, 32, 10, SSD1306_WHITE);
}

