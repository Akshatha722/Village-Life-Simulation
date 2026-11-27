#define NOMINMAX
#include "TerrainLayer.h"
#include <cmath>
#include <chrono>
#include <algorithm>

namespace {
// Applies ambient illumination with subtle nocturnal tint
inline void setAmbColor(float r, float g, float b, float ambient) {
    float nightBlue = (ambient < 0.70f) ? (0.70f - ambient) * 0.10f : 0.0f;

    glColor3f(
        r * ambient,
        g * ambient,
        (std::min)(1.0f, b * ambient + nightBlue)
    );
}
}

void TerrainLayer::drawSky(int screenWidth, int screenHeight, Color3f skyTop, Color3f skyHorizon) {
    float w = static_cast<float>(screenWidth);
    float h = static_cast<float>(screenHeight);
    float horizonY = h * 0.38f;

    // Intermediate sky color for smooth natural gradient
    Color3f skyMid = {
        skyTop.r * 0.5f + skyHorizon.r * 0.5f,
        skyTop.g * 0.5f + skyHorizon.g * 0.5f,
        skyTop.b * 0.5f + skyHorizon.b * 0.5f
    };

    glBegin(GL_QUADS);
        // Top sky (Zenith)
        glColor3f(skyTop.r, skyTop.g, skyTop.b);
        glVertex2f(0.0f, h);
        glVertex2f(w, h);

        // Mid sky
        glColor3f(skyMid.r, skyMid.g, skyMid.b);
        glVertex2f(w, horizonY + (h - horizonY) * 0.45f);
        glVertex2f(0.0f, horizonY + (h - horizonY) * 0.45f);

        // Mid sky to horizon
        glColor3f(skyMid.r, skyMid.g, skyMid.b);
        glVertex2f(0.0f, horizonY + (h - horizonY) * 0.45f);
        glVertex2f(w, horizonY + (h - horizonY) * 0.45f);

        // Horizon
        glColor3f(skyHorizon.r, skyHorizon.g, skyHorizon.b);
        glVertex2f(w, horizonY);
        glVertex2f(0.0f, horizonY);
    glEnd();
}

void TerrainLayer::drawDistantMountains(int screenWidth, int screenHeight, float ambientLight) {
    (void)screenWidth;
    float h = static_cast<float>(screenHeight);
    float base = h * 0.38f;

    struct MountainPeak {
        float x1, xPeak, x2, yPeak;
        Color3f colSunlit;
        Color3f colShaded;
    };

    MountainPeak peaks[] = {
        // Far background range (Muted blue-green teal)
        { -40.0f, 150.0f, 360.0f, base + 210.0f, {0.32f, 0.50f, 0.48f}, {0.22f, 0.38f, 0.38f} },
        { 240.0f, 430.0f, 660.0f, base + 240.0f, {0.30f, 0.48f, 0.46f}, {0.20f, 0.36f, 0.36f} },
        { 540.0f, 720.0f, 950.0f, base + 195.0f, {0.33f, 0.52f, 0.50f}, {0.23f, 0.40f, 0.40f} },
        { 820.0f, 1020.0f, 1260.0f, base + 230.0f, {0.29f, 0.47f, 0.46f}, {0.19f, 0.35f, 0.36f} },
        { 1100.0f, 1220.0f, 1340.0f, base + 180.0f, {0.32f, 0.50f, 0.48f}, {0.22f, 0.38f, 0.38f} },

        // Secondary mid-mountain range (Deeper richer green)
        { 40.0f, 260.0f, 520.0f, base + 160.0f, {0.26f, 0.50f, 0.28f}, {0.17f, 0.38f, 0.22f} },
        { 420.0f, 590.0f, 780.0f, base + 145.0f, {0.28f, 0.52f, 0.30f}, {0.18f, 0.40f, 0.24f} },
        { 690.0f, 890.0f, 1140.0f, base + 170.0f, {0.25f, 0.49f, 0.27f}, {0.16f, 0.37f, 0.21f} },
        { 980.0f, 1150.0f, 1320.0f, base + 130.0f, {0.27f, 0.51f, 0.29f}, {0.18f, 0.39f, 0.23f} }
    };

    for (const auto &m : peaks) {
        // Left sunlit mountain slope
        glBegin(GL_TRIANGLES);
            setAmbColor(m.colSunlit.r, m.colSunlit.g, m.colSunlit.b, ambientLight);
            glVertex2f(m.xPeak, m.yPeak);
            setAmbColor(m.colSunlit.r * 0.85f, m.colSunlit.g * 0.85f, m.colSunlit.b * 0.85f, ambientLight);
            glVertex2f(m.x1, base);
            setAmbColor(m.colSunlit.r * 0.90f, m.colSunlit.g * 0.90f, m.colSunlit.b * 0.90f, ambientLight);
            glVertex2f(m.xPeak, base);
        glEnd();

        // Right shaded mountain slope
        glBegin(GL_TRIANGLES);
            setAmbColor(m.colShaded.r, m.colShaded.g, m.colShaded.b, ambientLight);
            glVertex2f(m.xPeak, m.yPeak);
            setAmbColor(m.colShaded.r * 0.80f, m.colShaded.g * 0.80f, m.colShaded.b * 0.80f, ambientLight);
            glVertex2f(m.xPeak, base);
            setAmbColor(m.colShaded.r * 0.75f, m.colShaded.g * 0.75f, m.colShaded.b * 0.75f, ambientLight);
            glVertex2f(m.x2, base);
        glEnd();

        // Mountain ridge highlight line
        glLineWidth(1.5f);
        glBegin(GL_LINES);
            glColor4f(1.0f, 1.0f, 1.0f, 0.25f * ambientLight);
            glVertex2f(m.xPeak, m.yPeak);
            glColor4f(1.0f, 1.0f, 1.0f, 0.05f * ambientLight);
            glVertex2f(m.xPeak, base);
        glEnd();
    }
}

