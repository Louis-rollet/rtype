#include "bboc/engine/game/Game.hpp"

#include "bboc/engine/Engine.hpp"
#include "bboc/engine/game/event/WorldChangeEvent.hpp"

namespace BBOC {
    ResourceManager & Game::getResourceManager() {
        return this->_resourceManager;
    }

    const ResourceManager & Game::getResourceManager() const {
        return this->_resourceManager;
    }

    void Game::runScript(BBOC::IResource &resource) {
        std::string_view script(static_cast<const char *>(resource.data()), resource.size());

        this->_luau.loadString(script, resource.path());
        this->_luau.resume(nullptr, 0);
    }

    EventTranslator & Game::getEventTranslator() {
        return this->_luau.getEventTranslator();
    }

    const EventTranslator & Game::getEventTranslator() const {
        return this->_luau.getEventTranslator();
    }

    LuauObjectManager & Game::getObjectManager() {
        return this->_luau.getObjectManager();
    }

    const LuauObjectManager & Game::getObjectManager() const {
        return this->_luau.getObjectManager();
    }

    std::weak_ptr<World> Game::addWorld(std::shared_ptr<World> &&world) {
        UID id = world->getUID();
        this->_worlds.emplace(id, std::move(world));

        std::shared_ptr<World> addedWorld = this->_worlds.at(id);
        addedWorld->initialize();

        return addedWorld;
    }

    std::weak_ptr<World> Game::getWorld(UID id) {
        return this->_worlds.at(id);
    }

    std::weak_ptr<World> Game::getWorld(UID id) const {
        return this->_worlds.at(id);
    }

    bool Game::hasWorld(UID id) const {
        return this->_worlds.find(id) != this->_worlds.end();
    }

    void Game::deleteWorld(UID id) {
        if (this->_activeWorld == id)
            throw std::runtime_error("Cannot delete active world");

        this->_worlds.erase(id);
    }

    void Game::setActiveWorld(UID id) {
        if (!this->hasWorld(id))
            throw std::runtime_error("Specified world does not exist");

        BBOC::engine->getEventBus().emit<WorldChangeEvent>(id);
        this->_activeWorld = id;
    }

    void Game::setActiveWorld(const std::weak_ptr<World> &world) {
        const std::shared_ptr<World> &worldPtr = world.lock();

        if (worldPtr == nullptr)
            throw std::runtime_error("Specified world is null");

        this->setActiveWorld(worldPtr->getUID());
    }

    std::weak_ptr<World> Game::getActiveWorld() {
        return this->getWorld(this->_activeWorld);
    }

    bool Game::hasActiveWorld() const {
        return this->hasWorld(this->_activeWorld);
    }

    void Game::update(double delta) {
        if (this->_activeWorld > 0)
            this->getActiveWorld().lock()->update(delta);
        this->updateState(delta);
    }
}
