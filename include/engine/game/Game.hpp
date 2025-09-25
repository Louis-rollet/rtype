#pragma once

#include "bboc/engine/res/ResourceManager.hpp"
#include "bboc/engine/res/IResource.hpp"

#include "bboc/engine/scripting/engine/EngineLuau.hpp"

#include "bboc/engine/scripting/stem/LuauStem.hpp"

#include "bboc/engine/util/UID.hpp"

#include "bboc/engine/world/World.hpp"

#include "bboc/engine/subsystem/interface/InputManager.hpp"

#include <memory>
#include <unordered_map>

namespace BBOC {
    class Game {
    public:
        virtual ~Game() = default;

        virtual void initialize() {};

        ResourceManager & getResourceManager();
        const ResourceManager & getResourceManager() const;

        LuauObjectManager & getObjectManager();
        const LuauObjectManager & getObjectManager() const;

        void runScript(BBOC::IResource &resource);
        EventTranslator & getEventTranslator();
        const EventTranslator & getEventTranslator() const;

        template<typename T>
        T & getGlobalObject(std::string_view name) {
            this->_luau.getGlobal(name);
            
            if (!Detail::LuauTypeCheckerModel<LuauStem<T> &>::checkType(this->_luau, -1)) {
                this->_luau.error(std::format("Attempt to get global object '{}' failed as it isn't a stem", name));
            }

            LuauStem<T> &stemValue = Detail::LuauTypeCheckerModel<LuauStem<T> &>::getValue(this->_luau, -1);
            this->_luau.pop(1);

            T &value = static_cast<T &>(stemValue);
            return value;
        }

        std::weak_ptr<World> addWorld(std::shared_ptr<World> &&world);
        
        template<typename T, std::enable_if_t<std::is_base_of_v<World, T>, int> = 0,
                 typename... Args>
        std::weak_ptr<World> addWorld(Args &&...args) {
            return this->addWorld(std::make_shared<T>(std::forward<Args>(args)...));
        }

        std::weak_ptr<World> getWorld(UID id);
        std::weak_ptr<World> getWorld(UID id) const;

        bool hasWorld(UID id) const;
        void deleteWorld(UID id);

        void setActiveWorld(UID id);
        void setActiveWorld(const std::weak_ptr<World> &world);
        std::weak_ptr<World> getActiveWorld();
        const std::weak_ptr<World> getActiveWorld() const;
        InputManager &getInputManager() { return _inputManager; }
        bool hasActiveWorld() const;

        void update(double delta);
        virtual void updateState([[maybe_unused]] double delta) {};

        virtual void end() {};

    private:
        ResourceManager _resourceManager;

        EngineLuau _luau;

        std::unordered_map<UID, std::shared_ptr<World>> _worlds;
        UID _activeWorld{0};
        InputManager _inputManager;
    };

    #define BBOC_GAME_SCRIPT(NAME, SOURCE_PATH) \
        BBOC_SCOPED_RESOURCE(NAME, GAME_SCRIPT_ ## NAME, SOURCE_PATH)
}
