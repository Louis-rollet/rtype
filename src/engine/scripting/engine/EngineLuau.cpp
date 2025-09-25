#include "bboc/engine/scripting/engine/EngineLuau.hpp"

#include "bboc/engine/scripting/bridge/impl/EngineBridge.hpp"

// ---

#include "bboc/engine/scripting/stem/impl/event/EventBusStem.hpp"

#include "bboc/engine/event/EngineStartEvent.hpp"
#include "bboc/engine/event/EngineStopEvent.hpp"
#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"

// ---

#include "bboc/engine/scripting/stem/impl/event/EventBusStem.hpp"

#include "bboc/engine/scripting/stem/impl/actor/ActorStem.hpp"
#include "bboc/engine/scripting/stem/impl/world/WorldStem.hpp"
#include "bboc/engine/scripting/stem/impl/world/CameraStem.hpp"
#include "bboc/engine/scripting/stem/impl/game/GameStem.hpp"

#include "bboc/engine/scripting/stem/component/MusicComponentStem.hpp"
#include "bboc/engine/scripting/stem/component/SoundComponentStem.hpp"
#include "bboc/engine/scripting/stem/component/CollisionBoxComponentStem.hpp"
#include "bboc/engine/scripting/stem/component/PhysicsComponentStem.hpp"
#include "bboc/engine/scripting/stem/component/TextComponentStem.hpp"
#include "bboc/engine/scripting/stem/component/DrawableComponentStem.hpp"
#include "bboc/engine/scripting/stem/component/AnimatedDrawableComponentStem.hpp"

namespace BBOC {
    EngineLuau::EngineLuau() : Luau::Luau(), _objectManager(*this) {
        this->_eventTranslator.map<EngineStartEvent>();
        this->_eventTranslator.map<EngineStopEvent>();
        this->_eventTranslator.map<CollisionEvent>();

        // ---

        this->_objectManager.expose<EventBusStem>();
        
        this->_objectManager.expose<EngineBridge>();

        this->_objectManager.expose<ActorStem>();
        this->_objectManager.expose<WorldStem>();
        this->_objectManager.expose<CameraStem>();
        this->_objectManager.expose<GameStem>();

        this->_objectManager.expose<MusicComponentStem>();
        this->_objectManager.expose<SoundComponentStem>();
        this->_objectManager.expose<CollisionBoxComponentStem>();
        this->_objectManager.expose<PhysicsComponentStem>();
        this->_objectManager.expose<TextComponentStem>();
        this->_objectManager.expose<DrawableComponentStem>();

        this->_objectManager.expose<MusicComponentStem>();
        this->_objectManager.expose<SoundComponentStem>();
        this->_objectManager.expose<CollisionBoxComponentStem>();
        this->_objectManager.expose<PhysicsComponentStem>();
        this->_objectManager.expose<TextComponentStem>();
        this->_objectManager.expose<DrawableComponentStem>();
        this->_objectManager.expose<AnimatedDrawableComponentStem>();
    }

    LuauObjectManager & EngineLuau::getObjectManager() {
        return this->_objectManager;
    }

    const LuauObjectManager & EngineLuau::getObjectManager() const {
        return this->_objectManager;
    }

    EventTranslator & EngineLuau::getEventTranslator() {
        return this->_eventTranslator;
    }

    const EventTranslator & EngineLuau::getEventTranslator() const {
        return this->_eventTranslator;
    }
};