void TerrainLayer::drawFoothills(int screenWidth, int screenHeight, float ambientLight) {
    float w = static_cast<float>(screenWidth);
    float base = screenHeight * 0.34f;

    // Rolling green foothills at the base of the mountains
    glBegin(GL_POLYGON);
        setAmbColor(0.24f, 0.58f, 0.22f, ambientLight);
        glVertex2f(0.0f, base);
        glVertex2f(120.0f, base + 45.0f);
        glVertex2f(280.0f, base + 25.0f);
        glVertex2f(440.0f, base + 55.0f);
        glVertex2f(620.0f, base + 30.0f);
        glVertex2f(780.0f, base + 48.0f);
        glVertex2f(960.0f, base + 28.0f);
        glVertex2f(1120.0f, base + 50.0f);
        glVertex2f(w, base + 20.0f);
        glVertex2f(w, base - 20.0f);
        glVertex2f(0.0f, base - 20.0f);
    glEnd();

    // Foreground lush foothill ridge
    glBegin(GL_POLYGON);
        setAmbColor(0.28f, 0.64f, 0.24f, ambientLight);
        glVertex2f(0.0f, base - 10.0f);
        glVertex2f(180.0f, base + 35.0f);
        glVertex2f(380.0f, base + 15.0f);
        glVertex2f(540.0f, base + 38.0f);
        glVertex2f(740.0f, base + 18.0f);
        glVertex2f(920.0f, base + 36.0f);
        glVertex2f(1080.0f, base + 15.0f);
        glVertex2f(w, base + 25.0f);
        glVertex2f(w, base - 40.0f);
        glVertex2f(0.0f, base - 40.0f);
    glEnd();
}

