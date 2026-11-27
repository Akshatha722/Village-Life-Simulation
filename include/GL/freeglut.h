#ifndef __FREEGLUT_H__
#define __FREEGLUT_H__

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

#include <GL/gl.h>
#include <GL/glu.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Display mode bit masks */
#define GLUT_RGB                        0x0000
#define GLUT_RGBA                       0x0000
#define GLUT_INDEX                      0x0001
#define GLUT_SINGLE                     0x0000
#define GLUT_DOUBLE                     0x0002
#define GLUT_ACCUM                      0x0004
#define GLUT_ALPHA                      0x0008
#define GLUT_DEPTH                      0x0010
#define GLUT_STENCIL                    0x0020

/* Mouse button definitions */
#define GLUT_LEFT_BUTTON                0x0000
#define GLUT_MIDDLE_BUTTON              0x0001
#define GLUT_RIGHT_BUTTON               0x0002

/* Mouse button state definitions */
#define GLUT_DOWN                       0x0000
#define GLUT_UP                         0x0001

/* Special key definitions */
#define GLUT_KEY_F1                     1
#define GLUT_KEY_F2                     2
#define GLUT_KEY_F3                     3
#define GLUT_KEY_F4                     4
#define GLUT_KEY_F5                     5
#define GLUT_KEY_F6                     6
#define GLUT_KEY_F7                     7
#define GLUT_KEY_F8                     8
#define GLUT_KEY_F9                     9
#define GLUT_KEY_F10                    10
#define GLUT_KEY_F11                    11
#define GLUT_KEY_F12                    12
#define GLUT_KEY_LEFT                   100
#define GLUT_KEY_UP                     101
#define GLUT_KEY_RIGHT                  102
#define GLUT_KEY_DOWN                   103
#define GLUT_KEY_PAGE_UP                104
#define GLUT_KEY_PAGE_DOWN              105
#define GLUT_KEY_HOME                   106
#define GLUT_KEY_END                    107
#define GLUT_KEY_INSERT                 108

/* GLUT state definitions */
#define GLUT_WINDOW_X                   100
#define GLUT_WINDOW_Y                   101
#define GLUT_WINDOW_WIDTH               102
#define GLUT_WINDOW_HEIGHT              103
#define GLUT_WINDOW_BUFFER_SIZE         104
#define GLUT_SCREEN_WIDTH               200
#define GLUT_SCREEN_HEIGHT              201
#define GLUT_ELAPSED_TIME               700

/* Bitmap font identifiers */
#define GLUT_BITMAP_9_BY_15             ((void*)1)
#define GLUT_BITMAP_8_BY_13             ((void*)2)
#define GLUT_BITMAP_TIMES_ROMAN_10      ((void*)3)
#define GLUT_BITMAP_TIMES_ROMAN_24      ((void*)4)
#define GLUT_BITMAP_HELVETICA_10        ((void*)5)
#define GLUT_BITMAP_HELVETICA_12        ((void*)6)
#define GLUT_BITMAP_HELVETICA_18        ((void*)7)

/* GLUT Initialization and Windowing */
void glutInit(int *pargc, char **argv);
void glutInitDisplayMode(unsigned int mode);
void glutInitWindowPosition(int x, int y);
void glutInitWindowSize(int width, int height);
int  glutCreateWindow(const char *title);
void glutDestroyWindow(int win);
void glutSetWindowTitle(const char *title);
void glutReshapeWindow(int width, int height);
void glutPositionWindow(int x, int y);
void glutShowWindow(void);
void glutHideWindow(void);

/* Rendering and Event Loop */
void glutPostRedisplay(void);
void glutSwapBuffers(void);
void glutMainLoop(void);
void glutLeaveMainLoop(void);

/* Callbacks */
void glutDisplayFunc(void (*func)(void));
void glutReshapeFunc(void (*func)(int width, int height));
void glutKeyboardFunc(void (*func)(unsigned char key, int x, int y));
void glutSpecialFunc(void (*func)(int key, int x, int y));
void glutMouseFunc(void (*func)(int button, int state, int x, int y));
void glutMotionFunc(void (*func)(int x, int y));
void glutPassiveMotionFunc(void (*func)(int x, int y));
void glutIdleFunc(void (*func)(void));
void glutTimerFunc(unsigned int millis, void (*func)(int value), int value);
void glutCloseFunc(void (*func)(void));

/* Menu Management */
int  glutCreateMenu(void (*func)(int value));
void glutDestroyMenu(int menu);
int  glutGetMenu(void);
void glutSetMenu(int menu);
void glutAddMenuEntry(const char *caption, int value);
void glutAddSubMenu(const char *caption, int submenu);
void glutAttachMenu(int button);
void glutDetachMenu(int button);

/* Font and String Rendering */
void glutBitmapCharacter(void *font, int character);
void glutBitmapString(void *font, const unsigned char *string);
int  glutBitmapWidth(void *font, int character);
int  glutBitmapLength(void *font, const unsigned char *string);

/* State Queries */
int  glutGet(int state);

#ifdef __cplusplus
}
#endif

#endif /* __FREEGLUT_H__ */
