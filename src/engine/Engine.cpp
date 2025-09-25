#include "bboc/engine/Engine.hpp"

#include "bboc/engine/event/EngineStartEvent.hpp"
#include "bboc/engine/event/EngineStopEvent.hpp"

#include "bboc/engine/util/SignalManager.hpp"
#include "bboc/engine/util/ArgsParser.hpp"

#include "bboc/engine/subsystem/SubsystemManager.hpp"

#include <spdlog/spdlog.h>

// Subsystems

#if defined(BBOC_CLIENT)
#include "bboc/engine/subsystem/interface/InterfaceSubsystem.hpp"
#endif

#include "bboc/engine/subsystem/network/NetworkSubsystem.hpp"

#if defined(BBOC_SERVER)
#include "bboc/engine/subsystem/physics/PhysicsSubsystem.hpp"
#endif

#include "bboc/engine/subsystem/network/component/SynchronizedComponent.hpp"
#include "bboc/engine/subsystem/interface/component/DrawableComponent.hpp"
#include "bboc/engine/subsystem/interface/component/AnimatedDrawableComponent.hpp"
#include "bboc/engine/subsystem/interface/component/MusicComponent.hpp"
#include "bboc/engine/subsystem/interface/component/SoundComponent.hpp"
#include "bboc/engine/subsystem/interface/component/TextComponent.hpp"
#include "bboc/engine/subsystem/physics/component/PhysicsComponent.hpp"
#include "bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp"

namespace BBOC {
    Engine::Engine() {
        #if defined(BBOC_VERBOSE_LOGS)
        spdlog::set_level(spdlog::level::trace);
        SPDLOG_TRACE("Debug mode is enabled, all logs will be shown!");
        #endif

        std::function<void(int)> handler = [](int signal) {
            SPDLOG_INFO("Received signal {}", signal);
            BBOC::engine->stop();
        };

        std::function<void(int)> otherHandler = [](int) {
            std::exit(0);
        };

        BBOC::signalManager->registerHandler(SIGINT, handler);
    }

    void Engine::initialize() {
        // Add your subsystems here

        #if defined(BBOC_CLIENT)
        this->_subsystemManager.add<InterfaceSubsystem>();
        #endif

        this->_subsystemManager.add<NetworkSubsystem>();

        #if defined(BBOC_SERVER)
        this->_subsystemManager.add<PhysicsSubsystem>();
        #endif

        // Register components here

        this->_componentFactory.registerClass<DrawableComponent>();
        this->_componentFactory.registerClass<AnimatedDrawableComponent>();
        this->_componentFactory.registerClass<MusicComponent>();
        this->_componentFactory.registerClass<SoundComponent>();
        this->_componentFactory.registerClass<TextComponent>();
        this->_componentFactory.registerClass<PhysicsComponent>();
        this->_componentFactory.registerClass<CollisionBoxComponent>();

        this->_actorFactory.registerDefault<Actor>();
        this->_worldFactory.registerDefault<World>();
    }

    void Engine::loop() {
        double delta = 0.0;

        this->_subsystemManager.start();

        this->_game->initialize();

        while (this->_running) {
            this->_clock.start();
            this->_game->update(delta);
            this->_subsystemManager.cycle();
            this->_eventBus.process();
            this->_clock.stop();

            delta = this->_clock.getTargetCycleTime() +
                    std::max(0.0, this->_clock.getDelta() - this->_clock.getTargetCycleTime());

            if (this->_clock.wait())
                SPDLOG_WARN("Engine is above budget of {:.{}f}ms by {:.{}f}ms",
                            this->_clock.getTargetCycleTime(), 2,
                            this->_clock.getDelta(), 2);

            this->_clock.reset();
        }

        // Process one last time so that e.g. subsystems have their `EngineStopEvent` handles processed
        this->_eventBus.process();
        this->_subsystemManager.stop();
    }

    bool Engine::handleArgs(int argc, char **argv)
    {
        ArgsParser parser;
#if defined(BBOC_CLIENT)
        parser.addArgument("-a", "--address", "Server address", 1, [this](const std::vector<std::string> &args) {
            this->_arguments.ip = args[0];
        }, false);

        parser.addArgument("-c", "--colorblindness",
                           "Daltonism mode (protanopia, deuteranopia, tritanopia, achromatopsia)", 1,
                           [this](const std::vector<std::string> &args) {
            std::string mode = args[0];
            std::transform(mode.begin(), mode.end(), mode.begin(),
                [](unsigned char c){ return std::tolower(c); });

            if (mode == "protanopia")
                this->_arguments.daltonismMode = DaltonismMode::PROTANOPIA;
            else if (mode == "deuteranopia")
                this->_arguments.daltonismMode = DaltonismMode::DEUTERANOPIA;
            else if (mode == "tritanopia")
                this->_arguments.daltonismMode = DaltonismMode::TRITANOPIA;
            else if (mode == "achromatopsia")
                this->_arguments.daltonismMode = DaltonismMode::ACHROMATOPSIA;
            else
                SPDLOG_WARN("Invalid colorblindness mode: {}", mode);
        }, false);
#endif

        parser.addArgument("-p", "--port", "Server port", 1, [this](const std::vector<std::string> &args) {
            int port = std::stoi(args[0]);
            this->_arguments.port = port;
        }, false);

        parser.addArgument("-v", "--verbose", "Enable verbose logging", 0, [](const std::vector<std::string> &) {
            spdlog::set_level(spdlog::level::trace);
            SPDLOG_TRACE("Debug mode is enabled, all logs will be shown!");
        }, false);

        parser.addArgument("-r", "--refresh-rate", "Network refresh rate (fps)", 1,
                           [this](const std::vector<std::string> &args) {
            int rate = std::stoi(args[0]);
            this->_arguments.refreshRate = rate;
        }, false);

        return parser.parseArguments(argc, argv);
    }

    int Engine::run(int argc, char *argv[]) {
        if (this->_running)
            throw std::runtime_error("Engine is already running");
        else if (this->_game == nullptr)
            throw std::runtime_error("No game has been set");

        if (!this->handleArgs(argc, argv)) {
            this->_game.reset();
            return 1;
        }

        this->initialize();

        SPDLOG_INFO("BBOC has just started. Welcome aboard!");

        this->_eventBus.emit<EngineStartEvent>();

        this->_running = true;
        this->_thread = std::thread(&Engine::loop, this);
        this->_thread.join();
        
        SPDLOG_DEBUG("The main thread has ended its execution");
        
        this->_game.reset();
        SPDLOG_DEBUG("The game instance has been deleted");

        return 0;
    }

    void Engine::stop() {
        if (!this->_running)
            throw std::runtime_error("Engine is not running");

        SPDLOG_DEBUG("Engine stop request has been received");
        this->_eventBus.emit<EngineStopEvent>();

        this->_running = false;
    }

    void Engine::setGame(std::shared_ptr<Game> &&game) {
        if (this->_game != nullptr)
            this->_game->end();

        this->_game = std::move(game);
    }

    std::shared_ptr<Game> Engine::getGame()
    {
        return this->_game;
    }

    Singleton<Engine> engine;
}
