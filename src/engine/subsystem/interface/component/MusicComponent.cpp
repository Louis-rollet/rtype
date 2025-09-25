#include "bboc/engine/subsystem/interface/component/MusicComponent.hpp"
#include "bboc/engine/Engine.hpp"

#include <stdexcept>

namespace BBOC {
    MusicComponent::MusicComponent(UID id) : Component(id) {
        this->getState().volume = 100;
        this->getState().loop = false;
        this->getState().status = MusicStatus::STOPPED;

        this->initialize();
    }

    MusicComponent::MusicComponent([[maybe_unused]] std::string const &resource) : MusicComponent()
    {
        this->getState().resource = resource;

        this->initialize();
    }

    void MusicComponent::play() {
        getState().status = MusicStatus::PLAYING;

#if defined(BBOC_CLIENT)
        _music.play();
#endif
    }

    void MusicComponent::pause() {
        getState().status = MusicStatus::PAUSED;

#if defined(BBOC_CLIENT)
        _music.pause();
#endif
    }

    void MusicComponent::stop() {
        getState().status = MusicStatus::STOPPED;

#if defined(BBOC_CLIENT)
        _music.stop();
#endif
    }

    void MusicComponent::setLoop(bool loop) {
        getState().loop = loop;

#if defined(BBOC_CLIENT)
        _music.setLoop(loop);
#endif
    }

    bool MusicComponent::isLooping() const {
        return getState().loop;
    }

    void MusicComponent::setVolume(double volume) {
        getState().volume = volume;

#if defined(BBOC_CLIENT)
        _music.setVolume(volume);
#endif
    }

    double MusicComponent::getVolume() const {
        return getState().volume;
    }

    MusicStatus MusicComponent::getStatus() const {
        return getState().status;
    }

    void MusicComponent::update(std::shared_ptr<BBOC::Actor>, double) {
        if (!this->_initialized)
            initialize();

#if defined(BBOC_CLIENT)
        _music.setVolume(getVolume());
        _music.setLoop(isLooping());

        if (getStatus() == MusicStatus::PLAYING && _music.getStatus() != sf::Music::Status::Playing) {
            _music.play();
        } else if (getStatus() == MusicStatus::PAUSED && _music.getStatus() != sf::Music::Status::Paused) {
            _music.pause();
        } else if (getStatus() == MusicStatus::STOPPED && _music.getStatus() != sf::Music::Status::Stopped) {
            _music.stop();
        }
#endif
    }

    void MusicComponent::initialize() {
        if (this->_initialized || getState().resource.empty())
            return;

#if defined(BBOC_CLIENT)
        IResource &res = engine->getGame()->getResourceManager().get(this->getState().resource);

        if (!_music.openFromMemory(res.data(), res.size()))
            return;

        _music.setVolume(getVolume());
        _music.setLoop(isLooping());
#endif

        this->_initialized = true;
    }
} // namespace BBOC