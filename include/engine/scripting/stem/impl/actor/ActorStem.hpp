#pragma once

#include "bboc/engine/scripting/stem/LuauStem.hpp"
#include "bboc/engine/scripting/stem/impl/actor/IActorStem.hpp"

#include "bboc/engine/scripting/stem/impl/LuauObject.hpp"

#include <string>

namespace BBOC {
    class ActorStem : public LuauStem<ActorStem>, public virtual IActorStem {
        friend class WorldStem;

        friend class CollisionEvent;

    public:
        ActorStem(Luau &context, std::string_view name);
        ActorStem(Luau &context);

    protected:
        virtual void __actor__() {
            BBOC_LUAU_STEM_ARGCHECK(ActorStem);

            this->setActor<LuauActor>(this->l(), *this);
        }

        void setActor(std::shared_ptr<Actor> actor) { this->_actor = actor; }

        template<typename T, typename ...Args>
        void setActor(Args &&...args) {
            this->_actor = std::make_shared<T>(std::forward<Args>(args)...);
        }
        
    public:
        virtual std::shared_ptr<Actor> getActor() override { return this->_actor; }

    private:
        void __init__() override;

        int getUID();

        int getWorldPosition();
        int getCameraPosition();
        int setWorldPosition();

        int getScale();
        int setScale();
        int getRotation();
        int setRotation();

        int isFollowingCamera();
        int setFollowCamera();

        int addComponent();

        int getComponent();
        int getComponents();

    private:
        std::shared_ptr<Actor> _actor;
    };;
};
