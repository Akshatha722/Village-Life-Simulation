#define NOMINMAX

#include "VillageLayer.h"
#include <cmath>
#include <algorithm>
#include <chrono>

namespace {

const float PI = 3.14159265358979323846f;

// Shared clock for continuous, gentle wind animation.
inline float windTimeSeconds() {
    using Clock = std::chrono::steady_clock;
    static const auto start = Clock::now();
    return std::chrono::duration<float>(Clock::now() - start).count();
}

// Ambient lighting helper
inline void setAmbColor(float r, float g, float b, float ambient) {

    float nightBlue = (ambient < 0.70f)
        ? (0.70f - ambient) * 0.10f
        : 0.0f;

    glColor3f(
        r * ambient,
        g * ambient,
        (std::min)(1.0f, b * ambient + nightBlue)
    );
}

inline void drawChildCircle(float cx, float cy, float radius) {
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= 20; ++i) {
            float angle = 2.0f * PI * static_cast<float>(i) / 20.0f;
            glVertex2f(cx + std::cos(angle) * radius,
                       cy + std::sin(angle) * radius);
        }
    glEnd();
}

// Small animated village children playing together on the open grass.
inline void drawPlayingChild(float x, float groundY,
                             float shirtR, float shirtG, float shirtB,
                             float phase) {
    const float t = windTimeSeconds();
    const float stride = std::sin(t * 5.0f + phase) * 5.0f;
    const float bounce = std::fabs(std::sin(t * 5.0f + phase)) * 1.5f;

    glPushMatrix();
    glTranslatef(x, groundY + bounce, 0.0f);

    // Legs: alternate as the child runs.
    glColor3f(0.24f, 0.16f, 0.10f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
        glVertex2f(-2.0f, 12.0f);
        glVertex2f(-5.0f + stride, 1.5f);
        glVertex2f(2.0f, 12.0f);
        glVertex2f(5.0f - stride, 1.5f);
    glEnd();

    // Shoes.
    glLineWidth(3.5f);
    glBegin(GL_LINES);
        glVertex2f(-7.0f + stride, 1.5f);
        glVertex2f(-3.0f + stride, 1.5f);
        glVertex2f(3.0f - stride, 1.5f);
        glVertex2f(7.0f - stride, 1.5f);
    glEnd();

    // Shirt/body.
    glColor3f(shirtR, shirtG, shirtB);
    glBegin(GL_QUADS);
        glVertex2f(-6.0f, 12.0f);
        glVertex2f(6.0f, 12.0f);
        glVertex2f(5.0f, 24.0f);
        glVertex2f(-5.0f, 24.0f);
    glEnd();

    // Swinging arms.
    glColor3f(0.72f, 0.48f, 0.30f);
    glLineWidth(2.8f);
    glBegin(GL_LINES);
        glVertex2f(-5.0f, 21.0f);
        glVertex2f(-10.0f, 16.0f + stride * 0.45f);
        glVertex2f(5.0f, 21.0f);
        glVertex2f(10.0f, 16.0f - stride * 0.45f);
    glEnd();

    // Head and hair.
    glColor3f(0.72f, 0.48f, 0.30f);
    drawChildCircle(0.0f, 29.0f, 5.2f);
    glColor3f(0.12f, 0.08f, 0.05f);
    drawChildCircle(-0.5f, 32.5f, 4.8f);

    // Small face area in front of the hairline.
    glColor3f(0.72f, 0.48f, 0.30f);
    drawChildCircle(0.0f, 28.5f, 4.0f);

    glPopMatrix();
}

inline void drawChildrenPlaying(float ambientLight) {
    // Keep the children visible in daylight and dusk, with subtle night dimming.
    const float light = (std::max)(0.45f, ambientLight);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.0f);

    // Place the children on the open grass to the right of the foreground
    // house, clear of the house walls, roof, road and flower bed.
    // Children playing on the grassy ground beside the house
    drawPlayingChild(740.0f, 12.0f,
                 0.90f * light, 0.18f * light, 0.12f * light, 0.0f);

    drawPlayingChild(775.0f, 12.0f,
                 0.12f * light, 0.38f * light, 0.88f * light, 1.8f);

    drawPlayingChild(810.0f, 12.0f,
                 0.95f * light, 0.68f * light, 0.12f * light, 3.4f);
    // A small ball rolls between them on the ground.
    const float ballX = 775.0f + std::sin(windTimeSeconds() * 1.7f) * 15.0f;
    const float ballY = 16.0f + std::fabs(std::sin(windTimeSeconds() * 3.4f)) * 3.0f;
    glColor3f(0.95f * light, 0.22f * light, 0.12f * light);
    drawChildCircle(ballX, ballY, 4.0f);

    glPopMatrix();
    glLineWidth(1.0f);
}

}

// ============================================================
// BASIC DRAWING FUNCTIONS
// ============================================================