void TerrainLayer::drawAgriculturalFields(int screenWidth, int screenHeight, float ambientLight) {
    (void)screenWidth;
    float baseY = screenHeight * 0.26f;
    float topY = screenHeight * 0.36f;

    // Field 1: Lush green paddy field
    glBegin(GL_QUADS);
        setAmbColor(0.22f, 0.60f, 0.18f, ambientLight);
        glVertex2f(0.0f, topY);
        glVertex2f(260.0f, topY);

        setAmbColor(0.30f, 0.72f, 0.22f, ambientLight);
        glVertex2f(330.0f, baseY);
        glVertex2f(0.0f, baseY);
    glEnd();

    // Paddy field furrow lines
    setAmbColor(0.18f, 0.50f, 0.14f, ambientLight);
    glLineWidth(1.5f);
    for (int i = 1; i <= 5; ++i) {
        float t = i / 6.0f;
        glBegin(GL_LINES);
            glVertex2f(t * 260.0f, topY);
            glVertex2f(t * 330.0f, baseY);
        glEnd();
    }

    // Field 2: Golden-green young wheat / mustard crop field
    glBegin(GL_QUADS);
        setAmbColor(0.56f, 0.68f, 0.16f, ambientLight);
        glVertex2f(265.0f, topY);
        glVertex2f(520.0f, topY);

        setAmbColor(0.68f, 0.80f, 0.22f, ambientLight);
        glVertex2f(610.0f, baseY);
        glVertex2f(335.0f, baseY);
    glEnd();

    // Wheat crop striations
    setAmbColor(0.48f, 0.58f, 0.12f, ambientLight);
    glLineWidth(1.5f);
    for (int i = 1; i <= 5; ++i) {
        float t = i / 6.0f;
        glBegin(GL_LINES);
            glVertex2f(265.0f + t * (520.0f - 265.0f), topY);
            glVertex2f(335.0f + t * (610.0f - 335.0f), baseY);
        glEnd();
    }

    // Field 3: Fresh green agricultural field
glBegin(GL_QUADS);
    setAmbColor(0.22f, 0.48f, 0.16f, ambientLight);
    glVertex2f(525.0f, topY);
    glVertex2f(720.0f, topY);

    setAmbColor(0.32f, 0.60f, 0.20f, ambientLight);
    glVertex2f(790.0f, baseY);
    glVertex2f(615.0f, baseY);
glEnd();

    // Plow furrows
    setAmbColor(0.14f, 0.34f, 0.10f, ambientLight);
    glLineWidth(1.5f);
    for (int i = 1; i <= 5; ++i) {
        float t = i / 6.0f;
        glBegin(GL_LINES);
            glVertex2f(525.0f + t * (720.0f - 525.0f), topY);
            glVertex2f(615.0f + t * (790.0f - 615.0f), baseY);
        glEnd();
    }

    // Earthen field boundaries ('Medh')
    glLineWidth(3.0f);
    setAmbColor(0.42f, 0.32f, 0.18f, ambientLight);
    glBegin(GL_LINES);
        glVertex2f(262.0f, topY); glVertex2f(332.0f, baseY);
        glVertex2f(522.0f, topY); glVertex2f(612.0f, baseY);
        glVertex2f(722.0f, topY); glVertex2f(792.0f, baseY);
        glVertex2f(0.0f, baseY);   glVertex2f(792.0f, baseY);
        glVertex2f(0.0f, topY);   glVertex2f(722.0f, topY);
    glEnd();
}

void TerrainLayer::drawVillageGround(int screenWidth, int screenHeight, float ambientLight) {
    float w = static_cast<float>(screenWidth);
    float h = static_cast<float>(screenHeight);
    float groundTopY = h * 0.26f;

    // Main village land plane
    glBegin(GL_QUADS);
        setAmbColor(0.35f, 0.65f, 0.24f, ambientLight);
        glVertex2f(0.0f, groundTopY);
        glVertex2f(w, groundTopY);

        setAmbColor(0.38f, 0.62f, 0.22f, ambientLight);
        glVertex2f(w, groundTopY * 0.45f);
        glVertex2f(0.0f, groundTopY * 0.45f);

        setAmbColor(0.38f, 0.62f, 0.22f, ambientLight);
        glVertex2f(0.0f, groundTopY * 0.45f);
        glVertex2f(w, groundTopY * 0.45f);

        setAmbColor(0.32f, 0.52f, 0.18f, ambientLight);
        glVertex2f(w, 0.0f);
        glVertex2f(0.0f, 0.0f);
    glEnd();

    // Grassy hillock accents
    setAmbColor(0.36f, 0.66f, 0.25f, ambientLight);
    glBegin(GL_POLYGON);
        glVertex2f(20.0f, 60.0f);
        glVertex2f(120.0f, 95.0f);
        glVertex2f(240.0f, 105.0f);
        glVertex2f(360.0f, 80.0f);
        glVertex2f(440.0f, 40.0f);
        glVertex2f(220.0f, 20.0f);
    glEnd();

    setAmbColor(0.30f, 0.58f, 0.20f, ambientLight);
    glBegin(GL_POLYGON);
        glVertex2f(480.0f, 70.0f);
        glVertex2f(600.0f, 110.0f);
        glVertex2f(740.0f, 100.0f);
        glVertex2f(860.0f, 65.0f);
        glVertex2f(720.0f, 25.0f);
    glEnd();
}

