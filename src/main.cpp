#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

void setup() {
  Serial.begin(115200);
  tft.init();
  tft.setRotation(1);          // paysage 320x240
  tft.fillScreen(TFT_BLACK);

  tft.fillRect(0, 0, 107, 60, TFT_RED);
  tft.fillRect(107, 0, 107, 60, TFT_GREEN);
  tft.fillRect(214, 0, 106, 60, TFT_BLUE);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("Hello tamagotchi !", 20, 100, 4);
}

void loop() {
  uint16_t x, y;
  if (tft.getTouch(&x, &y)) {
    tft.fillCircle(x, y, 3, TFT_YELLOW);   // dessine là où tu touches
  }
}