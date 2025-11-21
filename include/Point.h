#ifndef POINT_H
#define POINT_H

#include <iostream>

template<typename T>
concept Scalar = std::is_arithmetic_v<T>;

template<Scalar T>
class Point {
public:
    T x = T{}, y = T{};

    Point() = default;
    Point(T x, T y) : x(x), y(y) {}

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }

    friend std::istream& operator>>(std::istream& is, Point& p) {
        char ch;
        is >> ch; // '('
        if (ch != '(') {
            is.setstate(std::ios::failbit);
            return is;
        }
        is >> p.x >> p.y;
        is >> ch; // ')'
        if (ch != ')') {
            is.setstate(std::ios::failbit);
        }
        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << " " << p.y << ")";
        return os;
    }
};

#endif 