void TerrainLayer::drawDirtRoad(int screenWidth, int screenHeight, float ambientLight) {
    (void)screenWidth;
    float h = static_cast<float>(screenHeight);
    float startY = h * 0.26f;

    struct RoadNode {
        float cx, cy, hw;
    };

    RoadNode nodes[] = {
        { 620.0f, startY,          14.0f },
        { 590.0f, startY - 35.0f,  18.0f },
        { 545.0f, startY - 70.0f,  24.0f },
        { 500.0f, startY - 110.0f, 32.0f },
        { 470.0f, startY - 145.0f, 42.0f },
        { 455.0f, 0.0f,            56.0f }
    };
    int nodeCount = sizeof(nodes) / sizeof(nodes[0]);

    // 1. Outer earthen shoulder
    setAmbColor(0.48f, 0.35f, 0.20f, ambientLight);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i < nodeCount; ++i) {
        float edgePadding = 7.0f + (i * 2.0f);
        glVertex2f(nodes[i].cx - nodes[i].hw - edgePadding, nodes[i].cy);
        glVertex2f(nodes[i].cx + nodes[i].hw + edgePadding, nodes[i].cy);
    }
    glEnd();

    // 2. Main brown dirt roadway
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i < nodeCount; ++i) {
        float colorTint = 0.60f + 0.10f * (static_cast<float>(i) / nodeCount);
        setAmbColor(colorTint, colorTint * 0.76f, colorTint * 0.46f, ambientLight);
        glVertex2f(nodes[i].cx - nodes[i].hw, nodes[i].cy);
        glVertex2f(nodes[i].cx + nodes[i].hw, nodes[i].cy);
    }
    glEnd();

    // 3. Central wheel & foot trail
    setAmbColor(0.52f, 0.40f, 0.22f, ambientLight);
    glLineWidth(2.5f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < nodeCount; ++i) {
        glVertex2f(nodes[i].cx - (nodes[i].hw * 0.25f), nodes[i].cy);
    }
    glEnd();

    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < nodeCount; ++i) {
        glVertex2f(nodes[i].cx + (nodes[i].hw * 0.25f), nodes[i].cy);
    }
    glEnd();
}

