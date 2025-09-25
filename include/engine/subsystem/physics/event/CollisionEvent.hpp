#pragma once

#include "bboc/engine/event/Event.hpp"

#include "bboc/engine/actor/Actor.hpp"

#include "bboc/engine/scripting/stem/impl/actor/ActorStem.hpp"
#include "bboc/engine/scripting/stem/impl/LuauObject.hpp"

#include "bboc/engine/scripting/stem/component/CollisionBoxComponentStem.hpp"

#include "bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp"

namespace BBOC {
    struct CollisionEvent : public Event {
        CollisionEvent(std::shared_ptr<Actor> actor1, std::shared_ptr<Actor> actor2,
            std::shared_ptr<CollisionBoxComponent> collisionBox1, std::shared_ptr<CollisionBoxComponent> collisionBox2)
            : actor1(actor1), actor2(actor2), collisionBox1(collisionBox1), collisionBox2(collisionBox2)
        {}

        void translate([[maybe_unused]] Luau &context) const override {
            context.createTable(0, 2);
            
            ActorStem *actorStem = makeInstance<ActorStem>(context, "Actor", 0);
            actorStem->setActor(this->actor1);
            context.setField(-2, "actor1");

            ActorStem *actorStem2 = makeInstance<ActorStem>(context, "Actor", 0);
            actorStem2->setActor(this->actor2);
            context.setField(-2, "actor2");
        }

        std::shared_ptr<Actor> actor1;
        std::shared_ptr<Actor> actor2;
        std::shared_ptr<CollisionBoxComponent> collisionBox1;
        std::shared_ptr<CollisionBoxComponent> collisionBox2;
    };
};