void VillageLayer::drawCircle(float cx, float cy,
                              float radius, int segments) {

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < segments; ++i) {

        float theta = 2.0f * PI *
            static_cast<float>(i) /
            static_cast<float>(segments);

        glVertex2f(
            cx + radius * std::cos(theta),
            cy + radius * std::sin(theta)
        );
    }

    glEnd();
}

void VillageLayer::drawDisk(float cx, float cy,
                            float radius, int segments) {

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(cx, cy);

    for (int i = 0; i <= segments; ++i) {

        float theta = 2.0f * PI *
            static_cast<float>(i) /
            static_cast<float>(segments);

        glVertex2f(
            cx + radius * std::cos(theta),
            cy + radius * std::sin(theta)
        );
    }

    glEnd();
}

// ============================================================
// VILLAGE HOUSE WITH AUTOMATIC GLOWING WINDOWS
// ============================================================

void VillageLayer::drawVillageHouse(
    float posX,
    float posY,
    float scale,
    Color3f wallColor,
    Color3f roofColor,
    bool mirrorLayout,
    float ambientLight
) {

    glPushMatrix();

    glTranslatef(posX, posY, 0.0f);
    glScalef(scale, scale, 1.0f);

    if (mirrorLayout) {
        glScalef(-1.0f, 1.0f, 1.0f);
    }

    float baseW = 140.0f;
    float wallH = 68.0f;
    float plinthH = 10.0f;
    float roofH = 46.0f;
    float roofOverhang = 14.0f;

    // 1. Raised Foundation
    setAmbColor(0.48f, 0.38f, 0.28f, ambientLight);

    glBegin(GL_QUADS);

        glVertex2f(-6.0f, 0.0f);
        glVertex2f(baseW + 6.0f, 0.0f);
        glVertex2f(baseW + 6.0f, plinthH);
        glVertex2f(-6.0f, plinthH);

    glEnd();

    // Decorative border
    setAmbColor(0.68f, 0.24f, 0.16f, ambientLight);

    glLineWidth(2.0f);

    glBegin(GL_LINES);

        glVertex2f(-6.0f, plinthH);
        glVertex2f(baseW + 6.0f, plinthH);

    glEnd();

    // 2. Main Wall
    setAmbColor(
        wallColor.r,
        wallColor.g,
        wallColor.b,
        ambientLight
    );

    glBegin(GL_QUADS);

        glVertex2f(0.0f, plinthH);
        glVertex2f(baseW, plinthH);
        glVertex2f(baseW, plinthH + wallH);
        glVertex2f(0.0f, plinthH + wallH);

    glEnd();

    // Eaves shadow
    glColor4f(0.0f, 0.0f, 0.0f, 0.22f * ambientLight);

    glBegin(GL_QUADS);

        glVertex2f(0.0f, plinthH + wallH - 8.0f);
        glVertex2f(baseW, plinthH + wallH - 8.0f);
        glVertex2f(baseW, plinthH + wallH);
        glVertex2f(0.0f, plinthH + wallH);

    glEnd();

    // 3. Front Verandah
    float verandahW = 62.0f;
    float verandahH = 50.0f;

    setAmbColor(
        wallColor.r * 0.72f,
        wallColor.g * 0.72f,
        wallColor.b * 0.72f,
        ambientLight
    );

    glBegin(GL_QUADS);

        glVertex2f(8.0f, plinthH);
        glVertex2f(8.0f + verandahW, plinthH);
        glVertex2f(8.0f + verandahW, plinthH + verandahH);
        glVertex2f(8.0f, plinthH + verandahH);

    glEnd();

    // Wooden pillars
    setAmbColor(0.36f, 0.22f, 0.12f, ambientLight);

    float pillarW = 4.5f;

    glBegin(GL_QUADS);

        glVertex2f(10.0f, plinthH);
        glVertex2f(10.0f + pillarW, plinthH);
        glVertex2f(10.0f + pillarW, plinthH + verandahH);
        glVertex2f(10.0f, plinthH + verandahH);

        glVertex2f(
            8.0f + verandahW - pillarW - 2.0f,
            plinthH
        );

        glVertex2f(
            8.0f + verandahW - 2.0f,
            plinthH
        );

        glVertex2f(
            8.0f + verandahW - 2.0f,
            plinthH + verandahH
        );

        glVertex2f(
            8.0f + verandahW - pillarW - 2.0f,
            plinthH + verandahH
        );

    glEnd();

    // Verandah beam
    glBegin(GL_QUADS);

        glVertex2f(8.0f, plinthH + verandahH - 4.0f);
        glVertex2f(8.0f + verandahW, plinthH + verandahH - 4.0f);
        glVertex2f(8.0f + verandahW, plinthH + verandahH);
        glVertex2f(8.0f, plinthH + verandahH);

    glEnd();

    // 4. Wooden Door
    float doorX = 22.0f;
    float doorW = 22.0f;
    float doorH = 42.0f;

    setAmbColor(0.28f, 0.16f, 0.08f, ambientLight);

    glBegin(GL_QUADS);

        glVertex2f(doorX - 2.0f, plinthH);
        glVertex2f(doorX + doorW + 2.0f, plinthH);
        glVertex2f(doorX + doorW + 2.0f, plinthH + doorH + 2.0f);
        glVertex2f(doorX - 2.0f, plinthH + doorH + 2.0f);

    glEnd();

    setAmbColor(0.46f, 0.28f, 0.14f, ambientLight);

    glBegin(GL_QUADS);

        glVertex2f(doorX, plinthH);
        glVertex2f(doorX + doorW, plinthH);
        glVertex2f(doorX + doorW, plinthH + doorH);
        glVertex2f(doorX, plinthH + doorH);

    glEnd();

    setAmbColor(0.22f, 0.12f, 0.06f, ambientLight);

    glLineWidth(1.5f);

    glBegin(GL_LINES);

        glVertex2f(doorX + doorW * 0.5f, plinthH);
        glVertex2f(doorX + doorW * 0.5f, plinthH + doorH);

    glEnd();

    // Door handles
    setAmbColor(0.85f, 0.72f, 0.20f, ambientLight);

    drawDisk(
        doorX + doorW * 0.5f - 2.0f,
        plinthH + doorH * 0.5f,
        1.2f,
        8
    );

    drawDisk(
        doorX + doorW * 0.5f + 2.0f,
        plinthH + doorH * 0.5f,
        1.2f,
        8
    );

    // 5. Windows
    float winX = 90.0f;
    float winY = plinthH + 24.0f;
    float winW = 28.0f;
    float winH = 26.0f;

    // Window frame
    setAmbColor(0.30f, 0.18f, 0.10f, ambientLight);

    glBegin(GL_QUADS);

        glVertex2f(winX - 2.0f, winY - 2.0f);
        glVertex2f(winX + winW + 2.0f, winY - 2.0f);
        glVertex2f(winX + winW + 2.0f, winY + winH + 2.0f);
        glVertex2f(winX - 2.0f, winY + winH + 2.0f);

    glEnd();

    // AUTOMATIC GLOWING WINDOWS
    if (ambientLight < 0.68f) {

        // Warm yellow light at night
        glColor3f(1.0f, 0.68f, 0.20f);

    }
    else {

        // Dark glass during daytime
        setAmbColor(0.14f, 0.12f, 0.16f, ambientLight);

    }

    glBegin(GL_QUADS);

        glVertex2f(winX, winY);
        glVertex2f(winX + winW, winY);
        glVertex2f(winX + winW, winY + winH);
        glVertex2f(winX, winY + winH);

    glEnd();

    // Window grills
    setAmbColor(0.45f, 0.35f, 0.25f, ambientLight);

    glLineWidth(1.5f);

    glBegin(GL_LINES);

        glVertex2f(winX + winW * 0.33f, winY);
        glVertex2f(winX + winW * 0.33f, winY + winH);

        glVertex2f(winX + winW * 0.66f, winY);
        glVertex2f(winX + winW * 0.66f, winY + winH);

        glVertex2f(winX, winY + winH * 0.5f);
        glVertex2f(winX + winW, winY + winH * 0.5f);

    glEnd();

    // Wooden shutters
    setAmbColor(0.48f, 0.28f, 0.15f, ambientLight);

    glBegin(GL_QUADS);

        glVertex2f(winX - 10.0f, winY + 2.0f);
        glVertex2f(winX - 2.0f, winY + 2.0f);
        glVertex2f(winX - 2.0f, winY + winH - 2.0f);
        glVertex2f(winX - 10.0f, winY + winH - 2.0f);

        glVertex2f(winX + winW + 2.0f, winY + 2.0f);
        glVertex2f(winX + winW + 10.0f, winY + 2.0f);
        glVertex2f(winX + winW + 10.0f, winY + winH - 2.0f);
        glVertex2f(winX + winW + 2.0f, winY + winH - 2.0f);

    glEnd();

    // 6. Terracotta Roof
    float roofBaseY = plinthH + wallH;
    float roofTopY = roofBaseY + roofH;

    glBegin(GL_POLYGON);

        setAmbColor(
            roofColor.r,
            roofColor.g,
            roofColor.b,
            ambientLight
        );

        glVertex2f(-roofOverhang, roofBaseY);
        glVertex2f(baseW + roofOverhang, roofBaseY);

        setAmbColor(
            roofColor.r * 1.15f,
            roofColor.g * 1.15f,
            roofColor.b * 1.15f,
            ambientLight
        );

        glVertex2f(baseW * 0.85f, roofTopY);
        glVertex2f(baseW * 0.15f, roofTopY);

    glEnd();

    setAmbColor(
        roofColor.r * 0.75f,
        roofColor.g * 0.75f,
        roofColor.b * 0.75f,
        ambientLight
    );

    glBegin(GL_QUADS);

        glVertex2f(baseW * 0.13f, roofTopY);
        glVertex2f(baseW * 0.87f, roofTopY);
        glVertex2f(baseW * 0.87f, roofTopY + 4.0f);
        glVertex2f(baseW * 0.13f, roofTopY + 4.0f);

    glEnd();

    // Roof tile rows
    setAmbColor(
        roofColor.r * 0.65f,
        roofColor.g * 0.65f,
        roofColor.b * 0.65f,
        ambientLight
    );

    glLineWidth(1.6f);

    int numTileRows = 6;

    for (int i = 1; i < numTileRows; ++i) {

        float t = static_cast<float>(i) / numTileRows;

        float yRow = roofBaseY + t * roofH;

        float xLeft =
            -roofOverhang +
            t * (baseW * 0.15f + roofOverhang);

        float xRight =
            (baseW + roofOverhang) -
            t * (baseW + roofOverhang - baseW * 0.85f);

        glBegin(GL_LINES);

            glVertex2f(xLeft, yRow);
            glVertex2f(xRight, yRow);

        glEnd();
    }

    // Vertical roof flutes
    int numFlutes = 10;

    for (int i = 1; i <= numFlutes; ++i) {

        float t = static_cast<float>(i) / (numFlutes + 1);

        float xBottom =
            -roofOverhang + t * (baseW + 2.0f * roofOverhang);

        float xTop =
            baseW * 0.15f + t * (baseW * 0.70f);

        glBegin(GL_LINES);

            glVertex2f(xBottom, roofBaseY);
            glVertex2f(xTop, roofTopY);

        glEnd();
    }

    // Chimney removed as requested.

    glPopMatrix();
}

