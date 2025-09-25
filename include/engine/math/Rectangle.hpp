#pragma once

#include "bboc/engine/math/Point.hpp"
#include "bboc/engine/math/MathRepresentationError.hpp"

#include "bboc/engine/scripting/LuauArgChecker.hpp"

#include <format>

namespace BBOC
{
    template<typename T, int N>
    struct Rectangle
    {
        Point<T, N> position;
        Tuple<T, N> size;

        Rectangle(Point<T, N> position, Tuple<T, N> size)
            : position(position), size(size)
        {}

        template<typename... Args>
        Rectangle(T firstSize, Args&&... args)
            : Rectangle(Tuple<T, N>(0), Tuple<T, N>(firstSize, args...))
        {}

        Point<T, N> center() const
        {
            return this->position + Vector<T, N>(this->size / 2);
        }

        Point<T, N> at(const Point<T, N> &coeffs) const
        {
            return this->position + Vector<T, N>(this->size * coeffs);
        }

        Point<T, N> at(T u, T v) const
        {
            return this->at(Point<T, N>(u, v));
        }

        template<typename... Args>
        Point<T, N> at(T c, Args&&... args) const
        {
            return this->at(Point<T, N>(c, args...));
        }

        bool contains(const Point<T, N> &point) const
        {
            for (int i = 0; i < N; i++)
                if (point[i] < position[i] || point[i] > position[i] + size[i])
                    return false;

            return true;
        }

        template<typename... Args>
        bool contains(T a, Args&&... args) const
        {
            return contains(Point<T, N>(a, args...));
        }

    private:
        template<int M>
        using declare_if_n =
            typename std::conditional_t<N >= M, T &, std::monostate>;

        template<int M>
        using declare_if_n_const =
            typename std::conditional_t<N >= M, T, std::monostate>;

    public:
        declare_if_n<2> x() { return this->position.at(0); };
        declare_if_n<2> y() { return this->position.at(1); };

        declare_if_n<2> width() { return this->size.at(0); };
        declare_if_n<2> height() { return this->size.at(1); };

        declare_if_n_const<2> x() const { return this->position.at(0); };
        declare_if_n_const<2> y() const { return this->position.at(1); };

        declare_if_n_const<2> width() const { return this->size.at(0); };
        declare_if_n_const<2> height() const { return this->size.at(1); };
    };

    using Rectangle2f = Rectangle<float, 2>;
    using Rectangle2d = Rectangle<double, 2>;
    using Rectangle2i = Rectangle<int, 2>;

    using Rectangle3f = Rectangle<float, 3>;
    using Rectangle3d = Rectangle<int, 3>;

    namespace Detail {
        template<>
        struct LuauTypeCheckerModel<Rectangle2d> {
            static constexpr std::string name() { return "Rectangle2d"; }

            static bool checkType(Luau &luau, int argIndex) {
                bool result = luau.isTable(argIndex);

                if (!result)
                    return false;

                int stackIndex = luau.absIndex(argIndex);

                luau.getField(stackIndex, "x");
                luau.getField(stackIndex, "y");
                luau.getField(stackIndex, "width");
                luau.getField(stackIndex, "height");

                result = luau.isNumber(-4) && luau.isNumber(-3) && luau.isNumber(-2) && luau.isNumber(-1);
                luau.pop(4);
                return result;
            }

            static Rectangle2d getValue(Luau &luau, int argIndex) {
                int stackIndex = luau.absIndex(argIndex);

                luau.getField(stackIndex, "x");
                luau.getField(stackIndex, "y");
                luau.getField(stackIndex, "width");
                luau.getField(stackIndex, "height");

                Rectangle2d rect(
                    Point2d(luau.toDouble(-4), luau.toDouble(-3)),
                    Point2d(luau.toDouble(-2), luau.toDouble(-1))
                );

                luau.pop(4);
                return rect;
            }
        };
    }
};

template<typename T, int N>
std::ostream &operator<<(std::ostream &os, const BBOC::Rectangle<T, N> &rectangle)
{
    os << "Rectangle" << N << "(pos=" << rectangle.position << ", size=" << rectangle.size << ")";
    return os;
}
