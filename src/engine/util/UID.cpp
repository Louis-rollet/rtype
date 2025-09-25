#include "bboc/engine/util/UID.hpp"

#include <random>

namespace BBOC {
    UID randomUID() {
        static std::random_device randomDevice;
        static std::mt19937 generator(randomDevice());
        static std::uniform_int_distribution<UID> distribution;

        return distribution(generator);
    }

    UID fromData(const void *data, std::size_t size) {
        const std::uint8_t *rawData = reinterpret_cast<const std::uint8_t *>(data);
        UID uid = 0;

        for (std::size_t i = 0; i < size; i++) {
            uid ^= rawData[(i - size / 64) % size];
            uid |= (uid << 1) | (uid >> 31);
            uid ^= rawData[(i + size / 64) % size];
            uid <<= 4;
        }

        return uid;
    }
};
