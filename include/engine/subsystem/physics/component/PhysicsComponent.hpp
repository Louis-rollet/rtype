#pragma once

#include "bboc/engine/component/Component.hpp"
#include "bboc/engine/subsystem/network/component/SynchronizedObject.hpp"
#include "bboc/engine/subsystem/physics/component/dto/PhysicsDto.hpp"

#include "bboc/engine/math/Vector.hpp"

namespace BBOC {
    class PhysicsComponent : public Component, public SynchronizedObject<PhysicsDto> {
        friend class PhysicsSubsystem;

    public:
        PhysicsComponent(UID id = randomUID())
            : Component(id)
        {}

        PhysicsComponent(Vector2d velocity, double mass, double drag, bool followVector = false)
        {
            this->getState().velocityX = velocity.x();
            this->getState().velocityY = velocity.y();
            this->getState().mass = mass;
            this->getState().drag = drag;
            this->getState().followVector = followVector;
        }

        void update(std::shared_ptr<Actor> actor, double delta) override;

        Vector2d getVelocity() const {
            return Vector2d(this->getState().velocityX, this->getState().velocityY);
        }
        void setVelocity(Vector2d velocity) {
            this->getState().velocityX = velocity.x();
            this->getState().velocityY = velocity.y();
        }
        double getMass() const { return this->getState().mass; }
        void setMass(double mass) { this->getState().mass = mass; }
        double getDrag() const { return this->getState().drag; }
        void setDrag(double drag) { this->getState().drag = drag; }

    private:
        double _delta = 0.0;
    };
}
