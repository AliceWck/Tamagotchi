#pragma once
#include "Scene.h"
#include "Tamagotchi.h"
#include <TFT_eSPI.h>

// Classe de la scène d'accueil, qui affiche les jauges du Tamagotchi et un fond d'écran
class SceneHome : public Scene {
    public:
        SceneHome(Tamagotchi& t);
        void enter() override;
        void update(uint32_t dtMs) override;
        void draw() override;

    private:
        void drawBar(int x, int y, const char* label, uint8_t value, uint16_t color);

        Tamagotchi& tama;
        TFT_eSprite* bg = nullptr;
        TFT_eSprite* malo = nullptr;
};