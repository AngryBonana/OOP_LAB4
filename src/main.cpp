#include "../include/Array.h"
#include "../include/Pentagon.h"
#include "../include/Hexagon.h"
#include "../include/Octagon.h"
#include <iostream>
#include <string>
#include <memory>
#include <limits>

using T = double;

int main() {
    Array<std::shared_ptr<Figure<T>>> arr;
    std::string type;

    std::cout << "Enter figures:\n";
    std::cout << "  Pentagon (x1 y1) ... (x5 y5)\n";
    std::cout << "  Hexagon (x1 y1) ... (x6 y6)\n";
    std::cout << "  Octagon (x1 y1) ... (x8 y8)\n";
    std::cout << "EOF to finish.\n";

    while (std::cin >> type) {
        std::shared_ptr<Figure<T>> fig = nullptr;

        if (type == "Pentagon") {
            fig = std::make_shared<Pentagon<T>>();
        } else if (type == "Hexagon") {
            fig = std::make_shared<Hexagon<T>>();
        } else if (type == "Octagon") {
            fig = std::make_shared<Octagon<T>>();
        } else {
            std::cerr << "Unknown type: " << type << "\n";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (!(std::cin >> *fig)) {
            std::cerr << "Failed to read " << type << "\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        arr.push_back(fig);
    }

    if (arr.size() == 0) {
        std::cout << "No figures.\n";
        return 0;
    }

    for (size_t i = 0; i < arr.size(); ++i) {
        Point<T> c = arr[i]->center();
        std::cout << "Figure " << i << ":\n";
        std::cout << "  Center: (" << c.x << ", " << c.y << ")\n";
        std::cout << "  Area: " << static_cast<double>(*arr[i]) << "\n";
        std::cout << "  Vertices: ";
        arr[i]->printVertices();
        std::cout << "\n\n";
    }

    double total = 0.0;
    for (size_t i = 0; i < arr.size(); ++i) {
        total += static_cast<double>(*arr[i]);
    }
    std::cout << "Total area: " << total << "\n";

    if (arr.size() > 0) {
        arr.remove_at(arr.size() - 1);
        total = 0.0;
        for (size_t i = 0; i < arr.size(); ++i) {
            total += static_cast<double>(*arr[i]);
        }
        std::cout << "After removing last figure: " << total << "\n";
    }

    return 0;
}