#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>

/* OLED */
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

/* TOUCH */
#define TOUCH_PIN 27

/* SERVOS */
#define SERVO_HEAD_PIN 18
#define SERVO_BODY_PIN 19
Servo headServo;
Servo bodyServo;

/* STATE */
int emotion = 0;
unsigned long lastTouch = 0;
unsigned long lastBlink = 0;

void setup() {
  pinMode(TOUCH_PIN, INPUT_PULLDOWN);
  Wire.begin(21, 22);

  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);

  headServo.attach(SERVO_HEAD_PIN);
  bodyServo.attach(SERVO_BODY_PIN);

  headServo.write(90);
  bodyServo.write(90);

  randomSeed(esp_random());
  showEmotion();
}

void loop() {

  /* TOUCH */
  if (digitalRead(TOUCH_PIN) == HIGH) {
    emotion = (emotion + 1) % 5;
    lastTouch = millis();
    reactMotion();
    showEmotion();
    delay(400);
  }

  /* IDLE */
  if (millis() - lastTouch > 20000 && emotion != 2) {
    emotion = 2;
    showEmotion();
  }

  /* BLINK */
  if (millis() - lastBlink > random(3000, 6000)) {
    blink();
    lastBlink = millis();
  }
}

/* -------- MOTION -------- */
void reactMotion() {
  if (emotion == 1) {          // Happy
    headServo.write(70);
    delay(150);
    headServo.write(90);
  }
  else if (emotion == 3) {     // Angry
    bodyServo.write(70);
    delay(150);
    bodyServo.write(110);
    delay(150);
    bodyServo.write(90);
  }
}

/* -------- DISPLAY -------- */
void showEmotion() {
  display.clearDisplay();

  if (emotion == 0) drawNormal();
  else if (emotion == 1) drawHappy();
  else if (emotion == 2) drawSleepy();
  else if (emotion == 3) drawAngry();
  else if (emotion == 4) drawCurious();

  display.display();
}

void blink() {
  display.clearDisplay();
  drawSleepy();
  display.display();
  delay(120);
  showEmotion();
}

/* -------- EYES -------- */
void drawNormal() {
  drawEyes(8, 8);
}

void drawHappy() {
  drawEyes(8, 8);
  display.drawLine(50, 44, 78, 44, SSD1306_WHITE);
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
  drawEyes(6, 10);
}

void drawEyes(int leftSize, int rightSize) {
  display.fillCircle(40, 32, leftSize, SSD1306_WHITE);
  display.fillCircle(88, 32, rightSize, SSD1306_WHITE);
}
 