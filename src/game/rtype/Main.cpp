#include <bboc/engine/Engine.hpp>

#include "bboc/game/rtype/RType.hpp"

int main(int argc, char *argv[]) {
    BBOC::engine->setGame<RType::RType>();
    BBOC::engine->run(argc, argv);
}
