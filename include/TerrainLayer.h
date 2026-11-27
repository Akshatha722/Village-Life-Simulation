#ifndef TERRAIN_LAYER_H
#define TERRAIN_LAYER_H

#include "Types.h"
#include <GL/freeglut.h>

class TerrainLayer {
public:
    TerrainLayer() = default;

    // Sub-element drawing functions with ambient lighting
    static void drawSky(int screenWidth, int screenHeight,
                        Color3f skyTop = {0.18f, 0.45f, 0.86f},
                        Color3f skyHorizon = {0.72f, 0.86f, 0.97f});
    static void drawDistantMountains(int screenWidth, int screenHeight, float ambientLight = 1.0f);
    static void drawFoothills(int screenWidth, int screenHeight, float ambientLight = 1.0f);
    static void drawAgriculturalFields(int screenWidth, int screenHeight, float ambientLight = 1.0f);
    static void drawVillageGround(int screenWidth, int screenHeight, float ambientLight = 1.0f);
    static void drawDirtRoad(int screenWidth, int screenHeight, float ambientLight = 1.0f);
    static void drawRiver(int screenWidth, int screenHeight, float ambientLight = 1.0f);
    static void drawBridge(int screenWidth, int screenHeight, float ambientLight = 1.0f);

    // Master function that renders the complete natural village landscape in proper depth order
    static void renderLandscape(int screenWidth, int screenHeight,
                                float ambientLight = 1.0f,
                                Color3f skyTop = {0.18f, 0.45f, 0.86f},
                                Color3f skyHorizon = {0.72f, 0.86f, 0.97f});
};

#endif // TERRAIN_LAYER_H
