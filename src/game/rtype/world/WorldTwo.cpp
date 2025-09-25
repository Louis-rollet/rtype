#include "bboc/game/rtype/world/WorldTwo.hpp"

#include "bboc/game/rtype/world/Background.hpp"

#include "bboc/game/rtype/enemy/Baldur.hpp"
#include "bboc/game/rtype/enemy/Wick.hpp"
#include "bboc/game/rtype/enemy/Zoydo.hpp"
#include "bboc/game/rtype/enemy/gomander/Gomander.hpp"

#include <bboc/engine/Engine.hpp>

#include <random>

namespace RType {
    WorldTwo::WorldTwo(BBOC::UID id) : BBOC::World::World(id) {
    }

    void WorldTwo::initialize() {
        #if defined(BBOC_CLIENT)
        this->addActor<Background>();
        #endif
        #if defined(BBOC_SERVER)
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis(58, 198);
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(1320., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(1330., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(1340., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(1580., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(1590., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(1600., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(1700., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(2900., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(2910., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(2920., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(3000., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(4010., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(4020., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(4500., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(4510., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(4520., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(5000., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(5010., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(5020., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(5500., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(5510., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(5520., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(6000., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(6010., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(6020., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(6500., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(6510., dis(gen)));
        this->addActor<Wick>().lock()->setWorldPosition(BBOC::Vector2d(6520., dis(gen)));
        this->addActor<Baldur>().lock()->setWorldPosition(BBOC::Vector2d(345., 190.));
        this->addActor<Baldur>(10, true).lock()->setWorldPosition(BBOC::Vector2d(500., 0.));
        this->addActor<Gomander>().lock()->setWorldPosition(BBOC::Vector2d(1000., 150.));
        #endif
    }

    void WorldTwo::updateState(double delta) {
        this->_delta += delta;
        if (this->_delta < 50.)
            return;
        this->_delta = 0.;
        #if defined(BBOC_SERVER)
        this->getCamera().setPosition(this->getCamera().getPosition() + BBOC::Vector2d(1., 0.));
        #endif
    }
};
