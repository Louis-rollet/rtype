#include "bboc/engine/scripting/stem/component/SoundComponentStem.hpp"

#include "bboc/engine/subsystem/interface/component/SoundComponent.hpp"

#include "bboc/engine/res/ResourceManager.hpp"
#include "bboc/engine/res/IResource.hpp"

#include "bboc/engine/Engine.hpp"

namespace BBOC {
    SoundComponentStem::SoundComponentStem(Luau &context) :
        ComponentStem(context, "SoundComponent") {
        #if defined(BBOC_CLIENT)
        this->map("playSound", &SoundComponentStem::playSound);
        this->map("setVolume", &SoundComponentStem::setVolume);
        this->map("getVolume", &SoundComponentStem::getVolume);
        #endif
        this->seal();
    }

    void SoundComponentStem::__component__() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(SoundComponentStem, std::string_view);

        std::string     name = std::string(std::get<1>(values));

        this->setComponent<SoundComponent>(name);
    }

    #if defined(BBOC_CLIENT)
    int SoundComponentStem::playSound() {
        BBOC_LUAU_STEM_ARGCHECK(SoundComponentStem);

        this->getComponent<SoundComponent>()->play();
        return 0;
    }

    int SoundComponentStem::setVolume() {
        auto values = BBOC_LUAU_STEM_ARGCHECK(SoundComponentStem, double);

        this->getComponent<SoundComponent>()->setVolume(std::get<1>(values));
        return 0;
    }

    int SoundComponentStem::getVolume() {
        BBOC_LUAU_STEM_ARGCHECK(SoundComponentStem);

        this->l().pushDouble(this->getComponent<SoundComponent>()->getVolume());
        return 1;
    }
    #endif
}; // namespace BBOC
