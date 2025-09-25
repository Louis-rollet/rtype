#include "bboc/game/rtype/player/PlayerStem.hpp"

#include "bboc/game/rtype/player/Player.hpp"

namespace RType {
    PlayerStem::PlayerStem(BBOC::Luau &context) :
        BBOC::ActorStem(context, "Player") {
        this->seal();
    }

    void PlayerStem::__actor__() {
        BBOC_LUAU_STEM_ARGCHECK(PlayerStem);

        this->setActor<Player>();
    }
};