void TerrainLayer::drawRiver(int screenWidth, int screenHeight, float ambientLight) {
    float w = static_cast<float>(screenWidth);
    float h = static_cast<float>(screenHeight);
    float riverStartY = h * 0.30f;

    struct RiverNode {
        float leftX, rightX, y;
    };

    RiverNode riverPoints[] = {
        { 1040.0f, 1140.0f, riverStartY },
        { 1010.0f, 1125.0f, riverStartY - 35.0f },
        {  970.0f, 1105.0f, riverStartY - 75.0f },
        {  930.0f, 1085.0f, riverStartY - 115.0f },
        {  890.0f, 1070.0f, riverStartY - 150.0f },
        {  840.0f, 1050.0f, 0.0f },
        {  840.0f, w + 40.0f, 0.0f }
    };
    int numPoints = sizeof(riverPoints) / sizeof(riverPoints[0]);

    // 1. Sandy riverbanks
    setAmbColor(0.55f, 0.48f, 0.32f, ambientLight);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i < numPoints - 1; ++i) {
        glVertex2f(riverPoints[i].leftX - 12.0f, riverPoints[i].y);
        glVertex2f(riverPoints[i].leftX, riverPoints[i].y);
    }
    glEnd();

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i < numPoints - 1; ++i) {
        glVertex2f(riverPoints[i].rightX, riverPoints[i].y);
        glVertex2f(riverPoints[i].rightX + 12.0f, riverPoints[i].y);
    }
    glEnd();

    // 2. Flowing water surface
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i < numPoints; ++i) {
        setAmbColor(0.18f, 0.44f, 0.72f, ambientLight);
        glVertex2f(riverPoints[i].leftX, riverPoints[i].y);

        setAmbColor(0.25f, 0.62f, 0.84f, ambientLight);
        glVertex2f(riverPoints[i].rightX, riverPoints[i].y);
    }
    glEnd();

    // 3. Natural animated river ripples
    // The main river surface stays in place. Small curved wavelets drift
    // downstream and gently sway across the water. They are not arrow-shaped.
    using Clock = std::chrono::steady_clock;
    static const auto animationStart = Clock::now();

    const float elapsed = std::chrono::duration<float>(
        Clock::now() - animationStart
    ).count();

    struct FlowPoint {
        float x;
        float y;
        float halfWidth;
    };

    // River centerline, following the same bend as the water polygon.
    const FlowPoint flowPath[] = {
        {1090.0f, riverStartY,           50.0f},
        {1067.5f, riverStartY - 35.0f,   57.5f},
        {1037.5f, riverStartY - 75.0f,   67.5f},
        {1007.5f, riverStartY - 115.0f,  77.5f},
        { 980.0f, riverStartY - 150.0f,  90.0f},
        { 945.0f, riverStartY - 190.0f, 105.0f},
        { 945.0f, -8.0f,                105.0f}
    };

    const int pathCount = static_cast<int>(
        sizeof(flowPath) / sizeof(flowPath[0])
    );

    // Draw short, smooth curved highlights. Each highlight moves along
    // the river rather than sliding randomly from side to side.
    const int rippleCount = 22;
    glLineWidth(2.0f);

    for (int i = 0; i < rippleCount; ++i) {
        // Progress moves from the upper-right toward the lower-left/bottom.
        float progress = std::fmod(
            elapsed * 0.075f + static_cast<float>(i) / rippleCount,
            1.0f
        );

        float pathPosition = progress * (pathCount - 1);
        int segment = static_cast<int>(pathPosition);
        if (segment >= pathCount - 1) {
            segment = pathCount - 2;
        }

        float t = pathPosition - segment;
        const FlowPoint& a = flowPath[segment];
        const FlowPoint& b = flowPath[segment + 1];

        float centerX = a.x + (b.x - a.x) * t;
        float centerY = a.y + (b.y - a.y) * t;
        float halfWidth = a.halfWidth +
                          (b.halfWidth - a.halfWidth) * t;

        float dx = b.x - a.x;
        float dy = b.y - a.y;
        float pathLength = std::sqrt(dx * dx + dy * dy);
        if (pathLength < 0.001f) {
            continue;
        }

        // Normal points across the river; tangent points downstream.
        float normalX = -dy / pathLength;
        float normalY = dx / pathLength;
        float tangentX = dx / pathLength;
        float tangentY = dy / pathLength;

        // Spread ripples across the water, with a small natural sway.
        float side = -0.72f + 1.44f *
            (static_cast<float>((i * 7) % rippleCount) /
             static_cast<float>(rippleCount - 1));

        side += 0.035f * std::sin(elapsed * 1.4f + i * 1.7f);
        if (side < -0.82f) side = -0.82f;
        if (side >  0.82f) side =  0.82f;

        float rippleX = centerX + normalX * halfWidth * side;
        float rippleY = centerY + normalY * halfWidth * side;

        // Vary length and curvature slightly so the water does not look tiled.
        float rippleHalfLength = 5.0f + (i % 4) * 1.5f;
        float curveAmount = 2.0f + (i % 3) * 0.7f;
        float phase = elapsed * 2.0f + i * 1.3f;

        if (i % 4 == 0) {
            glColor4f(0.78f, 0.94f, 1.0f, 0.72f * ambientLight);
        } else {
            glColor4f(0.48f, 0.78f, 0.94f, 0.58f * ambientLight);
        }

        glBegin(GL_LINE_STRIP);
        for (int point = 0; point <= 10; ++point) {
            float u = (static_cast<float>(point) / 10.0f) * 2.0f - 1.0f;

            // A gentle curved wave, not a straight dash or arrow.
            float curve = std::sin(u * 3.14159f + phase) * curveAmount;

            float px = rippleX +
                       normalX * (u * rippleHalfLength) +
                       tangentX * curve;
            float py = rippleY +
                       normalY * (u * rippleHalfLength) +
                       tangentY * curve;

            glVertex2f(px, py);
        }
        glEnd();
    }

    // A few very soft, longer surface glimmers add depth without looking
    // like white arrows. Their positions also drift downstream.
    for (int i = 0; i < 7; ++i) {
        float progress = std::fmod(
            elapsed * 0.045f + i * 0.137f + 0.04f, 1.0f
        );

        float pathPosition = progress * (pathCount - 1);
        int segment = static_cast<int>(pathPosition);
        if (segment >= pathCount - 1) segment = pathCount - 2;
        float t = pathPosition - segment;

        const FlowPoint& a = flowPath[segment];
        const FlowPoint& b = flowPath[segment + 1];

        float cx = a.x + (b.x - a.x) * t;
        float cy = a.y + (b.y - a.y) * t;
        float dx = b.x - a.x;
        float dy = b.y - a.y;
        float len = std::sqrt(dx * dx + dy * dy);
        if (len < 0.001f) continue;

        float nx = -dy / len;
        float ny = dx / len;
        float side = std::sin(elapsed * 0.7f + i * 2.0f) * 0.45f;
        cx += nx * (a.halfWidth + (b.halfWidth - a.halfWidth) * t) * side;
        cy += ny * (a.halfWidth + (b.halfWidth - a.halfWidth) * t) * side;

        glColor4f(0.68f, 0.88f, 0.98f, 0.24f * ambientLight);
        glLineWidth(1.2f);
        glBegin(GL_LINE_STRIP);
            for (int point = 0; point <= 8; ++point) {
                float u = static_cast<float>(point) / 8.0f - 0.5f;
                float wave = std::sin(u * 6.28318f + elapsed + i) * 1.5f;
                glVertex2f(
                    cx + nx * u * 22.0f + dx / len * wave,
                    cy + ny * u * 22.0f + dy / len * wave
                );
            }
        glEnd();
    }

    // Restore normal line width for the rest of the scene.
    glLineWidth(1.0f);
}

