#pragma once

#include "bboc/engine/component/Component.hpp"

#include "bboc/engine/subsystem/network/component/SynchronizedObject.hpp"
#include "bboc/engine/subsystem/interface/component/dto/MusicDto.hpp"
#include "bboc/engine/subsystem/interface/MusicStatus.hpp"
#include "bboc/engine/res/Resource.hpp"

#if defined(BBOC_CLIENT)
#include <SFML/Audio/Music.hpp>
#endif

namespace BBOC {
    class MusicComponent : public Component, public SynchronizedObject<MusicDto> {
    public:
        MusicComponent(UID id = randomUID());
        MusicComponent(const std::string &resource);

        void play();
        void pause();
        void stop();

        void setLoop(bool loop);
        bool isLooping() const;

        void              setVolume(double volume);
        double            getVolume() const;
        MusicStatus       getStatus() const;

    private:
        void update(std::shared_ptr<Actor>, double) override;
        void initialize();

        bool _initialized = false;

#if defined(BBOC_CLIENT)
        sf::Music _music;
#endif
    };
} // namespace BBOC
