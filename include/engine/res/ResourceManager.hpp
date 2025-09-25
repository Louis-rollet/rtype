#pragma once

#include "bboc/engine/res/IResource.hpp"

#include <unordered_map>
#include <string>

namespace BBOC {
    class ResourceManager {
    public:
        void put(const std::string& name, IResource &resource);
        [[nodiscard]] IResource & get(const std::string &name) const;

    private:
        std::unordered_map<std::string, IResource &> resources;
    };
}
