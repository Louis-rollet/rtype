#include "bboc/engine/res/ResourceManager.hpp"

namespace BBOC {
    void ResourceManager::put(const std::string& name, IResource &resource) {
        resources.emplace(name, resource);
    }

    [[nodiscard]] IResource & ResourceManager::get(const std::string &name) const {
        return resources.at(name);
    }
};
