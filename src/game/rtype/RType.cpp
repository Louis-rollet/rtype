#include "bboc/game/rtype/RType.hpp"

#include "bboc/game/rtype/enemy/pata-pata/Pata-Pata.hpp"
#include "bboc/game/rtype/enemy/pata-pata/Scant.hpp"
#include "bboc/game/rtype/enemy/dobkeratops/Dobkeratops.hpp"
#include "bboc/game/rtype/enemy/dobkeratops/DobkeBullet.hpp"
#include "bboc/game/rtype/enemy/dobkeratops/DobkeTail.hpp"
#include "bboc/game/rtype/enemy/gomander/Gomander.hpp"
#include "bboc/game/rtype/enemy/gomander/GomanderBodyPart.hpp"
#include "bboc/game/rtype/enemy/Wick.hpp"
#include "bboc/game/rtype/enemy/Baldur.hpp"
#include "bboc/game/rtype/enemy/Zoydo.hpp"

#include "bboc/game/rtype/player/projectile/PowerUp.hpp"
#include "bboc/game/rtype/player/projectile/Bullet.hpp"
#include "bboc/game/rtype/player/projectile/DualLasers.hpp"
#include "bboc/game/rtype/player/projectile/BouncingLasers.hpp"
#include "bboc/game/rtype/player/projectile/SpeedRounds.hpp"

#include "bboc/game/rtype/world/Background.hpp"

#include "bboc/game/rtype/enemy/EnemyBullet.hpp"

#include "bboc/game/rtype/particle/Explosion.hpp"

#include "bboc/engine/res/ResourceManager.hpp"

#include "bboc/engine/scripting/stem/impl/world/WorldStem.hpp"

#include "bboc/game/rtype/Assets.hpp"

#include "bboc/game/rtype/player/PlayerStem.hpp"

namespace RType {
    BBOC_GAME_SCRIPT(SCRIPT_MAIN, "game/rtype/scripts/main.luau");
    BBOC_GAME_SCRIPT(SCRIPT_WORLDTHREE, "game/rtype/scripts/worldThree/world.luau");
    BBOC_GAME_SCRIPT(SCRIPT_SHIP, "game/rtype/scripts/worldThree/enemies/ship.luau");
    BBOC_GAME_SCRIPT(SCRIPT_DEADSHIP, "game/rtype/scripts/worldThree/enemies/deadship.luau");
    BBOC_GAME_SCRIPT(SCRIPT_PROPULSOR, "game/rtype/scripts/worldThree/enemies/propulsor.luau");
    BBOC_GAME_SCRIPT(SCRIPT_PROPULSORLASER, "game/rtype/scripts/worldThree/enemies/propulsorLaser.luau");
    BBOC_GAME_SCRIPT(SCRIPT_PROPULSORBULLET, "game/rtype/scripts/worldThree/enemies/propulsorBullet.luau");
    BBOC_GAME_SCRIPT(SCRIPT_TURRET, "game/rtype/scripts/worldThree/enemies/turret.luau");
    BBOC_GAME_SCRIPT(SCRIPT_TURRETBULLET, "game/rtype/scripts/worldThree/enemies/turretBullet.luau");
    BBOC_GAME_SCRIPT(SCRIPT_EYE, "game/rtype/scripts/worldThree/enemies/eye.luau");