void TerrainLayer::drawBridge(int screenWidth, int screenHeight, float ambientLight) {
    (void)screenWidth;
    float h = static_cast<float>(screenHeight);
    float bridgeY = h * 0.17f;

    float bridgeLeftX = 890.0f;
    float bridgeRightX = 1110.0f;
    float bridgeWidth = bridgeRightX - bridgeLeftX;
    float bridgeHeight = 22.0f;

    float pillarWidth = 12.0f;
    float pillarBottomY = bridgeY - 35.0f;

    // 1. Support pillars
    float p1X = bridgeLeftX + bridgeWidth * 0.28f;
    setAmbColor(0.28f, 0.18f, 0.10f, ambientLight);
    glBegin(GL_QUADS);
        glVertex2f(p1X, bridgeY);
        glVertex2f(p1X + pillarWidth, bridgeY);
        glVertex2f(p1X + pillarWidth, pillarBottomY);
        glVertex2f(p1X, pillarBottomY);
    glEnd();

    float p2X = bridgeLeftX + bridgeWidth * 0.72f;
    glBegin(GL_QUADS);
        glVertex2f(p2X, bridgeY);
        glVertex2f(p2X + pillarWidth, bridgeY);
        glVertex2f(p2X + pillarWidth, pillarBottomY);
        glVertex2f(p2X, pillarBottomY);
    glEnd();

    // Pillar shadow line
    glColor4f(0.10f, 0.25f, 0.40f, 0.60f * ambientLight);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(p1X - 6.0f, pillarBottomY); glVertex2f(p1X + pillarWidth + 6.0f, pillarBottomY);
        glVertex2f(p2X - 6.0f, pillarBottomY); glVertex2f(p2X + pillarWidth + 6.0f, pillarBottomY);
    glEnd();

    // 2. Arched bridge deck
    glBegin(GL_POLYGON);
        setAmbColor(0.55f, 0.38f, 0.22f, ambientLight);
        glVertex2f(bridgeLeftX, bridgeY - 4.0f);
        glVertex2f(bridgeLeftX + bridgeWidth * 0.5f, bridgeY + 6.0f);
        glVertex2f(bridgeRightX, bridgeY - 4.0f);
        glVertex2f(bridgeRightX, bridgeY + bridgeHeight - 4.0f);
        glVertex2f(bridgeLeftX + bridgeWidth * 0.5f, bridgeY + bridgeHeight + 6.0f);
        glVertex2f(bridgeLeftX, bridgeY + bridgeHeight - 4.0f);
    glEnd();

    // 3. Wooden bridge planks
    setAmbColor(0.38f, 0.26f, 0.14f, ambientLight);
    glLineWidth(1.8f);
    int numPlanks = 16;
    for (int i = 0; i <= numPlanks; ++i) {
        float t = static_cast<float>(i) / numPlanks;
        float px = bridgeLeftX + t * bridgeWidth;
        float archOffset = 10.0f * std::sin(t * 3.14159f);
        float pyBottom = (bridgeY - 4.0f) + archOffset;
        float pyTop = pyBottom + bridgeHeight;

        glBegin(GL_LINES);
            glVertex2f(px, pyBottom);
            glVertex2f(px, pyTop);
        glEnd();
    }

    // 4. Wooden railings
    float railTopOffset = bridgeHeight + 18.0f;
    setAmbColor(0.42f, 0.28f, 0.15f, ambientLight);
    glLineWidth(2.5f);

    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 20; ++i) {
        float t = static_cast<float>(i) / 20.0f;
        float rx = bridgeLeftX + t * bridgeWidth;
        float ry = (bridgeY + railTopOffset) + 10.0f * std::sin(t * 3.14159f);
        glVertex2f(rx, ry);
    }
    glEnd();

    // Railing posts
    int numPosts = 7;
    for (int i = 0; i < numPosts; ++i) {
        float t = static_cast<float>(i) / (numPosts - 1);
        float postX = bridgeLeftX + t * bridgeWidth;
        float archOffset = 10.0f * std::sin(t * 3.14159f);
        float postBottomY = (bridgeY + bridgeHeight) + archOffset;
        float postTopY = (bridgeY + railTopOffset) + archOffset;

        glBegin(GL_LINES);
            glVertex2f(postX, postBottomY);
            glVertex2f(postX, postTopY);
        glEnd();
    }
}

void TerrainLayer::renderLandscape(int screenWidth, int screenHeight, float ambientLight, Color3f skyTop, Color3f skyHorizon) {
    // 1. Dynamic sky gradient
    drawSky(screenWidth, screenHeight, skyTop, skyHorizon);

    // 2. Mountains, hills, fields, road, river, and bridge modulated by ambient illumination
    drawDistantMountains(screenWidth, screenHeight, ambientLight);
    drawFoothills(screenWidth, screenHeight, ambientLight);
    drawAgriculturalFields(screenWidth, screenHeight, ambientLight);
    drawVillageGround(screenWidth, screenHeight, ambientLight);
    drawDirtRoad(screenWidth, screenHeight, ambientLight);
    drawRiver(screenWidth, screenHeight, ambientLight);
    drawBridge(screenWidth, screenHeight, ambientLight);
}
