#ifdef _WIN32

#include "GL/freeglut.h"
#include <windows.h>
#include <windowsx.h>
#include <vector>
#include <string>
#include <chrono>
#include <map>
#include <algorithm>
#include <iostream>

namespace {

HWND        g_hWnd = NULL;
HDC         g_hDC = NULL;
HGLRC       g_hRC = NULL;
bool        g_running = false;
bool        g_redisplay = true;
int         g_windowWidth = 1280;
int         g_windowHeight = 720;
int         g_windowPosX = -1;
int         g_windowPosY = -1;
unsigned int g_displayMode = GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH;
std::string g_windowTitle = "Village Life - Day and Night Simulation";

// Callbacks
void (*g_displayFunc)(void) = nullptr;
void (*g_reshapeFunc)(int, int) = nullptr;
void (*g_keyboardFunc)(unsigned char, int, int) = nullptr;
void (*g_specialFunc)(int, int, int) = nullptr;
void (*g_mouseFunc)(int, int, int, int) = nullptr;
void (*g_motionFunc)(int, int) = nullptr;
void (*g_passiveMotionFunc)(int, int) = nullptr;
void (*g_idleFunc)(void) = nullptr;
void (*g_closeFunc)(void) = nullptr;

// Timer structure
struct TimerEntry {
    std::chrono::steady_clock::time_point triggerTime;
    void (*callback)(int);
    int value;
};
std::vector<TimerEntry> g_timers;

// Menus
struct MenuItem {
    std::string text;
    int value;
    int subMenuId;
};
struct MenuData {
    int id;
    void (*callback)(int);
    std::vector<MenuItem> items;
    HMENU hMenu;
};
std::map<int, MenuData> g_menus;
int g_currentMenu = -1;
int g_nextMenuId = 1;
int g_attachedMenuButton = -1;

// Fonts
GLuint g_fontBaseList = 0;
bool g_fontsCreated = false;

LARGE_INTEGER g_perfFrequency;
LARGE_INTEGER g_perfStart;

void initPerformanceTimer() {
    QueryPerformanceFrequency(&g_perfFrequency);
    QueryPerformanceCounter(&g_perfStart);
}

void setupFonts(HDC hdc) {
    if (g_fontsCreated) return;
    g_fontBaseList = glGenLists(128);
    HFONT hFont = CreateFontA(-14, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                             ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                             ANTIALIASED_QUALITY, FF_DONTCARE | DEFAULT_PITCH, "Segoe UI");
    HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);
    // Use printable ASCII characters (32 to 127) to avoid driver stalls on non-printable glyphs
    wglUseFontBitmapsA(hdc, 32, 96, g_fontBaseList + 32);
    SelectObject(hdc, hOldFont);
    DeleteObject(hFont);
    g_fontsCreated = true;
}

