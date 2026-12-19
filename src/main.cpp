#include <Arduino.h>
#include "Renderer.h"
#include "Tamagotchi.h"
#include "SceneHome.h"

Tamagotchi tama;
SceneHome* home = nullptr;
Scene* current = nullptr;
uint32_t lastMs = 0;

// Setup : initialise le Serial, l'écran et le buffer plein écran, crée la scène d'accueil et entre dedans
void setup() {
  Serial.begin(115200);
  delay(300);
  Renderer::begin();

  home = new SceneHome(tama);
  current = home;
  current->enter();
  lastMs = millis();
}

// Boucle principale : met à jour les jauges, dessine la scène et envoie le buffer à l'écran
void loop() {
  uint32_t now = millis();
  uint32_t dt = now - lastMs;
  lastMs = now;

  current->update(dt);
  current->draw();
  Renderer::present();

  delay(33); // ~30 images/s
}