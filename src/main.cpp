#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

uint16_t calData[5] = {467, 342, 251, 3506, 7}; // Calibration suite au script de calibration

void setup() {
  Serial.begin(115200);
  tft.init();
  tft.setRotation(1); // Paysage 320x240
  tft.setTouch(calData);
  tft.fillScreen(TFT_BLACK);

  tft.fillRect(0, 0, 107, 60, TFT_RED); // fillRect(x, y, w, h, color) avec x et y les coordonnées du coin supérieur gauche, w et h la largeur et la hauteur du rectangle
  tft.fillRect(107, 0, 107, 60, TFT_GREEN);
  tft.fillRect(214, 0, 106, 60, TFT_BLUE);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("Hello tamagotchi !", 20, 100, 4); // drawString("texte", x, y, taille) avec x et y les coordonnées du coin supérieur gauche du texte et taille la taille du texte (1 à 4)
}

void loop() {
  uint16_t x, y;
  if (tft.getTouch(&x, &y)) {
    tft.fillCircle(x, y, 3, TFT_YELLOW);   // Dessiner là où l'écran est touché
  }
}