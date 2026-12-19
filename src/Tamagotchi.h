#pragma once
#include <Arduino.h>

struct Tamagotchi {
    // Jauges de 0 à 100
    uint8_t hunger = 100, thirst = 100, energy = 100, mood = 100;
    uint16_t money = 0;
    // Stats tirées au hasard à la création
    uint8_t sport = 0, intelligence = 0, charisma = 0;

    Tamagotchi();
    void update(uint32_t dtMs);   // Les jauges baissent avec le temps

    void eat(uint8_t n = 30);
    void drink(uint8_t n = 30);
    void sleep(uint8_t n = 40);
    void play(uint8_t n = 20);

    // Private pour éviter que l'utilisateur ne modifie directement les jauges, mais plutôt via les fonctions eat/drink/sleep/play, acc = accumulateur pour la baisse progressive des jauges
    private:
        uint32_t accHunger = 0, accThirst = 0, accEnergy = 0, accMood = 0;
};