// ============================================================
// AUTOMATIC STREETLIGHT
// ============================================================

void VillageLayer::drawStreetlight(
    float posX,
    float posY,
    float scale,
    float ambientLight
) {

    // OFF during daytime
    if (ambientLight >= 0.68f) {
        return;
    }

    glPushMatrix();

    glTranslatef(posX, posY, 0.0f);
    glScalef(scale, scale, 1.0f);

    // Metal pole
    glColor3f(0.20f, 0.20f, 0.23f);

    glLineWidth(5.0f);

    glBegin(GL_LINES);

        glVertex2f(0.0f, 0.0f);
        glVertex2f(0.0f, 115.0f);

    glEnd();

    // Lamp support
    glBegin(GL_LINES);

        glVertex2f(0.0f, 108.0f);
        glVertex2f(18.0f, 108.0f);

    glEnd();

    // Lamp holder
    glColor3f(0.25f, 0.23f, 0.18f);

    glBegin(GL_QUADS);

        glVertex2f(12.0f, 105.0f);
        glVertex2f(30.0f, 105.0f);
        glVertex2f(30.0f, 111.0f);
        glVertex2f(12.0f, 111.0f);

    glEnd();

    // Yellow bulb
    glColor3f(1.0f, 0.85f, 0.25f);

    VillageLayer::drawDisk(24.0f, 101.0f, 9.0f, 16);

    // Bright centre
    glColor3f(1.0f, 0.97f, 0.70f);

    VillageLayer::drawDisk(24.0f, 101.0f, 4.0f, 12);

    glLineWidth(1.0f);

    glPopMatrix();
}