HMENU buildWin32Menu(int menuId) {
    if (g_menus.find(menuId) == g_menus.end()) return NULL;
    HMENU hMenu = CreatePopupMenu();
    for (size_t i = 0; i < g_menus[menuId].items.size(); ++i) {
        const auto &item = g_menus[menuId].items[i];
        if (item.subMenuId >= 0) {
            HMENU hSub = buildWin32Menu(item.subMenuId);
            AppendMenuA(hMenu, MF_POPUP | MF_STRING, (UINT_PTR)hSub, item.text.c_str());
        } else {
            UINT_PTR cmdId = ((UINT_PTR)menuId << 16) | (UINT_PTR)i;
            AppendMenuA(hMenu, MF_STRING, cmdId, item.text.c_str());
        }
    }
    return hMenu;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;

        case WM_SIZE: {
            g_windowWidth = LOWORD(lParam);
            g_windowHeight = HIWORD(lParam);
            if (g_reshapeFunc && g_windowWidth > 0 && g_windowHeight > 0) {
                if (g_hDC && g_hRC) wglMakeCurrent(g_hDC, g_hRC);
                g_reshapeFunc(g_windowWidth, g_windowHeight);
            }
            return 0;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hWnd, &ps);
            if (g_displayFunc && g_hDC && g_hRC) {
                wglMakeCurrent(g_hDC, g_hRC);
                g_displayFunc();
                g_redisplay = false;
            }
            EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_CHAR: {
            if (g_keyboardFunc) {
                POINT pt;
                GetCursorPos(&pt);
                ScreenToClient(hWnd, &pt);
                g_keyboardFunc(static_cast<unsigned char>(wParam), pt.x, pt.y);
            }
            return 0;
        }
        case WM_KEYDOWN: {
            int key = -1;
            switch (wParam) {
                case VK_F1: key = GLUT_KEY_F1; break;
                case VK_F2: key = GLUT_KEY_F2; break;
                case VK_F3: key = GLUT_KEY_F3; break;
                case VK_F4: key = GLUT_KEY_F4; break;
                case VK_F5: key = GLUT_KEY_F5; break;
                case VK_F6: key = GLUT_KEY_F6; break;
                case VK_F7: key = GLUT_KEY_F7; break;
                case VK_F8: key = GLUT_KEY_F8; break;
                case VK_F9: key = GLUT_KEY_F9; break;
                case VK_F10: key = GLUT_KEY_F10; break;
                case VK_F11: key = GLUT_KEY_F11; break;
                case VK_F12: key = GLUT_KEY_F12; break;
                case VK_LEFT: key = GLUT_KEY_LEFT; break;
                case VK_UP: key = GLUT_KEY_UP; break;
                case VK_RIGHT: key = GLUT_KEY_RIGHT; break;
                case VK_DOWN: key = GLUT_KEY_DOWN; break;
                case VK_PRIOR: key = GLUT_KEY_PAGE_UP; break;
                case VK_NEXT: key = GLUT_KEY_PAGE_DOWN; break;
                case VK_HOME: key = GLUT_KEY_HOME; break;
                case VK_END: key = GLUT_KEY_END; break;
                case VK_INSERT: key = GLUT_KEY_INSERT; break;
                default: break;
            }
            if (key != -1 && g_specialFunc) {
                POINT pt;
                GetCursorPos(&pt);
                ScreenToClient(hWnd, &pt);
                g_specialFunc(key, pt.x, pt.y);
            }
            return 0;
        }
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_RBUTTONDOWN:
        case WM_RBUTTONUP:
        case WM_MBUTTONDOWN:
        case WM_MBUTTONUP: {
            int button = GLUT_LEFT_BUTTON;
            int state = GLUT_DOWN;
            if (msg == WM_LBUTTONUP) { button = GLUT_LEFT_BUTTON; state = GLUT_UP; }
            else if (msg == WM_RBUTTONDOWN) { button = GLUT_RIGHT_BUTTON; state = GLUT_DOWN; }
            else if (msg == WM_RBUTTONUP) { button = GLUT_RIGHT_BUTTON; state = GLUT_UP; }
            else if (msg == WM_MBUTTONDOWN) { button = GLUT_MIDDLE_BUTTON; state = GLUT_DOWN; }
            else if (msg == WM_MBUTTONUP) { button = GLUT_MIDDLE_BUTTON; state = GLUT_UP; }

            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);

            if (button == g_attachedMenuButton && state == GLUT_DOWN) {
                if (g_currentMenu != -1 && g_menus.find(g_currentMenu) != g_menus.end()) {
                    POINT screenPt = { x, y };
                    ClientToScreen(hWnd, &screenPt);
                    HMENU hPopup = buildWin32Menu(g_currentMenu);
                    if (hPopup) {
                        int cmd = TrackPopupMenu(hPopup, TPM_RIGHTBUTTON | TPM_RETURNCMD,
                                                 screenPt.x, screenPt.y, 0, hWnd, NULL);
                        DestroyMenu(hPopup);
                        if (cmd != 0) {
                            int menuId = (cmd >> 16) & 0xFFFF;
                            int itemIdx = cmd & 0xFFFF;
                            if (g_menus.find(menuId) != g_menus.end()) {
                                if (itemIdx < (int)g_menus[menuId].items.size()) {
                                    int val = g_menus[menuId].items[itemIdx].value;
                                    if (g_menus[menuId].callback) {
                                        g_menus[menuId].callback(val);
                                    }
                                }
                            }
                        }
                    }
                    return 0;
                }
            }

            if (g_mouseFunc) {
                g_mouseFunc(button, state, x, y);
            }
            return 0;
        }
        case WM_MOUSEMOVE: {
            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);
            bool buttonDown = (wParam & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON)) != 0;
            if (buttonDown && g_motionFunc) {
                g_motionFunc(x, y);
            } else if (!buttonDown && g_passiveMotionFunc) {
                g_passiveMotionFunc(x, y);
            }
            return 0;
        }
        case WM_CLOSE: {
            if (g_closeFunc) {
                g_closeFunc();
            }
            g_running = false;
            DestroyWindow(hWnd);
            return 0;
        }
        case WM_DESTROY: {
            if (g_hRC) {
                wglMakeCurrent(NULL, NULL);
                wglDeleteContext(g_hRC);
                g_hRC = NULL;
            }
            if (g_hDC) {
                ReleaseDC(hWnd, g_hDC);
                g_hDC = NULL;
            }
            g_hWnd = NULL;
            PostQuitMessage(0);
            return 0;
        }
        default:
            return DefWindowProcA(hWnd, msg, wParam, lParam);
    }
}

} // namespace

