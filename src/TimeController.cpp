#include "TimeController.h"
#include <GL/freeglut.h>
#include <cmath>
#include <algorithm>

namespace {
const float PI = 3.14159265358979323846f;

// Pre-defined color keyframes for the diurnal sky cycle
// 1. Morning Dawn (t = 0.00)
const Color3f SKY_TOP_DAWN       = { 0.26f, 0.36f, 0.65f }; // Soft twilight lavender
const Color3f SKY_HORIZON_DAWN   = { 0.96f, 0.58f, 0.38f }; // Warm golden peach sunrise

// 2. Afternoon Midday (t = 0.35)
const Color3f SKY_TOP_DAY        = { 0.14f, 0.44f, 0.88f }; // Deep azure
const Color3f SKY_HORIZON_DAY    = { 0.68f, 0.85f, 0.98f }; // Crisp daylight cyan

// 3. Evening Sunset (t = 0.60)
const Color3f SKY_TOP_SUNSET     = { 0.35f, 0.18f, 0.48f }; // Twilight purple-crimson
const Color3f SKY_HORIZON_SUNSET = { 0.98f, 0.42f, 0.16f }; // Fiery orange & coral dusk

// 4. Night Midnight (t = 0.85)
const Color3f SKY_TOP_NIGHT      = { 0.04f, 0.06f, 0.16f }; // Deep midnight indigo
const Color3f SKY_HORIZON_NIGHT  = { 0.10f, 0.14f, 0.28f }; // Dark royal navy horizon
}

TimeController::TimeController()
    : m_timeOfDay(0.08f),       // Start at pleasant early morning
      m_cycleDuration(60.0f),   // 1 full day/night cycle = 60 seconds
      m_isPaused(false),
      m_sunBeamAngle(0.0f) {
}

void TimeController::update(float deltaSeconds) {
    if (m_isPaused || deltaSeconds <= 0.0f) return;

    // Advance normalized time
    m_timeOfDay += deltaSeconds / m_cycleDuration;
    if (m_timeOfDay >= 1.0f) {
        m_timeOfDay -= std::floor(m_timeOfDay); // Wrap cleanly around 1.0
    }

    // Gentle sunbeam rotation
    m_sunBeamAngle += deltaSeconds * 15.0f;
    if (m_sunBeamAngle >= 360.0f) {
        m_sunBeamAngle -= 360.0f;
    }
}

void TimeController::setTimeOfDay(float time) {
    m_timeOfDay = std::fmod(time, 1.0f);
    if (m_timeOfDay < 0.0f) m_timeOfDay += 1.0f;
}

TimePhase TimeController::getCurrentPhase() const {
    if (m_timeOfDay >= 0.0f && m_timeOfDay < 0.25f) {
        return TimePhase::Morning;
    } else if (m_timeOfDay >= 0.25f && m_timeOfDay < 0.50f) {
        return TimePhase::Afternoon;
    } else if (m_timeOfDay >= 0.50f && m_timeOfDay < 0.75f) {
        return TimePhase::Evening;
    } else {
        return TimePhase::Night;
    }
}

std::string TimeController::getCurrentPhaseName() const {
    switch (getCurrentPhase()) {
        case TimePhase::Morning:   return "Morning (Dawn -> Daylight)";
        case TimePhase::Afternoon: return "Afternoon (Bright Sun)";
        case TimePhase::Evening:   return "Evening (Sunset / Dusk)";
        case TimePhase::Night:     return "Night (Midnight Indigo)";
    }
    return "Day";
}

Color3f TimeController::lerp(const Color3f& c1, const Color3f& c2, float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return Color3f(
        c1.r + (c2.r - c1.r) * t,
        c1.g + (c2.g - c1.g) * t,
        c1.b + (c2.b - c1.b) * t
    );
}