    RType::RType() :
        BBOC::Game::Game()
    {
        auto &resourceManager = this->getResourceManager();

        resourceManager.put("PLAYER_SPRITESHEET", Assets::PLAYER_SPRITESHEET);
        resourceManager.put("PATAPATA_SPRITESHEET", Assets::PATAPATA_SPRITESHEET);
        resourceManager.put("SCANT_SPRITESHEET", Assets::SCANT_SPRITESHEET);
        resourceManager.put("DOBKERATOPS_SPRITESHEET", Assets::DOBKERATOPS_SPRITESHEET);
        resourceManager.put("WICK_SPRITESHEET", Assets::WICK_SPRITESHEET);
        resourceManager.put("BALDUR_SPRITESHEET", Assets::BALDUR_SPRITESHEET);
        resourceManager.put("ZOYDO_SPRITESHEET", Assets::ZOYDO_SPRITESHEET);
        resourceManager.put("BASIC_POWERUP_SPRITESHEET", Assets::BASIC_POWERUP_SPRITESHEET);
        resourceManager.put("EXPLOSION_SPRITESHEET", Assets::EXPLOSION_SPRITESHEET);
        resourceManager.put("SHIP_SPRITESHEET", Assets::SHIP_SPRITESHEET);
        resourceManager.put("GOMANDER_SNAKE", Assets::GOMANDER_SNAKE);
        resourceManager.put("GOMANDER", Assets::GOMANDER);
        resourceManager.put("DUAL_LASERS_SPRITESHEET", Assets::DUAL_LASERS_SPRITESHEET);
        resourceManager.put("BOUNCING_LASERS_SPRITESHEET", Assets::BOUNCING_LASERS_SPRITESHEET);
        resourceManager.put("DUAL_LASERS_BULLET_SPRITESHEET", Assets::DUAL_LASERS_BULLET_SPRITESHEET);
        resourceManager.put("BOUNCING_LASERS_BULLET_SPRITESHEET", Assets::BOUNCING_LASERS_BULLET_SPRITESHEET);
        resourceManager.put("SPEED_ROUNDS_SPRITESHEET", Assets::SPEED_ROUNDS_SPRITESHEET);
        resourceManager.put("SPEED_ROUNDS_BULLET_SPRITESHEET", Assets::SPEED_ROUNDS_BULLET_SPRITESHEET);
        resourceManager.put("LIVES", Assets::LIVES);
        resourceManager.put("BACKGROUND_BACK", Assets::BACKGROUND_BACK);
        resourceManager.put("BACKGROUND_HUGE_PLANET", Assets::BACKGROUND_HUGE_PLANET);
        resourceManager.put("BACKGROUND_STARS", Assets::BACKGROUND_STARS);
        resourceManager.put("BACKGROUND_PLANET_ICE", Assets::BACKGROUND_PLANET_ICE);
        resourceManager.put("BACKGROUND_PLANET_LAVA", Assets::BACKGROUND_PLANET_LAVA);
        resourceManager.put("BACKGROUND_PLANET_BAREN", Assets::BACKGROUND_PLANET_BAREN);
        resourceManager.put("BACKGROUND_PLANET_EARTH", Assets::BACKGROUND_PLANET_EARTH);
        resourceManager.put("BACKGROUND_BLACK_HOLE", Assets::BACKGROUND_BLACK_HOLE);
        resourceManager.put("THEME_MUSIC", Assets::THEME_MUSIC);
        resourceManager.put("SHOOT_SFX", Assets::SHOOT_SFX);
        resourceManager.put("RETRO_FONT", Assets::RETRO_FONT);
    }

