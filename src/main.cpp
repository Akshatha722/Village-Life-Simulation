#include <GL/freeglut.h>
#include "TerrainLayer.h"
#include "VillageLayer.h"
#include "TimeController.h"
#include <iostream>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>

// Window configuration
const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const char* WINDOW_TITLE = "Village Life - Day and Night Simulation";

// Projection parameters
int g_viewportWidth = WINDOW_WIDTH;
int g_viewportHeight = WINDOW_HEIGHT;

// Simulation Time & Lighting Controller
TimeController g_timeController;

// Delta time tracking
auto g_lastFrameTime = std::chrono::steady_clock::now();

void renderBitmapString(float x, float y, void *font, const std::string &str) {
    glRasterPos2f(x, y);
    for (char c : str) {
        glutBitmapCharacter(font, c);
    }
}

void initOpenGL() {
    // Enable 2D smooth shading and alpha blending for realistic lighting transitions
    glShadeModel(GL_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glClearColor(0.04f, 0.06f, 0.16f, 1.0f);
    std::cout << "[OpenGL] Context initialized successfully." << std::endl;
    std::cout << "[OpenGL] Vendor: " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "[OpenGL] Renderer: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "[OpenGL] Version: " << glGetString(GL_VERSION) << std::endl;
}

std::string formatSimulationClock(float timeOfDay) {
    // Maps [0.0, 1.0) to a 24-hour clock starting at 06:00 AM (Sunrise)
    float totalHours = timeOfDay * 24.0f + 6.0f;
    if (totalHours >= 24.0f) totalHours -= 24.0f;

    int hours = static_cast<int>(totalHours);
    int minutes = static_cast<int>((totalHours - hours) * 60.0f);

    std::ostringstream ss;
    ss << std::setfill('0') << std::setw(2) << hours << ":"
       << std::setfill('0') << std::setw(2) << minutes;

    if (hours >= 12) {
        ss << " PM";
    } else {
        ss << " AM";
    }
    return ss.str();
}

void drawHUDOverlay() {
    float padX = 18.0f;
    float padY = static_cast<float>(g_viewportHeight) - 95.0f;
    float boxW = 540.0f;
    float boxH = 78.0f;

    // Translucent glassmorphism status pill
    glColor4f(0.04f, 0.08f, 0.16f, 0.72f);
    glBegin(GL_QUADS);
        glVertex2f(padX, padY);
        glVertex2f(padX + boxW, padY);
        glVertex2f(padX + boxW, padY + boxH);
        glVertex2f(padX, padY + boxH);
    glEnd();

    // Border line with ambient glow
    glColor4f(0.85f, 0.92f, 1.0f, 0.35f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(padX, padY);
        glVertex2f(padX + boxW, padY);
        glVertex2f(padX + boxW, padY + boxH);
        glVertex2f(padX, padY + boxH);
    glEnd();

    // 1. Title & Virtual Clock
    std::string clockStr = formatSimulationClock(g_timeController.getTimeOfDay());
    glColor3f(1.0f, 1.0f, 1.0f);
    renderBitmapString(padX + 15.0f, padY + 52.0f, GLUT_BITMAP_HELVETICA_18,
                       "Village Life: Day & Night Simulation");

    glColor3f(1.0f, 0.85f, 0.30f);
    renderBitmapString(padX + 410.0f, padY + 52.0f, GLUT_BITMAP_HELVETICA_18,
                       clockStr);

    // 2. Current Phase Indicator
    std::string phaseStr = "Phase: " + g_timeController.getCurrentPhaseName();
    if (g_timeController.isPaused()) {
        phaseStr += "  [PAUSED]";
    }
    glColor3f(0.45f, 0.90f, 0.55f);
    renderBitmapString(padX + 15.0f, padY + 30.0f, GLUT_BITMAP_HELVETICA_12,
                       phaseStr);

    // 3. Interactive Keyboard Controls
    glColor3f(0.80f, 0.82f, 0.88f);
    renderBitmapString(padX + 15.0f, padY + 12.0f, GLUT_BITMAP_HELVETICA_12,
                       "[Space] Pause/Play  |  [+] / [-] Speed  |  [R] Reset  |  [ESC] Exit");
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Query smooth dynamic lighting and sky values for current simulation time
    Color3f skyTop = g_timeController.getSkyTopColor();
    Color3f skyHorizon = g_timeController.getSkyHorizonColor();
    float ambientLight = g_timeController.getAmbientLightFactor();

    // 1. Draw smooth dynamic sky gradient
    TerrainLayer::drawSky(g_viewportWidth, g_viewportHeight, skyTop, skyHorizon);

    // 2. Draw realistic sun along parabolic celestial arc
    // Placed before mountains so sun naturally sets behind mountains
    g_timeController.drawSun(g_viewportWidth, g_viewportHeight);
    g_timeController.drawMoon(g_viewportWidth, g_viewportHeight);
    g_timeController.drawStars(g_viewportWidth, g_viewportHeight);
    g_timeController.drawClouds(g_viewportWidth, g_viewportHeight);
    g_timeController.drawBirds(g_viewportWidth, g_viewportHeight);
    // 3. Draw mountains and landscape layers modulated by ambient daylight/night light
    TerrainLayer::drawDistantMountains(g_viewportWidth, g_viewportHeight, ambientLight);
    TerrainLayer::drawFoothills(g_viewportWidth, g_viewportHeight, ambientLight);
    TerrainLayer::drawAgriculturalFields(g_viewportWidth, g_viewportHeight, ambientLight);
    TerrainLayer::drawVillageGround(g_viewportWidth, g_viewportHeight, ambientLight);
    TerrainLayer::drawDirtRoad(g_viewportWidth, g_viewportHeight, ambientLight);
    TerrainLayer::drawRiver(g_viewportWidth, g_viewportHeight, ambientLight);
    TerrainLayer::drawBridge(g_viewportWidth, g_viewportHeight, ambientLight);

    // 4. Draw village houses, banyan, neem, coconut palms, fences, and flowerbeds
    VillageLayer::renderVillage(g_viewportWidth, g_viewportHeight, ambientLight);

    // 5. Draw interactive HUD overlay
    drawHUDOverlay();

    glutSwapBuffers();
}

void reshape(int width, int height) {
    g_viewportWidth = (width > 0) ? width : 1;
    g_viewportHeight = (height > 0) ? height : 1;

    glViewport(0, 0, g_viewportWidth, g_viewportHeight);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // 2D Orthographic coordinate system: (0,0) at bottom-left to (width, height) at top-right
    gluOrtho2D(0.0, (GLdouble)g_viewportWidth, 0.0, (GLdouble)g_viewportHeight);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void keyboard(unsigned char key, int x, int y) {
    (void)x;
    (void)y;
    if (key == 27) { // ESC key
        std::cout << "[System] ESC pressed. Exiting application." << std::endl;
        glutLeaveMainLoop();
    } else if (key == ' ' || key == 'p' || key == 'P') {
        g_timeController.togglePause();
        std::cout << "[Simulation] " << (g_timeController.isPaused() ? "Paused" : "Resumed") << std::endl;
    } else if (key == '+' || key == '=') {
        float currentDur = g_timeController.getCycleDuration();
        if (currentDur > 10.0f) {
            g_timeController.setCycleDuration(currentDur - 10.0f); // Faster cycle
            std::cout << "[Simulation] Speed increased. Cycle duration: " << g_timeController.getCycleDuration() << "s" << std::endl;
        }
    } else if (key == '-' || key == '_') {
        float currentDur = g_timeController.getCycleDuration();
        g_timeController.setCycleDuration(currentDur + 10.0f); // Slower cycle
        std::cout << "[Simulation] Speed decreased. Cycle duration: " << g_timeController.getCycleDuration() << "s" << std::endl;
    } else if (key == 'r' || key == 'R') {
        g_timeController.setTimeOfDay(0.0f); // Reset to Morning sunrise
        std::cout << "[Simulation] Time reset to Morning (06:00 AM)." << std::endl;
    }
}

void timer(int value) {
    // Calculate high-resolution delta time in seconds
    auto currentFrameTime = std::chrono::steady_clock::now();
    std::chrono::duration<float> elapsed = currentFrameTime - g_lastFrameTime;
    g_lastFrameTime = currentFrameTime;

    float deltaSeconds = elapsed.count();
    // Clamp to prevent huge jumps if window was minimized
    if (deltaSeconds > 0.1f) deltaSeconds = 0.016f;

    // Advance simulation time and sun trajectory
    g_timeController.update(deltaSeconds);

    glutPostRedisplay();
    glutTimerFunc(16, timer, value); // ~60 FPS update cycle
}

int main(int argc, char** argv) {
    std::cout << "==========================================================" << std::endl;
    std::cout << "  Village Life: A Day and Night Simulation (OpenGL / C++)" << std::endl;
    std::cout << "  Phase 3 - Feature 1: Day and Night Animation & Sun Arc" << std::endl;
    std::cout << "==========================================================" << std::endl;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(-1, -1);
    glutCreateWindow(WINDOW_TITLE);

    initOpenGL();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    g_lastFrameTime = std::chrono::steady_clock::now();
    glutTimerFunc(16, timer, 0);

    std::cout << "[System] Starting main graphics loop with day/night simulation..." << std::endl;
    glutMainLoop();

    return 0;
}