void glutInit(int *pargc, char **argv) {
    (void)pargc;
    (void)argv;
    initPerformanceTimer();
}

void glutInitDisplayMode(unsigned int mode) {
    g_displayMode = mode;
}

void glutInitWindowPosition(int x, int y) {
    g_windowPosX = x;
    g_windowPosY = y;
}

void glutInitWindowSize(int width, int height) {
    g_windowWidth = width;
    g_windowHeight = height;
}

int glutCreateWindow(const char *title) {
    if (title) g_windowTitle = title;

    HINSTANCE hInstance = GetModuleHandle(NULL);
    WNDCLASSEXA wc = {};
    wc.cbSize = sizeof(WNDCLASSEXA);
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hIconSm = LoadIcon(NULL, IDI_APPLICATION);
    wc.hbrBackground = NULL;
    wc.lpszClassName = "VillageGlutWindowClass";

    ATOM classAtom = RegisterClassExA(&wc);
    if (!classAtom && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        std::cerr << "[Win32] RegisterClassExA failed with error: " << GetLastError() << std::endl;
    }

    DWORD exStyle = WS_EX_APPWINDOW;
    DWORD style = WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS;

    RECT rect = { 0, 0, g_windowWidth, g_windowHeight };
    AdjustWindowRectEx(&rect, style, FALSE, exStyle);

    int actualW = rect.right - rect.left;
    int actualH = rect.bottom - rect.top;

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int posX = (g_windowPosX >= 0 && g_windowPosX < screenW - 100) ? g_windowPosX : (screenW - actualW) / 2;
    int posY = (g_windowPosY >= 0 && g_windowPosY < screenH - 100) ? g_windowPosY : (screenH - actualH) / 2;
    if (posX < 0) posX = 50;
    if (posY < 0) posY = 50;

    g_hWnd = CreateWindowExA(
        exStyle,
        "VillageGlutWindowClass",
        g_windowTitle.c_str(),
        style,
        posX, posY,
        actualW, actualH,
        NULL, NULL, hInstance, NULL
    );

    if (!g_hWnd) {
        std::cerr << "[Win32] Failed to create OpenGL window. Error: " << GetLastError() << std::endl;
        return 0;
    }

    g_hDC = GetDC(g_hWnd);
    if (!g_hDC) {
        std::cerr << "[Win32] Failed to get device context (GetDC)." << std::endl;
        return 0;
    }

    PIXELFORMATDESCRIPTOR pfd = {};
    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL |
                  ((g_displayMode & GLUT_DOUBLE) ? PFD_DOUBLEBUFFER : 0);
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cDepthBits = (g_displayMode & GLUT_DEPTH) ? 24 : 0;
    pfd.cStencilBits = (g_displayMode & GLUT_STENCIL) ? 8 : 0;
    pfd.iLayerType = PFD_MAIN_PLANE;

    int pixelFormat = ChoosePixelFormat(g_hDC, &pfd);
    if (!pixelFormat) {
        std::cerr << "[Win32] ChoosePixelFormat failed." << std::endl;
        return 0;
    }
    SetPixelFormat(g_hDC, pixelFormat, &pfd);

    g_hRC = wglCreateContext(g_hDC);
    if (!g_hRC) {
        std::cerr << "[Win32] wglCreateContext failed." << std::endl;
        return 0;
    }
    wglMakeCurrent(g_hDC, g_hRC);

    setupFonts(g_hDC);

    ShowWindow(g_hWnd, SW_SHOWNORMAL);
    UpdateWindow(g_hWnd);
    SetWindowPos(g_hWnd, HWND_TOP, posX, posY, actualW, actualH, SWP_SHOWWINDOW);
    BringWindowToTop(g_hWnd);
    SetForegroundWindow(g_hWnd);
    SetFocus(g_hWnd);

    std::cout << "[Win32] Graphics window created successfully: " << actualW << "x" << actualH
              << " at (" << posX << ", " << posY << ")." << std::endl;

    return 1;
}

