#pragma once

#include <format>
#include <array>
#include <iostream>

namespace BBOC
{
    template<typename T, int N>
    struct Tuple
    {
        std::array<T, N> values;

        Tuple(std::array<T, N> values)
            : values(std::move(values))
        {}

        template<typename... Args>
        Tuple(T first, Args&&... args) :
            values{first, args...}
        {}

        Tuple(T value)
        {
            std::fill(values.begin(), values.end(), value);
        }

        Tuple()
            : Tuple(0)
        {}

        template<typename U>
        Tuple(Tuple<U, N> other)
        {
            for (int i = 0; i < N; i++)
                this->values.at(i) = static_cast<T>(other.values.at(i));
        }

        Tuple<T, N> operator+(const Tuple<T, N> &other) const
        {
            Tuple<T, N> result;

            for (int i = 0; i < N; i++)
                result.values.at(i) = this->values.at(i) + other.values.at(i);

            return result;
        }

        Tuple<T, N> operator-(const Tuple<T, N> &other) const
        {
            Tuple<T, N> result;

            for (int i = 0; i < N; i++)
                result.values.at(i) = this->values.at(i) - other.values.at(i);

            return result;
        }

        Tuple<T, N> operator*(const Tuple<T, N> &other) const
        {
            Tuple<T, N> result;

            for (int i = 0; i < N; i++)
                result.values.at(i) = this->values.at(i) * other.values.at(i);

            return result;
        }

        Tuple<T, N> operator/(const Tuple<T, N> &other) const
        {
            Tuple<T, N> result;

            for (int i = 0; i < N; i++)
                result.values.at(i) = this->values.at(i) / other.values.at(i);

            return result;
        }

        Tuple<T, N> operator*(T scalar) const
        {
            Tuple<T, N> result;

            for (int i = 0; i < N; i++)
                result.values.at(i) = this->values.at(i) * scalar;

            return result;
        }

        Tuple<T, N> operator/(T scalar) const
        {
            Tuple<T, N> result;

            for (int i = 0; i < N; i++)
                result.values.at(i) = this->values.at(i) / scalar;

            return result;
        }

        void operator+=(const Tuple<T, N> &other)
        {
            for (int i = 0; i < N; i++)
                this->values.at(i) += other.values.at(i);
        }

        void operator-=(const Tuple<T, N> &other)
        {
            for (int i = 0; i < N; i++)
                this->values.at(i) -= other.values.at(i);
        }

        void operator*=(const T &scalar)
        {
            for (int i = 0; i < N; i++)
                this->values.at(i) *= scalar;
        }

        void operator/=(const T &scalar)
        {
            for (int i = 0; i < N; i++)
                this->values.at(i) /= scalar;
        }

        T & operator[](int index)
        {
            return this->values.at(index);
        }

        T at(int index) const
        {
            return this->values.at(index);
        }

        T & at(int index)
        {
            return this->values.at(index);
        }
    };
};

template<typename T, int N>
std::ostream & operator<<(std::ostream &os, const BBOC::Tuple<T, N> &vector)
{
    os << "Tuple" << N << "(";

    for (int i = 0; i < N; i++)
        os << vector.values.at(i) << (i == N - 1 ? "" : ", ");

    os << ")";

    return os;
}
