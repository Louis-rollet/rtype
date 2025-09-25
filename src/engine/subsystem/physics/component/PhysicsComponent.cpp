#include "bboc/engine/subsystem/physics/component/PhysicsComponent.hpp"

#include "bboc/engine/actor/Actor.hpp"

#include <numbers>

namespace BBOC {
    void PhysicsComponent::update(std::shared_ptr<Actor> actor, double delta) {
        this->_delta += delta;
        Vector2d vel = this->getVelocity();
        vel *= (1.0 - this->getDrag() * (delta / 1000.));
        setVelocity(vel);
        
        if (this->getState().followVector){
            actor->setRotation(atan2(this->getState().velocityY, this->getState().velocityX) * 180. / std::numbers::pi_v<double>);
        }

        actor->setWorldPosition(actor->getWorldPosition() + vel * (delta / 1000.));
    }
}
