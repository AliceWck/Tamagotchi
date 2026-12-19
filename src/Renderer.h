#pragma once
#include <TFT_eSPI.h>

// Renderer qui gère l'écran et le buffer plein écran (TFT_eSprite)
namespace Renderer {
    void begin(); // Ecran + LittleFS + buffer plein écran
    TFT_eSprite& buffer(); // Buffer dans lequel on dessine
    TFT_eSprite* loadPng(const char* path); // A appeler une seule fois par image
    TFT_eSprite* scaleSprite(TFT_eSprite* src, int newW, int newH); // Retourne un nouveau sprite redimensionné
    void present(); // Envoie le buffer à l'écran
}

