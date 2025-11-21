#ifndef FIGURE_H
#define FIGURE_H

#include "Point.h"
#include <iostream>
#include <memory>

template<Scalar T>
class Figure {
public:
    virtual ~Figure() = default;

    virtual T area() const = 0;
    virtual Point<T> center() const = 0;
    virtual void printVertices() const = 0;

    explicit operator double() const {
        return static_cast<double>(area());
    }

    virtual std::istream& readFrom(std::istream& is) = 0;

    virtual bool operator==(const Figure<T>& other) const = 0;
    virtual std::unique_ptr<Figure<T>> clone() const = 0;
};

template<Scalar T>
std::istream& operator>>(std::istream& is, Figure<T>& fig) {
    return fig.readFrom(is);
}

#endif