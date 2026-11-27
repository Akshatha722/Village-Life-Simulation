#ifndef VILLAGE_LAYER_H
#define VILLAGE_LAYER_H

#include "Types.h"
#include <GL/freeglut.h>

class VillageLayer {
public:
    VillageLayer() = default;

    // Geometric primitives helpers
    static void drawCircle(float cx, float cy, float radius, int segments = 24);
    static void drawDisk(float cx, float cy, float radius, int segments = 24);

    // Indian Village Architecture Components
    static void drawVillageHouse(float posX, float posY, float scale,
                                 Color3f wallColor, Color3f roofColor,
                                 bool mirrorLayout = false,
                                 float ambientLight = 1.0f);

    static void drawTulsiVrindavan(float posX, float posY,
                                   float scale,
                                   float ambientLight = 1.0f);

    // Automatic Night-Time Streetlight
    static void drawStreetlight(float posX, float posY,
                                float scale, float ambientLight);

    // Botanical Flora Components
    static void drawBanyanTree(float posX, float posY, float scale,
                               float ambientLight = 1.0f);

    static void drawNeemTree(float posX, float posY, float scale,
                             float ambientLight = 1.0f);

    static void drawCoconutTree(float posX, float posY, float scale,
                                float trunkTilt = 0.08f,
                                float ambientLight = 1.0f);

    // Landscape Props & Fences
    static void drawFence(float startX, float startY,
                          float endX, float endY,
                          int numPosts,
                          float ambientLight = 1.0f);

    static void drawFlowerBed(float posX, float posY,
                              float width, int flowerCount,
                              float ambientLight = 1.0f);

    // Master composition coordinator
    static void renderVillage(int screenWidth, int screenHeight,
                              float ambientLight = 1.0f);
};

#endif // VILLAGE_LAYER_H