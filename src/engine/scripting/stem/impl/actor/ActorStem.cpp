#include "bboc/engine/scripting/stem/impl/actor/ActorStem.hpp"
#include "bboc/engine/scripting/stem/impl/world/CameraStem.hpp"
#include "bboc/engine/scripting/stem/impl/component/IComponentStem.hpp"

#include "bboc/engine/scripting/stem/impl/LuauObject.hpp"

namespace BBOC {
    ActorStem::ActorStem(Luau &context, std::string_view name) :
        LuauStem(context, name) {
        this->map("getUID", &ActorStem::getUID);
        this->map("getWorldPosition", &ActorStem::getWorldPosition);
        this->map("getCameraPosition", &ActorStem::getCameraPosition);
        this->map("setWorldPosition", &ActorStem::setWorldPosition);
        this->map("getScale", &ActorStem::getScale);
        this->map("setScale", &ActorStem::setScale);
        this->map("getRotation", &ActorStem::getRotation);
        this->map("setRotation", &ActorStem::setRotation);
        this->map("isFollowingCamera", &ActorStem::isFollowingCamera);
        this->map("setFollowCamera", &ActorStem::setFollowCamera);
        this->map("addComponent", &ActorStem::addComponent);
        this->map("getComponent", &ActorStem::getComponent);
        this->map("getComponents", &ActorStem::getComponents);
    }

    ActorStem::ActorStem(Luau &context) :
        ActorStem(context, "Actor") {
        this->seal();    
    }

    void ActorStem::__init__() {
        this->__actor__();

        if (!this->_actor) {
            throw LuauBridgeException(
                std::format(
                    "Actor '{}' has not set its internal C++ representation in __actor__",
                    this->getTypeName()
                )
            );
        }
    }

    int ActorStem::getUID() {
        BBOC_LUAU_STEM_ARGCHECK(ActorStem);

        this->l().pushInteger(_actor->getUID());
        return 1;
    }

    int ActorStem::getWorldPosition() {
        BBOC_LUAU_STEM_ARGCHECK(ActorStem);

        Vector2d position = _actor->getWorldPosition();
        
        this->l().pushDouble(position.x());
        this->l().pushDouble(position.y());
        return 2;
    }

    int ActorStem::getCameraPosition() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(ActorStem, LuauStem<CameraStem> &);

        auto cameraStem = static_cast<CameraStem &>(std::get<1>(values));
        Camera *camera = cameraStem.getCamera();
        
        Vector2d position = _actor->getCameraPosition(*camera);

        this->l().pushDouble(position.x());
        this->l().pushDouble(position.y());
        return 2;
    }

    int ActorStem::setWorldPosition() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(ActorStem, double, double);

        _actor->setWorldPosition(Vector2d(std::get<1>(values), std::get<2>(values)));
        return 0;
    }

    int ActorStem::getScale() {
        BBOC_LUAU_STEM_ARGCHECK(ActorStem);

        Vector2d scale = _actor->getScale();

        this->l().pushDouble(scale.x());
        this->l().pushDouble(scale.y());
        return 2;
    }

    int ActorStem::setScale() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(ActorStem, double, double);

        _actor->setScale(Vector2d(std::get<1>(values), std::get<2>(values)));
        return 0;
    }

    int ActorStem::getRotation() {
        BBOC_LUAU_STEM_ARGCHECK(ActorStem);

        this->l().pushDouble(_actor->getRotation());
        return 1;
    }

    int ActorStem::setRotation() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(ActorStem, double);

        _actor->setRotation(std::get<1>(values));
        return 0;
    }

    int ActorStem::isFollowingCamera() {
        BBOC_LUAU_STEM_ARGCHECK(ActorStem);

        this->l().pushBoolean(_actor->isFollowingCamera());
        return 1;
    }

    int ActorStem::setFollowCamera() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(ActorStem, bool);

        _actor->setFollowCamera(std::get<1>(values));
        return 0;
    }

    int ActorStem::addComponent() {
        auto values = BBOC_LUAU_STEM_PARTIAL_ARGCHECK(ActorStem, std::string_view);

        std::string_view typeName = std::get<1>(values);

        this->l().remove(1); // Shift arguments to pass in native Lua-type constructor args
        this->l().remove(1);
        IComponentStem *componentStem = makeInstance<IComponentStem>(this->l(), typeName);

        if (!componentStem) {
            this->l().pop(1);
            this->l().error(std::format("Attempt to make a non-component type '{}' as a component", typeName));
            return 0;
        }

        this->_actor->addComponent(componentStem->getComponent());

        // Add newly created component to actor from the Luau side
        this->pushSelf();
        this->l().pushInteger(1 + this->l().length(-1));
        this->l().pushValue(-3);
        this->l().setTable(-3);
        this->l().pop(1);

        return 1;
    }

    int ActorStem::getComponent() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(ActorStem, std::string_view);

        // Get the first component matching the given type
        std::string_view typeName = std::get<1>(values);

        this->l().pushValue(1);
        this->l().pushNil();
        while (this->l().next(-2)) {
            if (!this->l().isNumber(-2)) {
                this->l().pop(1);
                continue;
            }

            IComponentStem *componentStem = asInstance<IComponentStem>(this->l(), -1);
            
            if (!componentStem || componentStem->getTypeName() != typeName) {
                this->l().pop(1);
                continue;
            }

            for (int i = 0; i < 2; i++)
                this->l().remove(-2);
            return 1;
        }

        this->l().error(std::format("Component '{}' is not part of the actor", typeName));
        return 0;
    }

    int ActorStem::getComponents() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(ActorStem, std::string_view);
        std::string_view typeName = std::get<1>(values);

        // Get all of the components matching the given type and return them in a table

        this->l().createTable(0, 0);

        this->l().pushValue(1);
        this->l().pushNil();
        while (this->l().next(-2)) {
            if (!this->l().isNumber(-2)) {
                this->l().pop(1);
                continue;
            }

            IComponentStem *componentStem = asInstance<IComponentStem>(this->l(), -1);

            if (!componentStem || componentStem->getTypeName() != typeName) {
                this->l().pop(1);
                continue;
            }

            this->l().pushInteger(1 + this->l().length(-2));
            this->l().pushValue(-2);
            this->l().setTable(-3);
            this->l().pop(1);
        }

        return 1;
    }
};
