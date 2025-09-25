#pragma once

#include <functional>
#include <unordered_map>
#include <vector>
#include <typeinfo>
#include <algorithm>

#include "bboc/engine/util/UID.hpp"

#include "bboc/engine/actor/Actor.hpp"
#include "bboc/engine/world/World.hpp"
#include "bboc/engine/component/Component.hpp"

namespace BBOC
{
    template<class T>
    class Factory
    {
        using Constructor = std::function<T *(std::uint32_t)>;
    public:
        class Exception : public std::exception
        {
        public:
            Exception(const std::string &message) : _message(message)
            {}

            const char *what() const noexcept override
            {
                return _message.c_str();
            }

        private:
            std::string _message;
        };

        template<class O, std::enable_if_t<std::is_base_of_v<T, O>, int> = 0>
        void registerClass()
        {
            std::size_t typeHash = typeid(O).hash_code();
            if (_constructors.find(typeHash) != _constructors.end())
                return;

            _ids.push_back(typeHash);
            _constructors[typeHash] = [](UID id) { return new O(id); };
        }

        template<class O, std::enable_if_t<std::is_base_of_v<T, O>, int> = 0>
        void registerDefault() {
            registerClass<O>();
            _defaultUID = _ids.size() - 1;
        }

        T *createFromType(std::size_t typeHash, UID id)
        {
            if (_constructors.find(typeHash) == _constructors.end())
                return nullptr;

            return _constructors[typeHash](id);
        }

        T *createFromId(UID type, UID id)
        {
            if (type >= _ids.size())
                return nullptr;

            return createFromType(_ids[type], id);
        }

        UID getIdFromType(const std::type_info &type)
        {
            UID typeHash = type.hash_code();
            auto it = std::find(_ids.begin(), _ids.end(), typeHash);
            if (it == _ids.end()) {
                if (_defaultUID == (UID) -1)
                    throw Exception("Type not found");
                return _defaultUID;
            }

            long dist = std::distance(_ids.begin(), it);
            if (dist == -1) {
                if (_defaultUID == (UID) -1)
                    throw Exception("Type not found");
                return _defaultUID;
            }
            return dist;
        }

        template<class O, std::enable_if_t<std::is_base_of_v<T, O>, int> = 0>
        UID getIdFromType()
        {
            return getIdFromType(typeid(O));
        }

    private:
        std::unordered_map<UID, Constructor> _constructors;
        std::vector<UID> _ids;
        UID _defaultUID = (UID) -1;
    };

    using ActorFactory = Factory<Actor>;
    using WorldFactory = Factory<World>;
    using ComponentFactory = Factory<Component>;
} // BBOC
