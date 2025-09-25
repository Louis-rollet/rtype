#pragma once

#include "bboc/engine/subsystem/network/component/RawSerializableObject.hpp"

#include <bson/bson.h>

#include <vector>

namespace BBOC
{
    template <typename T>
    class SynchronizedObject : public RawSerializableObject
    {
        friend class NetworkSubsystem;
    protected:
        explicit SynchronizedObject(T &&value) : _value(std::move(value)) {}

        template<typename ...Args>
        explicit SynchronizedObject(Args &&...args) : _value(std::forward<Args>(args)...) {}

        T &getState() { return _value; }
        const T &getState() const { return _value; }

        void setState(const T &value) { _value = value; }

        [[nodiscard]] rfl::Bytestring serialize() const override
        {
            auto buffer = rfl::bson::to_buffer(_value);
            rfl::Bytestring bs(reinterpret_cast<const std::byte*>(buffer.first), buffer.second);
            ::bson_free(buffer.first);
            return bs;
        }

        void deserialize(const rfl::Bytestring &data) override
        {
            rfl::Result<T> result = rfl::bson::read<T>(reinterpret_cast<const char*>(data.data()), data.size());
            if (!result)
                return;

            _value = result.value();
        }

    private:
        T _value;
    };
} // BBOC
