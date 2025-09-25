#pragma once

#include "bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp"
#include "bboc/engine/actor/Actor.hpp"
#include "bboc/engine/math/Vector.hpp"

#include "bboc/engine/res/Resource.hpp"
#include "bboc/game/rtype/Assets.hpp"
#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"
#include "bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp"

#if defined(BBOC_CLIENT)
#include <SFML/Graphics.hpp>

#endif

namespace RType {
    class Player;

    class PowerUp : public BBOC::Actor {
    public:
        PowerUp(BBOC::UID id = 0, int type = 0, BBOC::Vector2d spawnPosition = BBOC::Vector2d(50., 50.));
        ~PowerUp();

        void stickToPlayer(std::weak_ptr<Player> player, bool side);
        void unstick();
        int getType() const { return _type; }

        #if defined(BBOC_SERVER)
        void updateState(double delta) override;
        void collisionEvent(const BBOC::CollisionEvent &event);
        #endif
        void initializeSprite();
        void shootPowerUp();

    private:
        #if defined(BBOC_SERVER)
        void updateStateForcePod(double delta);
        void updateStateShield(double delta);
        void updateStateSpeed(double delta);
        void updateStateDualLasers(double delta);
        void updateStateTurret(double delta);
        void updateStateBouncingLasers(double delta);

        void collisionForcePod(const BBOC::CollisionEvent &event);
        void collisionShield(const BBOC::CollisionEvent &event);
        void collisionSpeed(const BBOC::CollisionEvent &event);
        void collisionDualLasers(const BBOC::CollisionEvent &event);
        void collisionTurret(const BBOC::CollisionEvent &event);
        void collisionBouncingLasers(const BBOC::CollisionEvent &event);
        #endif

        void setSpriteForcePod();
        void setSpriteDualLasers();
        void setSpriteBouncingLasers();
        void setSpriteShield();
        void setSpriteSpeed();
        void setSpriteTurret();

        void shootForcePod();
        void shootShield();
        void shootSpeed();
        void shootDualLasers();
        void shootTurret();
        void shootBouncingLasers();

    private:
        std::weak_ptr<BBOC::AnimatedDrawableComponent> _powerUp;
        std::weak_ptr<BBOC::CollisionBoxComponent> _collisionBox;
        std::weak_ptr<Player> _player;
        bool _isStuck{false};
        bool _isStuckLeft{false};
        bool _isStuckRight{false};
        double _cooldown{500.};
        bool _isCoolingDown{true};
        // Force Pod = 0, Shield = 1, Speed = 2, DualLasers = 3, Turret = 4, BouncingLasers = 5
        int _type{0};
    };
}
