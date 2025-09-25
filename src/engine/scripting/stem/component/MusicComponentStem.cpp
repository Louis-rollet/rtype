#include "bboc/engine/scripting/stem/component/MusicComponentStem.hpp"

#include "bboc/engine/res/ResourceManager.hpp"
#include "bboc/engine/res/IResource.hpp"

#include "bboc/engine/Engine.hpp"

#include "bboc/engine/subsystem/interface/component/MusicComponent.hpp"
#include "bboc/engine/subsystem/interface/MusicStatus.hpp"

namespace BBOC {
    MusicComponentStem::MusicComponentStem(Luau &context) :
        ComponentStem(context, "MusicComponent") {
        #if defined(BBOC_CLIENT)
        this->map("play", &MusicComponentStem::play);
        this->map("pause", &MusicComponentStem::pause);
        this->map("stop", &MusicComponentStem::stop);
        this->map("setLoop", &MusicComponentStem::setLoop);
        this->map("isLooping", &MusicComponentStem::isLooping);
        this->map("setVolume", &MusicComponentStem::setVolume);
        this->map("getVolume", &MusicComponentStem::getVolume);
        this->map("getStatus", &MusicComponentStem::getStatus);
        #endif
        this->seal();
    }

    void MusicComponentStem::__component__() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(MusicComponentStem, std::string_view);

        std::string     name     = std::string(std::get<1>(values));

        this->setComponent<MusicComponent>(name);
    }

    #if defined(BBOC_CLIENT)
    int MusicComponentStem::play() {
        BBOC_LUAU_STEM_ARGCHECK(MusicComponentStem);
        getComponent<MusicComponent>()->play();
        return 0;
    }

    int MusicComponentStem::pause() {
        BBOC_LUAU_STEM_ARGCHECK(MusicComponentStem);
        getComponent<MusicComponent>()->pause();
        return 0;
    }

    int MusicComponentStem::stop() {
        BBOC_LUAU_STEM_ARGCHECK(MusicComponentStem);
        getComponent<MusicComponent>()->stop();
        return 0;
    }

    int MusicComponentStem::setLoop() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(MusicComponentStem, bool);

        getComponent<MusicComponent>()->setLoop(std::get<1>(values));
        return 0;
    }

    int MusicComponentStem::isLooping() {
        BBOC_LUAU_STEM_ARGCHECK(MusicComponentStem);
        this->l().pushBoolean(getComponent<MusicComponent>()->isLooping());
        return 1;
    }

    int MusicComponentStem::setVolume() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(MusicComponentStem, double);

        getComponent<MusicComponent>()->setVolume(std::get<1>(values));
        return 0;
    }

    int MusicComponentStem::getVolume() {
        BBOC_LUAU_STEM_ARGCHECK(MusicComponentStem);
        this->l().pushDouble(getComponent<MusicComponent>()->getVolume());
        return 1;
    }

    int MusicComponentStem::getStatus() {
        BBOC_LUAU_STEM_ARGCHECK(MusicComponentStem);
        switch (getComponent<MusicComponent>()->getStatus()) {
            case MusicStatus::STOPPED:
                this->l().pushString("Stopped");
                break;
            case MusicStatus::PAUSED:
                this->l().pushString("Paused");
                break;
            case MusicStatus::PLAYING:
                this->l().pushString("Playing");
                break;
            default:
                this->l().pushString("Unknown");
                break;
        }
        return 1;
    }
    #endif
};
