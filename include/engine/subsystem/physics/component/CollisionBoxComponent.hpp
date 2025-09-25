#pragma once

#include "bboc/engine/component/Component.hpp"
#include "bboc/engine/subsystem/network/component/SynchronizedObject.hpp"
#include "bboc/engine/subsystem/physics/component/dto/CollisionBoxDto.hpp"

#include "bboc/engine/math/Vector.hpp"
#include "bboc/engine/math/Rectangle.hpp"

namespace BBOC {
    class CollisionBoxComponent : public Component, public SynchronizedObject<CollisionBoxDto> {
        friend class PhysicsSubsystem;

    public:
        CollisionBoxComponent(UID id = randomUID())
            : Component(id) {}

        CollisionBoxComponent(Rectangle2d rectangle,
                              Vector2d    offset = Vector2d(0., 0.)) {
            this->getState().X = rectangle.x();
            this->getState().Y = rectangle.y();
            this->getState().width = rectangle.width();
            this->getState().height = rectangle.height();
            this->getState().offsetX = offset.x();
            this->getState().offsetY = offset.y();
        }

        Rectangle2d getRectangle() const {
            return Rectangle2d(
                Point2d(this->getState().X, this->getState().Y),
                Point2d(this->getState().width, this->getState().height)
            );
        }
        void setRectangle(Rectangle2d rectangle) {
            this->getState().width = rectangle.width();
            this->getState().height = rectangle.height();
            this->getState().X = rectangle.x();
            this->getState().Y = rectangle.y();
        }

        Vector2d getOffset() const {
            return Vector2d(this->getState().offsetX, this->getState().offsetY);
        }
        void setOffset(Vector2d offset) {
            this->getState().offsetX = offset.x();
            this->getState().offsetY = offset.y();
        }
    };
} // namespace BBOC