// ============================================================
// TULSI VRINDAVAN
// ============================================================

void VillageLayer::drawTulsiVrindavan(
    float posX,
    float posY,
    float scale,
    float ambientLight
) {

    glPushMatrix();

    glTranslatef(posX, posY, 0.0f);
    glScalef(scale, scale, 1.0f);

    setAmbColor(0.65f, 0.28f, 0.18f, ambientLight);

    glBegin(GL_QUADS);

        glVertex2f(-12.0f, 0.0f);
        glVertex2f(12.0f, 0.0f);
        glVertex2f(12.0f, 4.0f);
        glVertex2f(-12.0f, 4.0f);

    glEnd();

    setAmbColor(0.75f, 0.32f, 0.20f, ambientLight);

    glBegin(GL_QUADS);

        glVertex2f(-8.0f, 4.0f);
        glVertex2f(8.0f, 4.0f);
        glVertex2f(7.0f, 20.0f);
        glVertex2f(-7.0f, 20.0f);

    glEnd();

    setAmbColor(0.82f, 0.38f, 0.24f, ambientLight);

    glBegin(GL_QUADS);

        glVertex2f(-10.0f, 20.0f);
        glVertex2f(10.0f, 20.0f);
        glVertex2f(9.0f, 25.0f);
        glVertex2f(-9.0f, 25.0f);

    glEnd();

    setAmbColor(0.25f, 0.12f, 0.08f, ambientLight);

    glBegin(GL_QUADS);

        glVertex2f(-3.0f, 8.0f);
        glVertex2f(3.0f, 8.0f);
        glVertex2f(3.0f, 15.0f);
        glVertex2f(-3.0f, 15.0f);

    glEnd();

    setAmbColor(0.18f, 0.48f, 0.15f, ambientLight);

    drawDisk(-3.0f, 29.0f, 5.0f, 12);
    drawDisk(3.0f, 29.0f, 5.0f, 12);

    setAmbColor(0.24f, 0.60f, 0.18f, ambientLight);

    drawDisk(0.0f, 33.0f, 6.0f, 12);

    setAmbColor(0.60f, 0.28f, 0.65f, ambientLight);

    glLineWidth(1.8f);

    glBegin(GL_LINES);

        glVertex2f(0.0f, 35.0f);
        glVertex2f(0.0f, 42.0f);

        glVertex2f(-3.0f, 32.0f);
        glVertex2f(-4.0f, 39.0f);

        glVertex2f(3.0f, 32.0f);
        glVertex2f(4.0f, 39.0f);

    glEnd();

    glPopMatrix();
}

