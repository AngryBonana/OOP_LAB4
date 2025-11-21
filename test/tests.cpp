#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include "../include/Pentagon.h"
#include "../include/Hexagon.h"
#include "../include/Octagon.h"
#include "../include/Array.h"

using T = double;

// Тест: площадь и центр правильного многоугольника
TEST(FigureTest, PentagonAreaAndcenter) {
    auto p = std::make_shared<Pentagon<T>>();
    // Правильный пятиугольник радиуса 1
    std::istringstream input("(1 0) (0.309 0.951) (-0.809 0.588) (-0.809 -0.588) (0.309 -0.951)");
    p->readFrom(input);

    double area = static_cast<double>(*p);
    EXPECT_NEAR(area, 2.3776, 1e-3); // приблизительная площадь

    Point<T> c = p->center();
    EXPECT_NEAR(c.x, 0.0, 1e-3);
    EXPECT_NEAR(c.y, 0.0, 1e-3);
}

TEST(FigureTest, HexagonAreaAndcenter) {
    auto h = std::make_shared<Hexagon<T>>();
    std::istringstream input("(1 0) (0.5 0.866) (-0.5 0.866) (-1 0) (-0.5 -0.866) (0.5 -0.866)");
    h->readFrom(input);

    double area = static_cast<double>(*h);
    EXPECT_NEAR(area, 2.598, 1e-3); // (√3 * 3 / 2) ≈ 2.598

    Point<T> c = h->center();
    EXPECT_NEAR(c.x, 0.0, 1e-3);
    EXPECT_NEAR(c.y, 0.0, 1e-3);
}

TEST(FigureTest, OctagonAreaAndcenter) {
    auto o = std::make_shared<Octagon<T>>();
    // Правильный восьмиугольник, R = 1
    std::istringstream input(
        "(1 0) (0.707 0.707) (0 1) (-0.707 0.707) "
        "(-1 0) (-0.707 -0.707) (0 -1) (0.707 -0.707)"
    );
    o->readFrom(input);

    double area = static_cast<double>(*o);
    EXPECT_NEAR(area, 2.828, 1e-3); // 2√2 ≈ 2.828

    Point<T> c = o->center();
    EXPECT_NEAR(c.x, 0.0, 1e-3);
    EXPECT_NEAR(c.y, 0.0, 1e-3);
}

// Тест: сравнение и клонирование
TEST(FigureTest, CloneAndCompare) {
    auto p1 = std::make_shared<Pentagon<T>>();
    std::istringstream input("(2 0) (0.618 1.902) (-1.618 1.176) (-1.618 -1.176) (0.618 -1.902)");
    p1->readFrom(input);

    auto clone = p1->clone();
    Pentagon<T>* p2 = dynamic_cast<Pentagon<T>*>(clone.get());
    ASSERT_NE(p2, nullptr);
    EXPECT_TRUE(*p1 == *clone);
}

// Тест: работа с Array
TEST(ArrayTest, PushAndRemove) {
    Array<std::shared_ptr<Figure<T>>> arr;

    auto h = std::make_shared<Hexagon<T>>();
    std::istringstream input("(1 0) (0.5 0.866) (-0.5 0.866) (-1 0) (-0.5 -0.866) (0.5 -0.866)");
    h->readFrom(input);

    arr.push_back(h);
    EXPECT_EQ(arr.size(), 1);

    double total = static_cast<double>(*arr[0]);
    EXPECT_NEAR(total, 2.598, 1e-3);

    arr.remove_at(0);
    EXPECT_EQ(arr.size(), 0);
}

// Тест: move при расширении Array
TEST(ArrayTest, MoveOnGrow) {
    Array<std::shared_ptr<Figure<T>>> arr;

    auto make_fig = []() {
        auto p = std::make_shared<Pentagon<T>>();
        std::istringstream input("(1 0) (0 1) (-1 0) (0 -1) (0.5 0.5)");
        p->readFrom(input);
        return p;
    };

    // Заполняем больше, чем начальная ёмкость (1)
    for (int i = 0; i < 3; ++i) {
        arr.push_back(make_fig());
    }
    EXPECT_EQ(arr.size(), 3);

    // Проверяем, что фигуры не сломались
    for (size_t i = 0; i < arr.size(); ++i) {
        EXPECT_GT(static_cast<double>(*arr[i]), 0.0);
    }
}