void glutDestroyWindow(int win) {
    (void)win;
    if (g_hWnd) {
        DestroyWindow(g_hWnd);
    }
}

void glutSetWindowTitle(const char *title) {
    if (g_hWnd && title) {
        SetWindowTextA(g_hWnd, title);
    }
}

void glutReshapeWindow(int width, int height) {
    if (g_hWnd) {
        RECT rect = { 0, 0, width, height };
        DWORD style = (DWORD)GetWindowLongPtr(g_hWnd, GWL_STYLE);
        DWORD exStyle = (DWORD)GetWindowLongPtr(g_hWnd, GWL_EXSTYLE);
        AdjustWindowRectEx(&rect, style, FALSE, exStyle);
        SetWindowPos(g_hWnd, NULL, 0, 0, rect.right - rect.left, rect.bottom - rect.top,
                     SWP_NOMOVE | SWP_NOZORDER);
    }
}

void glutPositionWindow(int x, int y) {
    if (g_hWnd) {
        SetWindowPos(g_hWnd, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
    }
}

void glutShowWindow(void) {
    if (g_hWnd) {
        ShowWindow(g_hWnd, SW_SHOWNORMAL);
        ShowWindow(g_hWnd, SW_SHOW);
        SetForegroundWindow(g_hWnd);
    }
}

void glutHideWindow(void) {
    if (g_hWnd) ShowWindow(g_hWnd, SW_HIDE);
}

void glutPostRedisplay(void) {
    g_redisplay = true;
    if (g_hWnd) {
        InvalidateRect(g_hWnd, NULL, FALSE);
    }
}

void glutSwapBuffers(void) {
    if (g_hDC) {
        glFlush();
        SwapBuffers(g_hDC);
    }
}

void glutDisplayFunc(void (*func)(void)) {
    g_displayFunc = func;
}

void glutReshapeFunc(void (*func)(int width, int height)) {
    g_reshapeFunc = func;
}

void glutKeyboardFunc(void (*func)(unsigned char key, int x, int y)) {
    g_keyboardFunc = func;
}

void glutSpecialFunc(void (*func)(int key, int x, int y)) {
    g_specialFunc = func;
}

void glutMouseFunc(void (*func)(int button, int state, int x, int y)) {
    g_mouseFunc = func;
}

void glutMotionFunc(void (*func)(int x, int y)) {
    g_motionFunc = func;
}

void glutPassiveMotionFunc(void (*func)(int x, int y)) {
    g_passiveMotionFunc = func;
}

void glutIdleFunc(void (*func)(void)) {
    g_idleFunc = func;
}

void glutCloseFunc(void (*func)(void)) {
    g_closeFunc = func;
}

void glutTimerFunc(unsigned int millis, void (*func)(int value), int value) {
    if (!func) return;
    auto now = std::chrono::steady_clock::now();
    TimerEntry entry;
    entry.triggerTime = now + std::chrono::milliseconds(millis);
    entry.callback = func;
    entry.value = value;
    g_timers.push_back(entry);
}

void glutLeaveMainLoop(void) {
    g_running = false;
}

void glutMainLoop(void) {
    g_running = true;

    // Pump all initial messages so Windows Desktop Window Manager finishes showing and positioning the window
    MSG msg;
    while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    // Call reshape once window is displayed
    if (g_reshapeFunc) {
        if (g_hDC && g_hRC) wglMakeCurrent(g_hDC, g_hRC);
        g_reshapeFunc(g_windowWidth, g_windowHeight);
    }

    std::cout << "[System] Main graphics loop active. Window is ready." << std::endl;

    while (g_running) {
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                g_running = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
        if (!g_running) break;

        // Process timers
        auto now = std::chrono::steady_clock::now();
        std::vector<TimerEntry> dueTimers;
        auto it = g_timers.begin();
        while (it != g_timers.end()) {
            if (now >= it->triggerTime) {
                dueTimers.push_back(*it);
                it = g_timers.erase(it);
            } else {
                ++it;
            }
        }
        for (const auto &t : dueTimers) {
            t.callback(t.value);
        }

        if (g_redisplay) {
            g_redisplay = false;
            if (g_displayFunc && g_hDC && g_hRC) {
                wglMakeCurrent(g_hDC, g_hRC);
                g_displayFunc();
            }
        }

        if (g_idleFunc) {
            g_idleFunc();
        } else {
            Sleep(1);
        }
    }
}

int glutCreateMenu(void (*func)(int value)) {
    int id = g_nextMenuId++;
    MenuData md;
    md.id = id;
    md.callback = func;
    md.hMenu = NULL;
    g_menus[id] = md;
    g_currentMenu = id;
    return id;
}

void glutDestroyMenu(int menu) {
    g_menus.erase(menu);
    if (g_currentMenu == menu) g_currentMenu = -1;
}

int glutGetMenu(void) {
    return g_currentMenu;
}

void glutSetMenu(int menu) {
    g_currentMenu = menu;
}

void glutAddMenuEntry(const char *caption, int value) {
    if (g_currentMenu != -1 && g_menus.find(g_currentMenu) != g_menus.end()) {
        MenuItem item;
        item.text = caption ? caption : "";
        item.value = value;
        item.subMenuId = -1;
        g_menus[g_currentMenu].items.push_back(item);
    }
}

void glutAddSubMenu(const char *caption, int submenu) {
    if (g_currentMenu != -1 && g_menus.find(g_currentMenu) != g_menus.end()) {
        MenuItem item;
        item.text = caption ? caption : "";
        item.value = 0;
        item.subMenuId = submenu;
        g_menus[g_currentMenu].items.push_back(item);
    }
}

void glutAttachMenu(int button) {
    g_attachedMenuButton = button;
}

void glutDetachMenu(int button) {
    if (g_attachedMenuButton == button) {
        g_attachedMenuButton = -1;
    }
}

void glutBitmapCharacter(void *font, int character) {
    (void)font;
    if (g_fontBaseList && character >= 32 && character < 128) {
        glListBase(g_fontBaseList);
        GLubyte c = (GLubyte)character;
        glCallLists(1, GL_UNSIGNED_BYTE, &c);
    }
}

void glutBitmapString(void *font, const unsigned char *string) {
    if (!string) return;
    while (*string) {
        glutBitmapCharacter(font, *string);
        string++;
    }
}

int glutBitmapWidth(void *font, int character) {
    (void)font;
    (void)character;
    return 9;
}

int glutBitmapLength(void *font, const unsigned char *string) {
    if (!string) return 0;
    int len = 0;
    while (*string) {
        len += glutBitmapWidth(font, *string);
        string++;
    }
    return len;
}

int glutGet(int state) {
    switch (state) {
        case GLUT_WINDOW_WIDTH: return g_windowWidth;
        case GLUT_WINDOW_HEIGHT: return g_windowHeight;
        case GLUT_SCREEN_WIDTH: return GetSystemMetrics(SM_CXSCREEN);
        case GLUT_SCREEN_HEIGHT: return GetSystemMetrics(SM_CYSCREEN);
        case GLUT_ELAPSED_TIME: {
            LARGE_INTEGER now;
            QueryPerformanceCounter(&now);
            double elapsedMs = (double)(now.QuadPart - g_perfStart.QuadPart) * 1000.0 / (double)g_perfFrequency.QuadPart;
            return (int)elapsedMs;
        }
        default: return 0;
    }
}

#endif // _WIN32
