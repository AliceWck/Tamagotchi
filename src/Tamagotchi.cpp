#include "Tamagotchi.h"
#include <esp_random.h>

// Fonctions utilitaires pour incrémenter/décrémenter les jauges de 0 à 100
static void dec(uint8_t& v) { 
    if (v > 0) {
        v--; 
    }
}
static void inc(uint8_t& v, uint8_t n) { 
    v = (v + n > 100) ? 100 : v + n; 
}

// Constructeur : tire au hasard les stats sport/intelligence/charisme entre 20 et 80 initialement
Tamagotchi::Tamagotchi() {
    sport = 20 + esp_random() % 61;   // 20 à 80
    intelligence = 20 + esp_random() % 61;
    charisma = 20 + esp_random() % 61;
}

// Met à jour les jauges en fonction du temps écoulé (dtMs = delta time en millisecondes)
void Tamagotchi::update(uint32_t dtMs) {
    // -1 point toutes les X ms (valeurs de test rapides, à ralentir plus tard)
    accHunger += dtMs; accThirst += dtMs; accEnergy += dtMs; accMood += dtMs;
    while (accHunger >= 3000) { accHunger -= 3000; dec(hunger); }
    while (accThirst >= 2500) { accThirst -= 2500; dec(thirst); }
    while (accEnergy >= 4000) { accEnergy -= 4000; dec(energy); }
    while (accMood   >= 5000) { accMood   -= 5000; dec(mood); }
}

// Ci dessous, fonctions pour manger/boire/dormir/jouer, qui augmentent les jauges correspondantes
void Tamagotchi::eat(uint8_t n)   { 
    inc(hunger, n); 
}

void Tamagotchi::drink(uint8_t n) {
    inc(thirst, n); 
}

void Tamagotchi::sleep(uint8_t n) { 
    inc(energy, n); 
}

void Tamagotchi::play(uint8_t n)  {
    inc(mood, n); 
    if (energy >= 5) {
        energy -= 5; 
    }
}