// ============================================================
// BANYAN TREE
// ============================================================

void VillageLayer::drawBanyanTree(
    float posX,
    float posY,
    float scale,
    float ambientLight
) {

    glPushMatrix();

    glTranslatef(posX, posY, 0.0f);
    glScalef(scale, scale, 1.0f);

    setAmbColor(0.35f, 0.22f, 0.14f, ambientLight);

    glBegin(GL_POLYGON);

        glVertex2f(-32.0f, 0.0f);
        glVertex2f(32.0f, 0.0f);
        glVertex2f(22.0f, 25.0f);
        glVertex2f(16.0f, 60.0f);
        glVertex2f(-16.0f, 60.0f);
        glVertex2f(-22.0f, 25.0f);

    glEnd();

    setAmbColor(0.42f, 0.28f, 0.18f, ambientLight);

    glBegin(GL_POLYGON);

        glVertex2f(-18.0f, 0.0f);
        glVertex2f(6.0f, 0.0f);
        glVertex2f(2.0f, 60.0f);
        glVertex2f(-12.0f, 60.0f);

    glEnd();

    setAmbColor(0.32f, 0.20f, 0.12f, ambientLight);

    glBegin(GL_POLYGON);

        glVertex2f(-16.0f, 55.0f);
        glVertex2f(-8.0f, 62.0f);
        glVertex2f(-75.0f, 92.0f);
        glVertex2f(-80.0f, 82.0f);

    glEnd();

    glBegin(GL_POLYGON);

        glVertex2f(8.0f, 62.0f);
        glVertex2f(16.0f, 55.0f);
        glVertex2f(82.0f, 85.0f);
        glVertex2f(76.0f, 95.0f);

    glEnd();

    glBegin(GL_POLYGON);

        glVertex2f(-10.0f, 60.0f);
        glVertex2f(10.0f, 60.0f);
        glVertex2f(25.0f, 105.0f);
        glVertex2f(-20.0f, 110.0f);

    glEnd();

    // Aerial roots
    setAmbColor(0.38f, 0.24f, 0.15f, ambientLight);

    glLineWidth(2.2f);

    glBegin(GL_LINES);

        glVertex2f(-58.0f, 86.0f);
        glVertex2f(-58.0f, 0.0f);

        glVertex2f(-38.0f, 80.0f);
        glVertex2f(-36.0f, 0.0f);

        glVertex2f(-24.0f, 75.0f);
        glVertex2f(-22.0f, 0.0f);

        glVertex2f(42.0f, 82.0f);
        glVertex2f(40.0f, 0.0f);

        glVertex2f(65.0f, 88.0f);
        glVertex2f(66.0f, 0.0f);

        glVertex2f(-48.0f, 83.0f);
        glVertex2f(-48.0f, 32.0f);

        glVertex2f(54.0f, 85.0f);
        glVertex2f(54.0f, 28.0f);

    glEnd();

    // Gentle wind movement of the banyan crown.
    const float banyanSway = 2.0f * std::sin(windTimeSeconds() * 1.15f);
    glPushMatrix();
    glTranslatef(0.0f, 60.0f, 0.0f);
    glRotatef(banyanSway, 0.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, -60.0f, 0.0f);

    // Canopy
    setAmbColor(0.12f, 0.36f, 0.14f, ambientLight);

    drawDisk(-70.0f, 110.0f, 42.0f, 18);
    drawDisk(70.0f, 115.0f, 44.0f, 18);
    drawDisk(-35.0f, 135.0f, 48.0f, 18);
    drawDisk(35.0f, 138.0f, 50.0f, 18);
    drawDisk(0.0f, 155.0f, 46.0f, 18);

    setAmbColor(0.18f, 0.48f, 0.18f, ambientLight);

    drawDisk(-55.0f, 118.0f, 38.0f, 18);
    drawDisk(55.0f, 122.0f, 40.0f, 18);
    drawDisk(-20.0f, 142.0f, 44.0f, 18);
    drawDisk(25.0f, 146.0f, 42.0f, 18);
    drawDisk(0.0f, 125.0f, 45.0f, 18);

    setAmbColor(0.28f, 0.62f, 0.22f, ambientLight);

    drawDisk(-45.0f, 132.0f, 30.0f, 16);
    drawDisk(45.0f, 135.0f, 32.0f, 16);
    drawDisk(-10.0f, 154.0f, 34.0f, 16);
    drawDisk(15.0f, 158.0f, 32.0f, 16);
    drawDisk(0.0f, 168.0f, 26.0f, 16);

    glPopMatrix(); // End canopy sway
    glPopMatrix(); // End tree placement
}

