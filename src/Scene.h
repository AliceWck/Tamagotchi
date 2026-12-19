#pragma once
#include <Arduino.h>

// Classe de base pour les scènes du jeu, avec des méthodes virtuelles pour entrer dans la scène, mettre à jour les jauges, dessiner et gérer le toucher
class Scene {
    public:
        virtual ~Scene() {}
        virtual void enter() {}
        virtual void update(uint32_t dtMs) = 0;
        virtual void draw() = 0;
        virtual void onTouch(int x, int y) {}   // Todo : gérer le toucher dans les scènes
};