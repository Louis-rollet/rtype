#pragma once

#include "bboc/engine/scripting/Luau.hpp"

namespace BBOC {
    class LuauInstanceSet final {
    private:
        static constexpr char INSTANCE_SET_TABLE[] = "instance_set_table";

    public:
        LuauInstanceSet(Luau &context);

    private:
        void getTable();

    public:
        bool hasObject(void *ptr);
        void getObject(void *ptr);
        void setObject(void *ptr);
        void resetObject(void *ptr);

        template<typename T>
        void getObject(T *ptr) { this->getObject(static_cast<void *>(ptr)); }
        template<typename T>
        void getObject(T &ptr) { this->getObject(&ptr); }

        template<typename T>
        bool hasObject(T *ptr) { return this->hasObject(static_cast<void *>(ptr)); }
        template<typename T>
        bool hasObject(T &ptr) { return this->hasObject(&ptr); }

        template<typename T>
        void setObject(T *ptr) { this->setObject(static_cast<void *>(ptr)); }
        template<typename T>
        void setObject(T &ptr) { this->setObject(&ptr); }
    private:
        Luau &_context;
        std::unordered_map<void *, int> _instances;
    };
};
