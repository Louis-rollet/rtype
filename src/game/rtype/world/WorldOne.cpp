#include "bboc/game/rtype/world/WorldOne.hpp"

#include "bboc/game/rtype/world/Background.hpp"

#include "bboc/game/rtype/enemy/dobkeratops/Dobkeratops.hpp"

#include "bboc/game/rtype/enemy/pata-pata/Pata-Pata.hpp"

#include "bboc/game/rtype/enemy/pata-pata/Scant.hpp"

#include <bboc/engine/Engine.hpp>

namespace RType {
    WorldOne::WorldOne(BBOC::UID id) : BBOC::World::World(id) {
    }

    void WorldOne::initialize() {
        #if defined(BBOC_CLIENT)
        this->addActor<Background>();
        #endif
        #if defined(BBOC_SERVER)
        std::shared_ptr<Dobkeratops> dobke = this->addActor<Dobkeratops>().lock();
        dobke->setWorldPosition(BBOC::Vector2d(800., 25.));
        this->addActor<PataPata>().lock()->setWorldPosition(BBOC::Vector2d(300., 100.));
        this->addActor<PataPata>().lock()->setWorldPosition(BBOC::Vector2d(400., 200.));
        this->addActor<Scant>().lock()->setWorldPosition(BBOC::Vector2d(300., 250.));
        this->addActor<PataPata>().lock()->setWorldPosition(BBOC::Vector2d(600., 200.));
        this->addActor<PataPata>().lock()->setWorldPosition(BBOC::Vector2d(700., 100.));
        this->addActor<Scant>().lock()->setWorldPosition(BBOC::Vector2d(600., 250.));
        this->addActor<PataPata>().lock()->setWorldPosition(BBOC::Vector2d(900., 200.));
        this->addActor<PataPata>().lock()->setWorldPosition(BBOC::Vector2d(1000., 100.));
        this->addActor<PataPata>().lock()->setWorldPosition(BBOC::Vector2d(1200., 200.));
        this->addActor<PataPata>().lock()->setWorldPosition(BBOC::Vector2d(1300., 100.));

        this->addActor<PataPata>().lock()->setWorldPosition(BBOC::Vector2d(1500., 200.));
        this->addActor<PataPata>().lock()->setWorldPosition(BBOC::Vector2d(1400., 100.));
        this->addActor<PataPata>().lock()->setWorldPosition(BBOC::Vector2d(1450., 200.));
        this->addActor<PataPata>().lock()->setWorldPosition(BBOC::Vector2d(1400., 100.));
        #endif
    }

    void WorldOne::updateState(double delta) {
        this->_delta += delta;
        if (this->_delta < 200.)
            return;
        this->_delta = 0.;
        #if defined(BBOC_SERVER)
        this->getCamera().setPosition(this->getCamera().getPosition() + BBOC::Vector2d(1., 0.));
        #endif
    }
};