// ============================================================

void VillageLayer::drawNeemTree(
    float posX,
    float posY,
    float scale,
    float ambientLight
) {

    glPushMatrix();

    glTranslatef(posX, posY, 0.0f);
    glScalef(scale, scale, 1.0f);

    setAmbColor(0.38f, 0.26f, 0.18f, ambientLight);

    glBegin(GL_POLYGON);

        glVertex2f(-8.0f, 0.0f);
        glVertex2f(8.0f, 0.0f);
        glVertex2f(5.0f, 65.0f);
        glVertex2f(-5.0f, 65.0f);

    glEnd();

    setAmbColor(0.48f, 0.35f, 0.24f, ambientLight);

    glLineWidth(1.8f);

    glBegin(GL_LINES);

        glVertex2f(-2.0f, 0.0f);
        glVertex2f(-1.0f, 60.0f);

        glVertex2f(3.0f, 0.0f);
        glVertex2f(2.0f, 55.0f);

    glEnd();

    setAmbColor(0.34f, 0.22f, 0.14f, ambientLight);

    glLineWidth(4.0f);

    glBegin(GL_LINES);

        glVertex2f(0.0f, 60.0f);
        glVertex2f(-22.0f, 95.0f);

        glVertex2f(0.0f, 60.0f);
        glVertex2f(20.0f, 98.0f);

        glVertex2f(0.0f, 60.0f);
        glVertex2f(0.0f, 110.0f);

    glEnd();

    // Gentle wind movement of the neem crown.
    const float neemSway =
        1.6f * std::sin(windTimeSeconds() * 1.35f + posX * 0.01f);
    glPushMatrix();
    glTranslatef(0.0f, 62.0f, 0.0f);
    glRotatef(neemSway, 0.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, -62.0f, 0.0f);

    // Canopy
    setAmbColor(0.16f, 0.44f, 0.16f, ambientLight);

    drawDisk(-24.0f, 95.0f, 24.0f, 16);
    drawDisk(24.0f, 98.0f, 25.0f, 16);
    drawDisk(0.0f, 115.0f, 28.0f, 16);

    setAmbColor(0.24f, 0.58f, 0.20f, ambientLight);

    drawDisk(-16.0f, 105.0f, 22.0f, 16);
    drawDisk(18.0f, 108.0f, 22.0f, 16);
    drawDisk(0.0f, 126.0f, 24.0f, 16);

    setAmbColor(0.36f, 0.72f, 0.26f, ambientLight);

    drawDisk(-12.0f, 115.0f, 16.0f, 14);
    drawDisk(12.0f, 118.0f, 16.0f, 14);
    drawDisk(0.0f, 136.0f, 18.0f, 14);

    glPopMatrix(); // End canopy sway
    glPopMatrix(); // End tree placement
}

// ============================================================

