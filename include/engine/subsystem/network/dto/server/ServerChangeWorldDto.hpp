#pragma once

#include "bboc/engine/util/UID.hpp"

namespace BBOC {
    struct ServerChangeWorldDto {
        UID worldId;
        UID worldType;
    };
}
