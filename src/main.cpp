#include <Arduino.h>
#include "SPI.h"
#include "Wire.h"
#include <M5Cardputer.h>

int TIME_UNTIL_WARMUP = 60000;
unsigned long startTime;
unsigned long elapsedSeconds;
float maxMgL = 10;
float minMgL = 0.05;
float mgCoefficient = 4095 / (maxMgL - minMgL);
float promileCoefficient = 2.1;

int GPIOPin = 3;
int alcoholValue = 0;
bool warmedUp = false;

void printTitle() {
  M5Cardputer.Display.setTextSize(2);
  M5Cardputer.Display.setTextColor(WHITE);
  M5Cardputer.Display.setCursor(30, 5);
  M5Cardputer.Display.println("Breath Analyzer");
}

void printWarming() {
  M5Cardputer.Display.setTextSize(2);
  M5Cardputer.Display.setTextColor(WHITE);
  M5Cardputer.Display.setCursor(60, 60);
  M5Cardputer.Display.println("Warming up");
}

void printAlcohol(int value) {
  M5Cardputer.Display.setTextSize(3);
  M5Cardputer.Display.setTextColor(WHITE);
  M5Cardputer.Display.setCursor(40, 45);
  M5Cardputer.Display.print(value / mgCoefficient + minMgL, 2);
  M5Cardputer.Display.println(" mg/l");

  M5Cardputer.Display.setCursor(40, 70);
  M5Cardputer.Display.print((value / mgCoefficient + minMgL) * promileCoefficient, 2);
  M5Cardputer.Display.println(" Per");
}

int readAlcohol() {
  int val1 = analogRead(GPIOPin); 
  delay(10);
  int val2 = analogRead(GPIOPin); 
  delay(10);
  int val3 = analogRead(GPIOPin);
 
  return ((val1 + val2 + val3) / 3 ) / 4;
}

void setup() {
  auto cfg = M5.config();
  M5Cardputer.begin(cfg, true);
  M5Cardputer.Display.setRotation(1);
  startTime = millis();
}

void loop() { 
  M5Cardputer.update(); 
  printTitle();

  elapsedSeconds = millis() - startTime;
  
  if (!warmedUp && elapsedSeconds <= TIME_UNTIL_WARMUP) {
    printWarming();

    int progress = map(elapsedSeconds, 0, TIME_UNTIL_WARMUP, 0, 220);
    M5Cardputer.Display.drawRect(10, 90, 220, 10, WHITE);
    M5Cardputer.Display.fillRect(10, 90, progress, 10, WHITE);
  } else {
    if (!warmedUp) {
      warmedUp = true;
    }

    alcoholValue = readAlcohol();

    M5Cardputer.Display.fillRect(10, 30, 220, 100, BLACK);
    
    printAlcohol(alcoholValue);
  }

  delay(100); 
}