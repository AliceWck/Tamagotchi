#include "Renderer.h"
#include <PNGdec.h>
#include <LittleFS.h>

namespace {
    // Initialisation de l'écran et du buffer plein écran
    TFT_eSPI tft = TFT_eSPI();
    TFT_eSprite screenBuf = TFT_eSprite(&tft);
    PNG png;
    File pngFile;
    TFT_eSprite* target = nullptr;

    // Fonctions de callback pour PNGdec : sert à lire le fichier PNG depuis LittleFS et à dessiner les pixels dans le sprite
    void* myOpen(const char* name, int32_t* size) {
        pngFile = LittleFS.open(name, "r");
        *size = pngFile.size();
        return &pngFile;
    }

    // Callback pour fermer le fichier PNG
    void myClose(void* h) { pngFile.close(); }
    int32_t myRead(PNGFILE* h, uint8_t* buf, int32_t len) { return pngFile.read(buf, len); }
    int32_t mySeek(PNGFILE* h, int32_t pos) { return pngFile.seek(pos); }

    // Callback pour dessiner une ligne de pixels du PNG dans le sprite
    int pngDraw(PNGDRAW* d) {
        uint16_t line[320];
        // pixels transparents -> transformé en magenta, car le magenta pur est considéré comme transparent ensuite par pushToSprite
        png.getLineAsRGB565(d, line, PNG_RGB565_BIG_ENDIAN, 0xFF00FF);
        target->pushImage(0, d->y, d->iWidth, 1, line);
        return 1;
    }
}

namespace Renderer {

    // Initialisation de LittleFS, de l'écran et du buffer plein écran
    void begin() {
        if (!LittleFS.begin(true)) {
            Serial.println("LittleFS: echec");
        }
        tft.init();
        tft.setRotation(1);
        tft.fillScreen(TFT_BLACK);

        screenBuf.setColorDepth(16);
        screenBuf.createSprite(320, 240);
    }

    // Retourne le buffer plein écran dans lequel on dessine
    TFT_eSprite& buffer() { 
        return screenBuf; 
    }

    TFT_eSprite* scaleSprite(TFT_eSprite* src, int newW, int newH) {
        auto* dst = new TFT_eSprite(&tft);
        dst->setColorDepth(16);
        dst->createSprite(newW, newH);
        dst->fillSprite(TFT_MAGENTA);   // transparent par défaut
        for (int y = 0; y < newH; y++) {
            for (int x = 0; x < newW; x++) {
                int sx = x * src->width()  / newW;
                int sy = y * src->height() / newH;
                dst->drawPixel(x, y, src->readPixel(sx, sy));
            }
        }
        return dst;
    }

    // Charge un PNG depuis LittleFS et le dessine dans un sprite, retourne un pointeur vers le sprite
    TFT_eSprite* loadPng(const char* path) {
        int rc = png.open(path, myOpen, myClose, myRead, mySeek, pngDraw);
        if (rc != PNG_SUCCESS) {
            Serial.printf("PNG introuvable ou invalide: %s (code %d)\n", path, rc);
            return nullptr;
        }
        if (png.getWidth() > 320) {
            Serial.printf("PNG trop large (%d px): %s\n", png.getWidth(), path);
            png.close();
            return nullptr;
        }
        auto* spr = new TFT_eSprite(&tft);
        spr->setColorDepth(16);
        spr->createSprite(png.getWidth(), png.getHeight());
        target = spr;
        png.decode(nullptr, 0);
        png.close();
        return spr;
    }

    // Envoie le buffer plein écran à l'écran
    void present() {
        screenBuf.pushSprite(0, 0);
    }
}