#ifndef TIME_CONTROLLER_H
#define TIME_CONTROLLER_H

#include "Types.h"
#include <string>

enum class TimePhase {
    Morning,
    Afternoon,
    Evening,
    Night
};

class TimeController {
public:
    TimeController();

    // Advances the simulation time
    void update(float deltaSeconds);

    // Normalized time in cycle [0.0f, 1.0f)
    float getTimeOfDay() const { return m_timeOfDay; }
    void setTimeOfDay(float time);

    // Current phase information
    TimePhase getCurrentPhase() const;
    std::string getCurrentPhaseName() const;

    // Interpolated sky gradient colors
    Color3f getSkyTopColor() const;
    Color3f getSkyHorizonColor() const;

    // Ambient light scaling factor for environment [0.35f, 1.0f]
    float getAmbientLightFactor() const;

    // Sun celestial properties
    bool isSunVisible() const;
    Point2f getSunPosition(int screenWidth, int screenHeight) const;
    Color3f getSunColor() const;
    Color4f getSunCoronaColor() const;

    // Render the sun and its radiant corona
    void drawSun(int screenWidth, int screenHeight) const;
    // Render moon
    void drawMoon(int screenWidth, int screenHeight) const;
    void drawStars(int screenWidth, int screenHeight) const;
    void drawClouds(int screenWidth, int screenHeight) const;
    void drawBirds(int screenWidth, int screenHeight) const;
    // Animation & Cycle settings
    void setCycleDuration(float seconds) { m_cycleDuration = seconds; }
    float getCycleDuration() const { return m_cycleDuration; }
    void togglePause() { m_isPaused = !m_isPaused; }
    bool isPaused() const { return m_isPaused; }

private:
    float m_timeOfDay;       // Normalized simulation time in [0.0f, 1.0f)
    float m_cycleDuration;   // Time in real seconds for a full 24h cycle
    bool m_isPaused;         // Pause / Play state
    float m_sunBeamAngle;    // Subtle rotation for sun rays

    // Math and color interpolation helpers
    static Color3f lerp(const Color3f& c1, const Color3f& c2, float t);
    static float smoothstep(float edge0, float edge1, float x);
};

#endif // TIME_CONTROLLER_H
