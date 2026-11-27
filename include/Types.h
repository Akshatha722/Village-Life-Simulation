#ifndef TYPES_H
#define TYPES_H

struct Color3f {
    float r, g, b;

    constexpr Color3f() : r(0.0f), g(0.0f), b(0.0f) {}
    constexpr Color3f(float red, float green, float blue) : r(red), g(green), b(blue) {}
};

struct Color4f {
    float r, g, b, a;

    constexpr Color4f() : r(0.0f), g(0.0f), b(0.0f), a(1.0f) {}
    constexpr Color4f(float red, float green, float blue, float alpha = 1.0f)
        : r(red), g(green), b(blue), a(alpha) {}
};

struct Point2f {
    float x, y;

    constexpr Point2f() : x(0.0f), y(0.0f) {}
    constexpr Point2f(float px, float py) : x(px), y(py) {}
};

#endif // TYPES_H
