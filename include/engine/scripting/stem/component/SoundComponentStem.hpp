#pragma once

#include "bboc/engine/scripting/stem/impl/component/ComponentStem.hpp"

namespace BBOC {
    class SoundComponentStem : public ComponentStem<SoundComponentStem> {
    public:
        SoundComponentStem(Luau &context);

    private:
        void __component__() override;

        #if defined(BBOC_CLIENT)
        int playSound();
        int setVolume();
        int getVolume();
        #endif
    };
}; // namespace BBOC
