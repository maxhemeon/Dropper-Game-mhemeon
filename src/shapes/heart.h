#ifndef GRAPHICS_HEART_H
#define GRAPHICS_HEART_H

#include "circle.h"
#include "triangle.h"
#include "shape.h"
#include "../shader/shader.h"
#include <memory>

using std::make_unique;
using std::unique_ptr;

/**
 * @brief A composite heart made from two circles and one triangle.
 */
class Heart {
private:
    // The heart is made of 3 shapes: 2 circles + 1 triangle
    vector<unique_ptr<Shape>> shapes;

public:
    // Constructors
    Heart();
    Heart(Shader &shader, vec2 pos);

    // Draw the heart
    void setUniformsAndDraw() const;

    //  collision test against another Shape like cloud
    bool isOverlapping(const Shape &s) const;
};

#endif // GRAPHICS_HEART_H

