#include "bboc/game/rtype/Assets.hpp"

#include "bboc/engine/res/ResourceManager.hpp"

namespace RType {
    // Spritesheets :
    BBOC_RESOURCE(Assets, PLAYER_SPRITESHEET, "game/rtype/images/spritesheets/player/player.png");
    BBOC_RESOURCE(Assets, PATAPATA_SPRITESHEET, "game/rtype/images/spritesheets/enemies/level1/patapata.png");
    BBOC_RESOURCE(Assets, WICK_SPRITESHEET, "game/rtype/images/spritesheets/enemies/level2/wick.png");
    BBOC_RESOURCE(Assets, BALDUR_SPRITESHEET, "game/rtype/images/spritesheets/enemies/level2/baldur.png");
    BBOC_RESOURCE(Assets, ZOYDO_SPRITESHEET, "game/rtype/images/spritesheets/enemies/level2/zoydo.png");
    BBOC_RESOURCE(Assets, SCANT_SPRITESHEET, "game/rtype/images/spritesheets/enemies/level1/scant.png");
    BBOC_RESOURCE(Assets, BASIC_POWERUP_SPRITESHEET, "game/rtype/images/spritesheets/particles/basic_powerup_24_24.png");
    BBOC_RESOURCE(Assets, DUAL_LASERS_SPRITESHEET, "game/rtype/images/spritesheets/particles/turrets_32_28.png");
    BBOC_RESOURCE(Assets, BOUNCING_LASERS_SPRITESHEET, "game/rtype/images/spritesheets/particles/mega_turret_42_32.png");
    BBOC_RESOURCE(Assets, DUAL_LASERS_BULLET_SPRITESHEET, "game/rtype/images/spritesheets/particles/dual_lasers_72_64.png");
    BBOC_RESOURCE(Assets, BOUNCING_LASERS_BULLET_SPRITESHEET, "game/rtype/images/spritesheets/particles/bouncing_lasers_20_20.png");
    BBOC_RESOURCE(Assets, SPEED_ROUNDS_SPRITESHEET, "game/rtype/images/spritesheets/particles/turrets_invert_32_28.png");
    BBOC_RESOURCE(Assets, SPEED_ROUNDS_BULLET_SPRITESHEET, "game/rtype/images/spritesheets/particles/little_boom_rocket_20_20.png");
    BBOC_RESOURCE(Assets, DOBKERATOPS_SPRITESHEET, "game/rtype/images/spritesheets/bosses/r-typesheet30.png");
    BBOC_RESOURCE(Assets, EXPLOSION_SPRITESHEET, "game/rtype/images/spritesheets/particles/explosions_boss.png");
    BBOC_RESOURCE(Assets, SHIP_SPRITESHEET, "game/rtype/images/spritesheets/bosses/r-typesheet37.png");
    BBOC_RESOURCE(Assets, GOMANDER_SNAKE, "game/rtype/images/spritesheets/bosses/gomander_snake_34_34.png");
    BBOC_RESOURCE(Assets, GOMANDER, "game/rtype/images/spritesheets/bosses/gomander_main_260_143.png");

    // Images :
    BBOC_RESOURCE(Assets, LIVES, "game/rtype/images/ui/ui-lives.png");
    BBOC_RESOURCE(Assets, BACKGROUND_BACK, "game/rtype/images/background/bg-back.png");
    BBOC_RESOURCE(Assets, BACKGROUND_HUGE_PLANET, "game/rtype/images/background/bg-planets.png");
    BBOC_RESOURCE(Assets, BACKGROUND_STARS, "game/rtype/images/background/bg-stars.png");
    BBOC_RESOURCE(Assets, BACKGROUND_PLANET_ICE, "game/rtype/images/background/planets/bg-ice.png");
    BBOC_RESOURCE(Assets, BACKGROUND_PLANET_LAVA, "game/rtype/images/background/planets/bg-lava.png");
    BBOC_RESOURCE(Assets, BACKGROUND_PLANET_BAREN, "game/rtype/images/background/planets/bg-baren.png");
    BBOC_RESOURCE(Assets, BACKGROUND_PLANET_EARTH, "game/rtype/images/background/planets/bg-earth.png");
    BBOC_RESOURCE(Assets, BACKGROUND_BLACK_HOLE, "game/rtype/images/background/planets/bg-blackhole.png");
    // Musics :
    BBOC_RESOURCE(Assets, THEME_MUSIC, "game/rtype/audio/music/theme.ogg");
    // SFX :
    BBOC_RESOURCE(Assets, SHOOT_SFX, "game/rtype/audio/sfx/shoot/shoot1.wav");
    // Fonts :
    BBOC_RESOURCE(Assets, RETRO_FONT, "game/rtype/fonts/retro.ttf");
};
