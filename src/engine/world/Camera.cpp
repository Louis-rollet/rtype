#include "bboc/engine/world/Camera.hpp"

#include "bboc/engine/subsystem/interface/InterfaceSubsystem.hpp"

namespace BBOC {
    Camera::Camera() {
        _position = Vector2d(0., 0.);
        _size = Vector2d(InterfaceSubsystem::WIDTH * 1., InterfaceSubsystem::HEIGHT * 1.) / (InterfaceSubsystem::SCALING * 1.);
    }

    void Camera::setPosition(Vector2d position) {
        _position = position;
    }

    void Camera::setSize(Vector2d size) {
        _size = size;
    }

    Vector2d Camera::getPosition() {
        return _position;
    }

    Vector2d Camera::getSize() {
        return _size;
    }
}
