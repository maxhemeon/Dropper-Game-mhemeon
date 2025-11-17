#include "heart.h"
#include <vector>

Heart::Heart() {}

Heart::Heart(Shader &shader, vec2 pos)
{
    //heart is comprised of two circles and an upside down triangle with a setRotation method I made
    shapes.push_back(make_unique<Circle>(shader, vec2(pos.x + 10, pos.y + 9), vec2(5, 5), color(1, 0, 0, 1)));
    shapes.push_back(make_unique<Circle>(shader,vec2(pos.x - 10,pos.y + 9),vec2(5,5),color(1, 0, 0, 1)));
    shapes.push_back(make_unique<Triangle>(shader,vec2(pos.x, pos.y-7.3), vec2(45, 25), color(1, 0, 0, 1)));
    shapes[2]->setRotation(180);
}

void Heart::setUniformsAndDraw() const
{
    for (const unique_ptr<Shape> &s : shapes) {
        s->setUniforms();
        s->draw();
    }
}

bool Heart::isOverlapping(const Shape &other) const
{
    // Like Cloud: check only the bottom shape (triangle tip)
    // or choose any part you want for collision.
    return shapes[2]->isOverlapping(other);
}
