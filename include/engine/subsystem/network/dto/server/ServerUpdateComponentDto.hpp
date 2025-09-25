#pragma once

#include "bboc/engine/util/UID.hpp"

#include <rfl/Bytestring.hpp>
#include <optional>

namespace BBOC {
    struct ServerUpdateComponentDto {
        UID id;
        UID componentType;
        std::optional<rfl::Bytestring> data;
    };
}