void VillageLayer::drawCoconutTree(
    float posX,
    float posY,
    float scale,
    float trunkTilt,
    float ambientLight
) {

    glPushMatrix();

    glTranslatef(posX, posY, 0.0f);
    glScalef(scale, scale, 1.0f);

    float trunkHeight = 150.0f;
    int segments = 14;

    float currentX = 0.0f;
    float currentY = 0.0f;

    float segH = trunkHeight / segments;

    for (int i = 0; i < segments; ++i) {

        float nextY = currentY + segH;

        float nextX = currentX + trunkTilt * (i * 2.2f);

        float wBottom = 8.0f - (i * 0.28f);
        float wTop = 8.0f - ((i + 1) * 0.28f);

        setAmbColor(0.42f, 0.30f, 0.20f, ambientLight);

        glBegin(GL_QUADS);

            glVertex2f(currentX - wBottom * 0.5f, currentY);
            glVertex2f(currentX + wBottom * 0.5f, currentY);
            glVertex2f(nextX + wTop * 0.5f, nextY);
            glVertex2f(nextX - wTop * 0.5f, nextY);

        glEnd();

        setAmbColor(0.28f, 0.18f, 0.12f, ambientLight);

        glLineWidth(1.8f);

        glBegin(GL_LINES);

            glVertex2f(currentX - wBottom * 0.5f, currentY);
            glVertex2f(currentX + wBottom * 0.5f, currentY);

        glEnd();

        currentX = nextX;
        currentY = nextY;
    }

    float crownX = currentX;
    float crownY = currentY;

    // Coconuts
    setAmbColor(0.40f, 0.32f, 0.15f, ambientLight);

    drawDisk(crownX - 5.0f, crownY - 4.0f, 4.0f, 10);
    drawDisk(crownX + 4.0f, crownY - 3.0f, 4.2f, 10);

    setAmbColor(0.48f, 0.52f, 0.18f, ambientLight);

    drawDisk(crownX - 1.0f, crownY - 6.0f, 4.0f, 10);

    // Fronds
    float frondAngles[] = {
        -155.0f, -125.0f, -80.0f, -40.0f,
        15.0f, 50.0f, 95.0f, 140.0f
    };

    float frondLengths[] = {
        65.0f, 72.0f, 78.0f, 74.0f,
        76.0f, 72.0f, 68.0f, 64.0f
    };

    const float palmWind = windTimeSeconds();

    for (int f = 0; f < 8; ++f) {

        // Each frond bends gently with its own wind phase.
        const float frondSway =
            3.2f * std::sin(palmWind * 1.45f + f * 0.85f + posX * 0.006f);

        glPushMatrix();
        glTranslatef(crownX, crownY, 0.0f);
        glRotatef(frondSway, 0.0f, 0.0f, 1.0f);
        glTranslatef(-crownX, -crownY, 0.0f);

        float rad = frondAngles[f] * (PI / 180.0f);

        float len = frondLengths[f];

        float midX = crownX + std::cos(rad) * (len * 0.55f);
        float midY = crownY + std::sin(rad) * (len * 0.55f) + 12.0f;

        float tipX = crownX + std::cos(rad) * len;
        float tipY = crownY + std::sin(rad) * len - 16.0f;

        setAmbColor(0.20f, 0.48f, 0.16f, ambientLight);

        glLineWidth(2.2f);

        glBegin(GL_LINE_STRIP);

            glVertex2f(crownX, crownY);
            glVertex2f(midX, midY);
            glVertex2f(tipX, tipY);

        glEnd();

        int numLeaflets = 10;

        setAmbColor(0.26f, 0.62f, 0.20f, ambientLight);

        glLineWidth(1.6f);

        for (int k = 1; k < numLeaflets; ++k) {

            float u = static_cast<float>(k) / numLeaflets;

            float bx =
                (1 - u) * (1 - u) * crownX +
                2 * (1 - u) * u * midX +
                u * u * tipX;

            float by =
                (1 - u) * (1 - u) * crownY +
                2 * (1 - u) * u * midY +
                u * u * tipY;

            float leafletLen =
                (1.0f - std::abs(u - 0.5f) * 1.5f) * 16.0f;

            glBegin(GL_LINES);

                glVertex2f(bx, by);
                glVertex2f(bx - 3.0f, by - leafletLen);

                glVertex2f(bx, by);
                glVertex2f(bx + 3.0f, by - leafletLen);

            glEnd();
        }

        glPopMatrix(); // End this frond's wind movement
    }

    glPopMatrix(); // End palm placement
}

// ============================================================
// FENCE
// ============================================================

void VillageLayer::drawFence(
    float startX,
    float startY,
    float endX,
    float endY,
    int numPosts,
    float ambientLight
) {

    if (numPosts < 2) {
        numPosts = 2;
    }

    float postHeight = 22.0f;
    float postWidth = 3.5f;

    setAmbColor(0.48f, 0.35f, 0.22f, ambientLight);

    glLineWidth(2.2f);

    glBegin(GL_LINES);

        glVertex2f(startX, startY + postHeight * 0.35f);
        glVertex2f(endX, endY + postHeight * 0.35f);

        glVertex2f(startX, startY + postHeight * 0.75f);
        glVertex2f(endX, endY + postHeight * 0.75f);

    glEnd();

    for (int i = 0; i < numPosts; ++i) {

        float t = static_cast<float>(i) / (numPosts - 1);

        float px = startX + t * (endX - startX);
        float py = startY + t * (endY - startY);

        setAmbColor(0.42f, 0.30f, 0.18f, ambientLight);

        glBegin(GL_QUADS);

            glVertex2f(px - postWidth * 0.5f, py);
            glVertex2f(px + postWidth * 0.5f, py);
            glVertex2f(px + postWidth * 0.5f, py + postHeight);
            glVertex2f(px - postWidth * 0.5f, py + postHeight);

        glEnd();

        setAmbColor(0.50f, 0.36f, 0.22f, ambientLight);

        glBegin(GL_TRIANGLES);

            glVertex2f(px - postWidth * 0.5f, py + postHeight);
            glVertex2f(px + postWidth * 0.5f, py + postHeight);
            glVertex2f(px, py + postHeight + 4.0f);

        glEnd();
    }
}

// ============================================================
// FLOWER BED
// ============================================================

