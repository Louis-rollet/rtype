#pragma once

#include "bboc/engine/scripting/LuauArgChecker.hpp"

#include "bboc/engine/math/Tuple.hpp"

#include <variant>

#include <cmath>

namespace BBOC
{
    template<typename T, int N>
    struct Vector : public Tuple<T, N>
    {
        static std::array<Vector<T, N>, N> basis()
        {
            std::array<Vector<T, N>, N> basisVectors;

            for (int i = 0; i < N; i++) {
                Vector<T, N> &basisVector = basisVectors.at(i);

                basisVector = Vector<T, N>();

                for (int j = 0; j < N; j++)
                    basisVector.values.at(j) = i == j ? 1 : 0;
            }

            return basisVectors;
        }

        using Tuple<T, N>::values;

        Vector(const Tuple<T, N> &tuple) :
            Tuple<T, N>(tuple)
        {}

        template<typename... Args>
        Vector(T first, Args&&... args) :
            Tuple<T, N>(first, args...)
        {}

        Vector(T value) :
            Tuple<T, N>(value)
        {}

        Vector() :
            Tuple<T, N>()
        {}

        T dot(const Vector<T, N> &other) const
        {
            T result = 0;

            for (int i = 0; i < N; i++)
                result += this->values.at(i) * other.values.at(i);

            return result;
        }

        Vector<T, N> cross(const Vector<T, N> &other, const std::array<Vector<T, N>, N> &basis) const
        {
            Vector<T, N> result;

            // Calculate wedge cross product with other and basis vectors
            for (int i = 0; i < N; i++)
                result += basis.at((i + 2) % N) * this->values.at(i) * other.values.at((i + 1) % N)
                          - basis.at((i + 1) % N) * this->values.at(i) * other.values.at((i + 2) % N);

            return result;
        }

        Vector<T, N> cross(const Vector<T, N> &other, std::enable_if<N <= 3> * = nullptr) const
        {
            return this->cross(other, Vector::basis());
        }

        T norm() const
        {
            return std::sqrt(this->dot(*this));
        }

        T squaredNorm() const
        {
            return this->dot(*this);
        }

        Vector<T, N> normalize() const
        {
            return *this / this->norm();
        }

        Vector<T, N> operator+(const Vector<T, N> &other) const
        {
            return Tuple<T, N>::operator+(other);
        }

        Vector<T, N> operator-(const Vector<T, N> &other) const
        {
            return Tuple<T, N>::operator-(other);
        }

        Vector<T, N> operator*(const T &scalar) const
        {
            return Tuple<T, N>::operator*(scalar);
        }

        Vector<T, N> operator/(const T &scalar) const
        {
            return Tuple<T, N>::operator/(scalar);
        }

        void operator+=(const Vector<T, N> &other)
        {
            Tuple<T, N>::operator+=(other);
        }

        void operator-=(const Vector<T, N> &other)
        {
            Tuple<T, N>::operator-=(other);
        }

        void operator*=(const T &scalar)
        {
            Tuple<T, N>::operator*=(scalar);
        }

        void operator/=(const T &scalar)
        {
            Tuple<T, N>::operator/=(scalar);
        }

    private:
        template<int M>
        using declare_if_n = typename std::conditional_t<N >= M, T &, std::monostate>;
        template<int M>
        using declare_read_if_n = typename std::conditional_t<N >= M, T, std::monostate>;

    public:
        declare_if_n<1> x() { return this->values.at(0); }
        declare_if_n<2> y() { return this->values.at(1); }
        declare_if_n<3> z() { return this->values.at(2); }
        declare_if_n<4> w() { return this->values.at(3); }

        declare_read_if_n<1> x() const { return this->values.at(0); }
        declare_read_if_n<2> y() const { return this->values.at(1); }
        declare_read_if_n<3> z() const { return this->values.at(2); }
        declare_read_if_n<4> w() const { return this->values.at(3); }
    };

    using Vector2f = Vector<float, 2>;
    using Vector2d = Vector<double, 2>;
    using Vector3f = Vector<float, 3>;
    using Vector3d = Vector<double, 3>;
    using Vector4f = Vector<float, 4>;
    using Vector4d = Vector<double, 4>;

    namespace Detail {
        template<>
        struct LuauTypeCheckerModel<Vector2d> {
            static constexpr std::string name() { return "Vector2d"; }

            static bool checkType(Luau &luau, int argIndex) {
                bool result = luau.isTable(argIndex);

                if (!result)
                    return false;

                luau.getField(argIndex, "x");
                luau.getField(argIndex, "y");

                result = luau.isNumber(-2) && luau.isNumber(-1);
                luau.pop(2);
                return result;
            }

            static Vector2d getValue(Luau &luau, int argIndex) {
                luau.getField(argIndex, "x");
                luau.getField(argIndex, "y");

                Vector2d vec(luau.toDouble(-2), luau.toDouble(-1));
                luau.pop(2);
                return vec;
            }
        };
    };

};

template<typename T, int N>
std::ostream & operator<<(std::ostream &os, const BBOC::Vector<T, N> &vector)
{
    os << "Vector" << N << "(";

    for (int i = 0; i < N; i++)
        os << vector.values.at(i) << (i == N - 1 ? "" : ", ");

    os << ")";

    return os;
}