float TimeController::smoothstep(float edge0, float edge1, float x) {
    float t = std::clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

Color3f TimeController::getSkyTopColor() const {
    float t = m_timeOfDay;

    // Phase 1: Dawn (0.00) -> Midday Day (0.35)
    if (t < 0.35f) {
        float factor = smoothstep(0.0f, 0.35f, t);
        return lerp(SKY_TOP_DAWN, SKY_TOP_DAY, factor);
    }
    // Phase 2: Midday Day (0.35) -> Sunset (0.60)
    else if (t < 0.60f) {
        float factor = smoothstep(0.35f, 0.60f, t);
        return lerp(SKY_TOP_DAY, SKY_TOP_SUNSET, factor);
    }
    // Phase 3: Sunset (0.60) -> Night (0.85)
    else if (t < 0.85f) {
        float factor = smoothstep(0.60f, 0.85f, t);
        return lerp(SKY_TOP_SUNSET, SKY_TOP_NIGHT, factor);
    }
    // Phase 4: Night (0.85) -> Dawn (1.00 / 0.00)
    else {
        float factor = smoothstep(0.85f, 1.00f, t);
        return lerp(SKY_TOP_NIGHT, SKY_TOP_DAWN, factor);
    }
}

Color3f TimeController::getSkyHorizonColor() const {
    float t = m_timeOfDay;

    if (t < 0.35f) {
        float factor = smoothstep(0.0f, 0.35f, t);
        return lerp(SKY_HORIZON_DAWN, SKY_HORIZON_DAY, factor);
    } else if (t < 0.60f) {
        float factor = smoothstep(0.35f, 0.60f, t);
        return lerp(SKY_HORIZON_DAY, SKY_HORIZON_SUNSET, factor);
    } else if (t < 0.85f) {
        float factor = smoothstep(0.60f, 0.85f, t);
        return lerp(SKY_HORIZON_SUNSET, SKY_HORIZON_NIGHT, factor);
    } else {
        float factor = smoothstep(0.85f, 1.00f, t);
        return lerp(SKY_HORIZON_NIGHT, SKY_HORIZON_DAWN, factor);
    }
}

float TimeController::getAmbientLightFactor() const {
    float t = m_timeOfDay;

    // Day time (0.20 to 0.45): Full 100% brightness
    if (t >= 0.20f && t <= 0.45f) {
        return 1.0f;
    }
    // Evening / Sunset transition (0.45 to 0.75): 1.0 -> 0.38
    else if (t > 0.45f && t < 0.75f) {
        float factor = smoothstep(0.45f, 0.75f, t);
        return 1.0f - (factor * 0.62f); // Lowers to 0.38f
    }
    // Deep Night (0.75 to 0.92): Soft, clear nocturnal visibility
    else if (t >= 0.75f && t <= 0.92f) {
        return 0.38f;
    }
    // Dawn sunrise transition (0.92 to 0.20 wrapped): 0.38 -> 1.0
    else {
        float progress = (t > 0.92f) ? (t - 0.92f) : (t + 0.08f);
        float factor = smoothstep(0.0f, 0.28f, progress);
        return 0.38f + (factor * 0.62f);
    }
}

bool TimeController::isSunVisible() const {
    // Sun is visible in the sky between t = 0.00 and t = 0.54
    return (m_timeOfDay >= 0.0f && m_timeOfDay <= 0.54f);
}

Point2f TimeController::getSunPosition(int screenWidth, int screenHeight) const {
    if (!isSunVisible()) {
        return Point2f(-100.0f, -100.0f);
    }

    float w = static_cast<float>(screenWidth);
    float h = static_cast<float>(screenHeight);

    // Parametric daytime progress u in [0.0, 1.0]
    float u = m_timeOfDay / 0.54f;

    // Horizontal travel: from East (left X = 90) to West (right X = w - 100)
    float startX = 90.0f;
    float endX = w - 100.0f;
    float posX = startX + u * (endX - startX);

    // Vertical parabolic arc: rises from horizon, peaks at midday, sets at horizon
    float horizonY = h * 0.36f; // Just above mountain base
    float maxArcHeight = h * 0.48f; // Peaks around Y = 600
    float posY = horizonY + maxArcHeight * std::sin(PI * u);

    return Point2f(posX, posY);
}

Color3f TimeController::getSunColor() const {
    float u = std::clamp(m_timeOfDay / 0.54f, 0.0f, 1.0f);

    // Morning golden yellow-orange -> Midday brilliant white-yellow -> Sunset fiery orange
    if (u < 0.45f) {
        float f = u / 0.45f;
        return lerp({ 1.0f, 0.62f, 0.18f }, { 1.0f, 0.96f, 0.75f }, f);
    } else {
        float f = (u - 0.45f) / 0.55f;
        return lerp({ 1.0f, 0.96f, 0.75f }, { 0.98f, 0.42f, 0.12f }, f);
    }
}

Color4f TimeController::getSunCoronaColor() const {
    Color3f core = getSunColor();
    float u = std::clamp(m_timeOfDay / 0.54f, 0.0f, 1.0f);
    // Corona fades out smoothly right as the sun touches the horizon
    float alpha = std::sin(PI * u) * 0.45f;
    return Color4f(core.r, core.g, core.b, alpha);
}

void TimeController::drawSun(int screenWidth, int screenHeight) const {
    if (!isSunVisible()) return;

    Point2f pos = getSunPosition(screenWidth, screenHeight);
    Color3f sunColor = getSunColor();
    Color4f coronaColor = getSunCoronaColor();

    float coreRadius = 24.0f;
    float coronaRadius = 55.0f;
    int segments = 32;

    // 1. Soft glowing outer corona disk (translucent alpha blending)
    glBegin(GL_TRIANGLE_FAN);
        glColor4f(coronaColor.r, coronaColor.g, coronaColor.b, coronaColor.a);
        glVertex2f(pos.x, pos.y);
        glColor4f(coronaColor.r, coronaColor.g, coronaColor.b, 0.0f);
        for (int i = 0; i <= segments; ++i) {
            float angle = 2.0f * PI * static_cast<float>(i) / segments;
            glVertex2f(pos.x + coronaRadius * std::cos(angle),
                       pos.y + coronaRadius * std::sin(angle));
        }
    glEnd();

    // 2. Radiating sunbeams
    glColor4f(sunColor.r, sunColor.g, sunColor.b, coronaColor.a * 0.85f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    int numRays = 12;
    for (int i = 0; i < numRays; ++i) {
        float angle = (m_sunBeamAngle + (i * 360.0f / numRays)) * (PI / 180.0f);
        float innerR = coreRadius + 4.0f;
        float outerR = coronaRadius + 14.0f;
        glVertex2f(pos.x + innerR * std::cos(angle), pos.y + innerR * std::sin(angle));
        glVertex2f(pos.x + outerR * std::cos(angle), pos.y + outerR * std::sin(angle));
    }
    glEnd();

    // 3. Brilliant central sun disk
    glBegin(GL_TRIANGLE_FAN);
        glColor3f(1.0f, 1.0f, 0.95f); // White hot core center
        glVertex2f(pos.x, pos.y);
        glColor3f(sunColor.r, sunColor.g, sunColor.b); // Golden-yellow rim
        for (int i = 0; i <= segments; ++i) {
            float angle = 2.0f * PI * static_cast<float>(i) / segments;
            glVertex2f(pos.x + coreRadius * std::cos(angle),
                       pos.y + coreRadius * std::sin(angle));
        }
    glEnd();
}
void TimeController::drawMoon(int screenWidth, int screenHeight) const {
    // Moon appears during evening and night
    if (m_timeOfDay < 0.58f) return;

    float progress = (m_timeOfDay - 0.58f) / 0.42f;
    progress = std::clamp(progress, 0.0f, 1.0f);

    float w = static_cast<float>(screenWidth);
    float h = static_cast<float>(screenHeight);

    // Moon travels across the night sky
    float x = 90.0f + progress * (w - 180.0f);
    float y = h * 0.36f + h * 0.38f * std::sin(PI * progress);

    float radius = 23.0f;
    int segments = 48;

    // Soft moon glow
    glBegin(GL_TRIANGLE_FAN);
        glColor4f(0.75f, 0.82f, 1.0f, 0.22f);
        glVertex2f(x, y);

        glColor4f(0.75f, 0.82f, 1.0f, 0.0f);

        for (int i = 0; i <= segments; i++) {
            float angle = 2.0f * PI * i / segments;

            glVertex2f(
                x + 48.0f * std::cos(angle),
                y + 48.0f * std::sin(angle)
            );
        }
    glEnd();

    // Bright moon disk
    glBegin(GL_TRIANGLE_FAN);
        glColor3f(1.0f, 0.98f, 0.84f);
        glVertex2f(x, y);

        for (int i = 0; i <= segments; i++) {
            float angle = 2.0f * PI * i / segments;

            glVertex2f(
                x + radius * std::cos(angle),
                y + radius * std::sin(angle)
            );
        }
    glEnd();

    // Dark overlay creates a crescent shape
    glColor3f(0.06f, 0.08f, 0.19f);

    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x + 11.0f, y + 5.0f);

        for (int i = 0; i <= segments; i++) {
            float angle = 2.0f * PI * i / segments;

            glVertex2f(
                x + 11.0f + radius * std::cos(angle),
                y + 5.0f + radius * std::sin(angle)
            );
        }
    glEnd();
}

void TimeController::drawStars(int screenWidth, int screenHeight) const {

    // Stars appear during evening and night
    if (m_timeOfDay < 0.62f) return;

    // Gradually increase star brightness
    float fade = std::clamp((m_timeOfDay - 0.62f) / 0.12f, 0.0f, 1.0f);

    // Fixed star positions (normalized screen coordinates)
    static const float stars[][2] = {
        {0.08f, 0.85f}, {0.16f, 0.72f}, {0.23f, 0.91f},
        {0.31f, 0.80f}, {0.39f, 0.94f}, {0.46f, 0.76f},
        {0.53f, 0.88f}, {0.61f, 0.70f}, {0.68f, 0.92f},
        {0.76f, 0.82f}, {0.84f, 0.73f}, {0.92f, 0.90f},
        {0.12f, 0.62f}, {0.28f, 0.67f}, {0.43f, 0.63f},
        {0.58f, 0.65f}, {0.73f, 0.61f}, {0.89f, 0.66f},
        {0.19f, 0.96f}, {0.49f, 0.97f}, {0.81f, 0.96f}
    };

    int starCount = sizeof(stars) / sizeof(stars[0]);

    glBegin(GL_POINTS);

    for (int i = 0; i < starCount; i++) {

        // Each star twinkles at a slightly different speed
        float twinkle = 0.65f + 0.35f *
            std::sin(m_timeOfDay * 200.0f + i * 2.5f);

        float brightness = fade * twinkle;

        glColor3f(
            brightness,
            brightness,
            brightness
        );

        float x = stars[i][0] * screenWidth;
        float y = stars[i][1] * screenHeight;

        glVertex2f(x, y);
    }

    glEnd();

    glPointSize(1.0f);
}

void TimeController::drawClouds(int screenWidth, int screenHeight) const {

    // Clouds gradually disappear during evening
    if (m_timeOfDay > 0.68f) return;

    float fade = 1.0f;

    if (m_timeOfDay > 0.58f) {
        fade = 1.0f - (m_timeOfDay - 0.58f) / 0.10f;
    }

    float w = static_cast<float>(screenWidth);
    float h = static_cast<float>(screenHeight);

    // Slow horizontal cloud movement
    float offset = std::fmod(m_timeOfDay * w * 1.5f, w + 200.0f);

    // Draw one circular cloud puff
    auto drawPuff = [](float x, float y, float radius) {
        const int segments = 24;

        glBegin(GL_TRIANGLE_FAN);
            glVertex2f(x, y);

            for (int i = 0; i <= segments; i++) {
                float angle = 2.0f * PI * i / segments;

                glVertex2f(
                    x + radius * std::cos(angle),
                    y + radius * std::sin(angle)
                );
            }
        glEnd();
    };

    // Draw three cloud groups
    const float cloudPositions[] = { 0.15f, 0.50f, 0.82f };

    for (int i = 0; i < 3; i++) {

        float baseX = cloudPositions[i] * w - offset;

        // Wrap clouds around the screen
        baseX = std::fmod(baseX + w + 200.0f, w + 200.0f) - 100.0f;

        float baseY = h * (0.72f - i * 0.07f);

        glColor3f(
            0.95f * fade,
            0.97f * fade,
            1.0f * fade
        );

        // Build a fluffy cloud from overlapping circles
        drawPuff(baseX, baseY, 20.0f);
        drawPuff(baseX + 22.0f, baseY + 9.0f, 25.0f);
        drawPuff(baseX + 48.0f, baseY + 3.0f, 21.0f);
        drawPuff(baseX + 70.0f, baseY, 17.0f);
    }
}

void TimeController::drawBirds(int screenWidth, int screenHeight) const {

    // Birds appear during daytime
    if (m_timeOfDay < 0.05f || m_timeOfDay > 0.58f)
        return;

    float w = static_cast<float>(screenWidth);
    float h = static_cast<float>(screenHeight);

    // Dark bird silhouettes
    glColor3f(0.18f, 0.20f, 0.24f);

    glLineWidth(2.0f);

    // Create a small group of flying birds
    for (int i = 0; i < 5; i++) {

        // Each bird has a different position
        float progress = m_timeOfDay * 0.8f + i * 0.22f;

        // Move birds horizontally and wrap around the screen
        float x = std::fmod(progress, 1.2f) * w - 0.1f * w;

        // Different flying heights
        float y = h * (0.70f - i * 0.035f);

        // Bird size
        float size = 9.0f + (i % 3) * 2.0f;

        // Animate wings
        float flap = std::sin(m_timeOfDay * 100.0f + i * 2.0f);

        float wingHeight = flap * 5.0f;

        // Draw bird using two wings
        glBegin(GL_LINE_STRIP);

            glVertex2f(x - size, y + wingHeight);
            glVertex2f(x, y);
            glVertex2f(x + size, y + wingHeight);

        glEnd();
    }

    // Restore normal line width
    glLineWidth(1.0f);
}