void VillageLayer::drawFlowerBed(
    float posX,
    float posY,
    float width,
    int flowerCount,
    float ambientLight
) {

    int numBushes = static_cast<int>(width / 14.0f) + 1;

    for (int i = 0; i < numBushes; ++i) {

        float bx = posX + (i * 12.0f);

        setAmbColor(0.18f, 0.50f, 0.16f, ambientLight);

        drawDisk(bx, posY + 6.0f, 9.0f, 10);

        setAmbColor(0.26f, 0.65f, 0.22f, ambientLight);

        drawDisk(bx + 3.0f, posY + 8.0f, 7.5f, 10);
    }

    Color3f flowerColors[] = {
        { 0.95f, 0.52f, 0.08f },
        { 0.92f, 0.18f, 0.22f },
        { 0.98f, 0.85f, 0.12f },
        { 0.92f, 0.38f, 0.65f }
    };

    for (int k = 0; k < flowerCount; ++k) {

        float fx =
            posX + 4.0f +
            (k * (width - 8.0f) / flowerCount);

        float fy = posY + 6.0f + ((k % 3) * 3.5f);

        const auto& col = flowerColors[k % 4];

        setAmbColor(col.r, col.g, col.b, ambientLight);

        drawDisk(fx, fy, 2.8f, 8);

        setAmbColor(0.40f, 0.20f, 0.05f, ambientLight);

        drawDisk(fx, fy, 1.0f, 6);
    }
}

// ============================================================
// COMPLETE VILLAGE COMPOSITION
// ============================================================

void VillageLayer::renderVillage(
    int screenWidth,
    int screenHeight,
    float ambientLight
) {

    (void)screenWidth;
    (void)screenHeight;

    // LAYER 1: Background Trees
    drawCoconutTree(1170.0f, 160.0f, 0.82f, 0.06f, ambientLight);
    drawCoconutTree(1225.0f, 185.0f, 0.70f, -0.05f, ambientLight);

    drawNeemTree(190.0f, 195.0f, 0.72f, ambientLight);
    drawNeemTree(360.0f, 205.0f, 0.68f, ambientLight);

    // LAYER 2: Midground House 3
    drawFence(260.0f, 175.0f, 315.0f, 175.0f, 4, ambientLight);

    drawVillageHouse(
        310.0f, 175.0f, 0.70f,
        {0.86f, 0.78f, 0.64f},
        {0.78f, 0.32f, 0.18f},
        false,
        ambientLight
    );

    drawFlowerBed(315.0f, 170.0f, 50.0f, 6, ambientLight);

    // LAYER 3: Midground House 2
    drawNeemTree(450.0f, 205.0f, 0.68f, ambientLight);

    drawVillageHouse(
        630.0f, 115.0f, 0.82f,
        {0.90f, 0.82f, 0.68f},
        {0.82f, 0.34f, 0.18f},
        false,
        ambientLight
    );

    drawFence(745.0f, 112.0f, 810.0f, 112.0f, 5, ambientLight);

    drawFlowerBed(750.0f, 108.0f, 55.0f, 7, ambientLight);

    drawCoconutTree(845.0f, 125.0f, 0.95f, 0.08f, ambientLight);

    // LAYER 4: Foreground Banyan Tree
    drawBanyanTree(110.0f, 60.0f, 1.15f, ambientLight);

    // LAYER 5: Primary Village House 1
    drawFence(155.0f, 40.0f, 230.0f, 40.0f, 6, ambientLight);

    drawFlowerBed(160.0f, 34.0f, 65.0f, 8, ambientLight);

    drawVillageHouse(
        225.0f, 40.0f, 1.05f,
        {0.88f, 0.74f, 0.58f},
        {0.84f, 0.32f, 0.16f},
        false,
        ambientLight
    );

    drawTulsiVrindavan(325.0f, 32.0f, 1.0f, ambientLight);

    // LAYER 6: Foreground House 4
    drawVillageHouse(
        710.0f, 30.0f, 0.98f,
        {0.84f, 0.80f, 0.70f},
        {0.76f, 0.30f, 0.16f},
        true,
        ambientLight
    );

    drawFence(645.0f, 26.0f, 715.0f, 26.0f, 5, ambientLight);

    drawFlowerBed(650.0f, 22.0f, 60.0f, 8, ambientLight);

    drawCoconutTree(1130.0f, 70.0f, 1.02f, -0.06f, ambientLight);

    // LAYER 7: CHILDREN PLAYING ON THE OPEN GRASS
    drawChildrenPlaying(ambientLight);

    // LAYER 8: AUTOMATIC NIGHT-TIME STREETLIGHTS
    // These turn ON automatically when ambient light decreases.

    // Streetlights beside the village road
drawStreetlight(595.0f, 180.0f, 0.85f, ambientLight);
drawStreetlight(480.0f, 105.0f, 0.90f, ambientLight);
drawStreetlight(390.0f, 15.0f, 0.85f, ambientLight);


}