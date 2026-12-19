#include "SceneHome.h"
#include "Renderer.h"

SceneHome::SceneHome(Tamagotchi& t) : tama(t) {}

void SceneHome::enter() {
    // Charge une seule fois (warningcasse des noms)
    if (!bg) {
        bg = Renderer::loadPng("/Maison.png");
    }

    if (!malo) {
        TFT_eSprite* raw = Renderer::loadPng("/Malo.png");
        if (raw) {
            int targetH = 240 * 35 / 100;                 // 35 % de la hauteur de l'écran
            int targetW = raw->width() * targetH / raw->height();   // garde les proportions
            malo = Renderer::scaleSprite(raw, targetW, targetH);
            raw->deleteSprite();
            delete raw;
        }
    }
}

// Màj les jauges du Tamagotchi en fonction du temps écoulé
void SceneHome::update(uint32_t dtMs) {
    tama.update(dtMs);
}

// Dessine une jauge avec un label, une valeur et une couleur = définit l'UI jauges
void SceneHome::drawBar(int x, int y, const char* label, uint8_t value, uint16_t color) {
    TFT_eSprite& s = Renderer::buffer();
    const int labelW = 48; // Largeur réservée au texte
    const int barW   = 60; // Largeur de la barre

    s.setTextColor(TFT_WHITE);
    s.drawString(label, x, y, 1);
    s.drawRect(x + labelW, y, barW + 2, 8, TFT_WHITE);
    s.fillRect(x + labelW + 1, y + 1, (value * barW) / 100, 6, color);
}

// Dessine la scène d'accueil = fond, Malo et jauges
void SceneHome::draw() {
    TFT_eSprite& s = Renderer::buffer();

    // 1 : fond
    if (bg) {
        bg->pushToSprite(&s, 0, 0);
    } else {
        s.fillSprite(TFT_DARKGREY);
    }

    // 2 : meubles : todo plus tard

    // 3 : Malo, centré en bas, avec un petit rebond
    if (malo) {
        int bob = (millis() / 400) % 2 ? 2 : 0;
        int x = (320 - malo->width()) / 2;
        int y = 240 - malo->height() - 10 + bob;
        malo->pushToSprite(&s, x, y, TFT_MAGENTA);
    }

    // 4 : interface = jauges
    drawBar(6,  4, "Faim",  tama.hunger, TFT_ORANGE); // drawBar(x, y, label, value, color)
    drawBar(6, 16, "Soif",  tama.thirst, TFT_CYAN);
    drawBar(6, 28, "Dodo",  tama.energy, TFT_BLUE);
    drawBar(6, 40, "Humeur", tama.mood,  TFT_YELLOW);
}