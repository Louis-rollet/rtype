#pragma once

#include <string>

#include "bboc/engine/subsystem/interface/DaltonismMode.hpp"

namespace BBOC
{
    struct Arguments
    {
#if defined(BBOC_CLIENT)
        std::string ip = "127.0.0.1";
#endif
        int port = 6666;
#if defined(BBOC_CLIENT)
        DaltonismMode daltonismMode = DaltonismMode::NONE;
#endif
        int refreshRate =
        #if defined(BBOC_CLIENT)
            1;
        #else
            60;
        #endif
    };
}
