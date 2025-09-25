#include "bboc/engine/subsystem/interface/component/SoundComponent.hpp"
#include "bboc/engine/actor/Actor.hpp"
#include "bboc/engine/Engine.hpp"
#include <stdexcept>

namespace BBOC
{
    SoundComponent::SoundComponent(BBOC::UID id) : BBOC::Component(id)
    {
        this->getState().volume = 100;
        this->getState().loop = false;
        this->getState().status = MusicStatus::STOPPED;
    }

    SoundComponent::SoundComponent([[maybe_unused]] const std::string &resource) : SoundComponent()
    {
        this->getState().resource = resource;
        this->initialize();
    }

    void SoundComponent::play()
    {
        this->getState().status = MusicStatus::PLAYING;
#if defined(BBOC_CLIENT)
        _sound.play();
#endif
    }

    void SoundComponent::pause()
    {
        this->getState().status = MusicStatus::PAUSED;
#if defined(BBOC_CLIENT)
        _sound.pause();
#endif
    }

    void SoundComponent::stop()
    {
        this->getState().status = MusicStatus::STOPPED;
#if defined(BBOC_CLIENT)
        _sound.stop();
#endif
    }

    void SoundComponent::setVolume(double volume)
    {
        this->getState().volume = volume;
#if defined(BBOC_CLIENT)
        _sound.setVolume(volume);
#endif
    }

    double SoundComponent::getVolume() const
    {
        return this->getState().volume;
    }

    void SoundComponent::setLoop(bool loop)
    {
        this->getState().loop = loop;

#if defined(BBOC_CLIENT)
        _sound.setLoop(loop);
#endif
    }

    bool SoundComponent::isLooping() const
    {
        return this->getState().loop;
    }

    MusicStatus SoundComponent::getStatus() const
    {
        return this->getState().status;
    }

    void SoundComponent::update([[maybe_unused]] std::shared_ptr<Actor> actor, [[maybe_unused]] double delta)
    {
        initialize();
        setVolume(getVolume());
        setLoop(isLooping());
#if defined(BBOC_CLIENT)
        if (this->getStatus() == MusicStatus::PLAYING && _sound.getStatus() != sf::Sound::Status::Playing) {
            play();
        } else if (getStatus() == MusicStatus::PAUSED && _sound.getStatus() != sf::Sound::Status::Paused) {
            pause();
        } else if (getStatus() == MusicStatus::STOPPED && _sound.getStatus() != sf::Sound::Status::Stopped) {
            stop();
        }
#endif
    }

    void SoundComponent::initialize()
    {
        if (this->_initialized || this->getState().resource.empty())
            return;

#if defined(BBOC_CLIENT)
        IResource &res = engine->getGame()->getResourceManager().get(this->getState().resource);
        if (!_soundbuffer.loadFromMemory(res.data(), res.size()))
            throw std::runtime_error("Failed to load sound file");
        _sound.setBuffer(_soundbuffer);
#endif
        this->_initialized = true;
    }
}
