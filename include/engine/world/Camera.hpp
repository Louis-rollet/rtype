#pragma once

#include "bboc/engine/math/Vector.hpp"

namespace BBOC {
    class Camera {
    public:
        Camera();
        ~Camera() = default;

        void setPosition(Vector2d position);
        void setSize(Vector2d size);

        Vector2d getPosition();
        Vector2d getSize();

    private:
        Vector2d _position;
        Vector2d _size;
    };
}
