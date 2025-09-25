#pragma once

#include "bboc/engine/component/Component.hpp"
#include "bboc/engine/res/Resource.hpp"

#include "bboc/engine/subsystem/network/component/SynchronizedObject.hpp"
#include "bboc/engine/subsystem/interface/component/dto/SoundDto.hpp"

#if defined(BBOC_CLIENT)
#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#endif

namespace BBOC {
    class SoundComponent : public Component, public SynchronizedObject<SoundDto> {
    public:
        SoundComponent(UID id = randomUID());
        SoundComponent(const std::string &resource);

        void play();
        void pause();
        void stop();

        void setVolume(double volume);
        double getVolume() const;

        void setLoop(bool loop);
        bool isLooping() const;

        MusicStatus getStatus() const;
    private:
        void update(std::shared_ptr<Actor>, double) override;
        void initialize();

        bool _initialized = false;

#if defined(BBOC_CLIENT)
        sf::Sound _sound;
        sf::SoundBuffer _soundbuffer;
#endif
    };
}
