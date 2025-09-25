#pragma once

#include <memory>

namespace BBOC {
    template<typename T,
             std::enable_if_t<std::is_default_constructible_v<T>, int> = 0>
    class Singleton {
    private:
        void ensure() {
            // This method is called to ensure that the instance is created before it is used
            // This also implies that if a singleton is never used, it is never created

            if (this->_instance)
                return;

            this->_instance = std::make_unique<T>();
        }

    public:
        T * operator->() {
            this->ensure();
            return this->_instance.get();
        }

        const T * operator->() const {
            this->ensure();
            return this->_instance.get();
        }

    private:
        std::unique_ptr<T> _instance;
    };
};
