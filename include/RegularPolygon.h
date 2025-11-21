#ifndef REGULAR_POLYGON_H
#define REGULAR_POLYGON_H

#include "Figure.h"
#include <array>
#include <cmath>
#include <memory>

template<Scalar T, size_t N>
class RegularPolygon : public Figure<T> {
protected:
    std::array<std::unique_ptr<Point<T>>, N> vertices;

public:
    RegularPolygon() = default;

    T area() const override {
        T sum = T{};
        for (size_t i = 0; i < N; ++i) {
            size_t j = (i + 1) % N;
            sum += vertices[i]->x * vertices[j]->y;
            sum -= vertices[j]->x * vertices[i]->y;
        }
        return std::abs(sum) / T{2};
    }

    Point<T> center() const override {
        T cx = T{}, cy = T{};
        for (const auto& v : vertices) {
            cx += v->x;
            cy += v->y;
        }
        return Point<T>(cx / static_cast<T>(N), cy / static_cast<T>(N));
    }

    void printVertices() const override {
        for (const auto& v : vertices) {
            std::cout << *v << " ";
        }
    }

    std::istream& readFrom(std::istream& is) override {
        for (size_t i = 0; i < N; ++i) {
            Point<T> p;
            if (!(is >> p)) {
                is.setstate(std::ios::failbit);
                return is;
            }
            vertices[i] = std::make_unique<Point<T>>(p);
        }
        return is;
    }

    bool operator==(const Figure<T>& other) const override {
        auto* o = dynamic_cast<const RegularPolygon<T, N>*>(&other);
        if (!o) return false;
        for (size_t i = 0; i < N; ++i) {
            if (!(*vertices[i] == *o->vertices[i])) return false;
        }
        return true;
    }

    std::unique_ptr<Figure<T>> clone() const override {
        auto copy = std::make_unique<RegularPolygon<T, N>>();
        for (size_t i = 0; i < N; ++i) {
            copy->vertices[i] = std::make_unique<Point<T>>(*vertices[i]);
        }
        return copy;
    }
};

#endif