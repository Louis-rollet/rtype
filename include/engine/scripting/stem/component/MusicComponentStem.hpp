#pragma once

#include "bboc/engine/scripting/stem/impl/component/ComponentStem.hpp"

namespace BBOC {
    class MusicComponentStem : public ComponentStem<MusicComponentStem> {
    public:
        MusicComponentStem(Luau &context);

    protected:
        void __component__() override;
    
    private:
        int play();
        int pause();
        int stop();

        int setLoop();
        int isLooping();

        int setVolume();
        int getVolume();
        int getStatus();
    };
}; // namespace BBOC