    void RType::initialize() {
        {
            auto &actorFactory = BBOC::engine->getActorFactory();

            actorFactory.registerClass<BBOC::Actor>();
            actorFactory.registerClass<Lives>();
            actorFactory.registerClass<PowerUp>();
            actorFactory.registerClass<Player>();
            actorFactory.registerClass<Bullet>();
            actorFactory.registerClass<DualLasers>();
            actorFactory.registerClass<BouncingLasers>();
            actorFactory.registerClass<SpeedRounds>();
            actorFactory.registerClass<PataPata>();
            actorFactory.registerClass<Background>();
            actorFactory.registerClass<EnemyBullet>();
            actorFactory.registerClass<Scant>();
            actorFactory.registerClass<Dobkeratops>();
            actorFactory.registerClass<DobkeBullet>();
            actorFactory.registerClass<DobkeTail>();
            actorFactory.registerClass<GomanderBodyPart>();
            actorFactory.registerClass<Gomander>();
            actorFactory.registerClass<Wick>();
            actorFactory.registerClass<Baldur>();
            actorFactory.registerClass<Explosion>();
            actorFactory.registerClass<Zoydo>();
        }

        {
            auto &worldFactory = BBOC::engine->getWorldFactory();

            worldFactory.registerClass<WorldOne>();
            worldFactory.registerClass<WorldTwo>();

            #if defined(BBOC_SERVER)
            this->_worlds.push_back(this->addWorld<WorldOne>());
            this->_worlds.push_back(this->addWorld<WorldTwo>());
            #endif
        }

        #if defined(BBOC_SERVER)
        {
            this->setActiveWorld(this->_worlds[_worldIndex]);

            auto netSystem = BBOC::engine->getSubsystem<BBOC::NetworkSubsystem>();
            auto &netEventBus = netSystem->getEventBus();

            netEventBus.subscribe<BBOC::NetworkClientConnectedEvent>(this, &RType::createPlayer);
            netEventBus.subscribe<BBOC::NetworkClientDisconnectedEvent>(this, &RType::deletePlayer);

            _lives_gc = _worlds[_worldIndex].lock()->addActor<Lives>();
            // std::shared_ptr<Scant> scant = _worlds[_worldIndex].lock()->addActor<Scant>().lock();
            // if (scant) {
            //     scant->setWorldPosition(BBOC::Vector2d(400., 50.));
            // }
            // std::shared_ptr<Wick> wick = _worlds[_worldIndex].lock()->addActor<Wick>().lock();
            // if (wick) {
            //     wick->setWorldPosition(BBOC::Vector2d(600., 150.));
            // }
            // std::shared_ptr<Baldur> baldur = _playgroundWorld.lock()->addActor<Baldur>().lock();
            // if (baldur) {
            //     baldur->setWorldPosition(BBOC::Vector2d(400., 150.));
            // }
        }
        #endif

    #if defined(BBOC_SERVER)
        this->runScript(SCRIPT_EYE);
        this->runScript(SCRIPT_TURRETBULLET);
        this->runScript(SCRIPT_TURRET);
        this->runScript(SCRIPT_PROPULSORBULLET);
        this->runScript(SCRIPT_PROPULSORLASER);
        this->runScript(SCRIPT_PROPULSOR);
        this->runScript(SCRIPT_DEADSHIP);
        this->runScript(SCRIPT_SHIP);
        this->runScript(SCRIPT_WORLDTHREE);
        this->runScript(SCRIPT_MAIN);

        this->_worlds.push_back(this->getGlobalObject<BBOC::WorldStem>("worldThree").getWorld());
        BBOC::engine->getGame()->getEventTranslator().map<ChangeWorldEvent>();
        BBOC::engine->getEventBus().subscribe<ChangeWorldEvent>(this, &RType::changeWorldEvent);

        for (std::size_t i = 1; i < _worlds.size(); i++) {
            _worlds[i].lock()->addActor<Lives>(_lives_gc.lock());
        }
    #endif
    }

    void RType::changeWorldEvent([[maybe_unused]] const ChangeWorldEvent &event) {
        #if defined(BBOC_SERVER)
        if (static_cast<std::vector<std::weak_ptr<BBOC::World>>::size_type>(event.worldIndex) < this->_worlds.size()) {
            for (auto &player : _players) {
                auto powerup = player.second.lock()->getPowerUp();
                if (!powerup.expired()) {
                    powerup.lock()->unstick();
                }
                player.second.lock()->setHasPowerUp(false);
            }
            this->setActiveWorld(_worlds[event.worldIndex]);
            this->_worldIndex = event.worldIndex;
            // if (this->_worldIndex == 2) {
            //     this->_worlds[event.worldIndex].lock()->addActor<PowerUp>(0, 2, BBOC::Vector2d(200., 50.));
            // }
        }
        #endif
    }

    void RType::end() {
        BBOC::engine->getSubsystem<BBOC::NetworkSubsystem>()->getEventBus()
            .unsubscribe(this);
    }

    #if defined(BBOC_SERVER)
    void RType::updateState(double delta) {
        this->_delta += delta;

        if (this->_delta > 2000.){
            this->_delta = 0.;
        }
    }

    void RType::createPlayer(const BBOC::NetworkClientConnectedEvent &event) {
        const BBOC::Connection &connection = event.connection;

        std::weak_ptr<Player> player = _worlds[_worldIndex].lock()->addActor<Player>(0, connection.id);
        auto playerPtr = player.lock();
        if (playerPtr) {
            playerPtr->setGlobalCounterLives(_lives_gc);
        }
        _players[connection.id] = player;
        for (std::size_t i = 1; i < _worlds.size(); i++) {
            _worlds[i].lock()->addActor<Player>(_players[connection.id].lock());
        }
    }


    void RType::deletePlayer(const BBOC::NetworkClientDisconnectedEvent &event) {
        const BBOC::Connection &connection = event.connection;
    
        if (!_players[connection.id].expired()){
            this->_worlds[_worldIndex].lock()->deleteActor(_players[connection.id].lock()->getUID());
        }
        for (std::vector<std::weak_ptr<BBOC::World>>::size_type i = 1; i < _worlds.size(); i++) {
            _worlds[i].lock()->deleteActor(_players[connection.id].lock()->getUID());
        }
        _players.erase(connection.id);
    }
    #endif
};
