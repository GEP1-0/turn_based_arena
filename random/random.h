#ifndef RANDOM_H
#define RANDOM_H

#include <random>
#include <chrono>
#include <cassert>
#include <cstddef>

namespace Random
{
    namespace Seeding
    {
        inline std::mt19937 seed()
        {
            const auto deviceClock{
                std::chrono::steady_clock::now()
                    .time_since_epoch().count()
            };

            std::random_device rd{};

            std::seed_seq ss{
                static_cast<std::random_device::result_type>(deviceClock),
                rd(), rd(), rd(), rd(), rd(), rd(), rd()
            };

            return std::mt19937{ss};
        }
    }

    inline std::mt19937 mt{Seeding::seed()};

    // Generate a random integer between [min, max] (inclusive).
    // Both arguments must have the same type.
    template <typename T>
    T get(T min, T max)
    {
        assert(min <= max && "Invalid random number range");

        return std::uniform_int_distribution<T>{min, max}(mt);
    }

    // Generate a random integer between [min, max] (inclusive).
    // Arguments can have different types.
    // Return type must be explicitly specified.
    // Both arguments must be representable in the return type.
    template <typename R>
    R get(auto min, auto max)
    {
        return get<R>(static_cast<R>(min), static_cast<R>(max));
    }
}

#endif