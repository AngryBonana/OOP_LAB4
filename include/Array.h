#ifndef ARRAY_H
#define ARRAY_H

#include <memory>
#include <utility>

template<typename T>
class Array {
private:
    std::unique_ptr<T[]> data;
    size_t sz = 0;
    size_t cap = 0;

    void grow() {
        size_t new_cap = (cap == 0) ? 1 : cap * 2;
        auto new_data = std::make_unique<T[]>(new_cap);
        for (size_t i = 0; i < sz; ++i) {
            new_data[i] = std::move(data[i]); // move!
        }
        data = std::move(new_data);
        cap = new_cap;
    }

public:
    Array() = default;

    void push_back(const T& item) {
        if (sz >= cap) grow();
        data[sz] = item;
        ++sz;
    }

    void push_back(T&& item) {
        if (sz >= cap) grow();
        data[sz] = std::move(item);
        ++sz;
    }

    void remove_at(size_t index) {
        if (index >= sz) return;
        for (size_t i = index; i < sz - 1; ++i) {
            data[i] = std::move(data[i + 1]);
        }
        --sz;
    }

    size_t size() const { return sz; }
    bool empty() const { return sz == 0; }

    T& operator[](size_t i) { return data[i]; }
    const T& operator[](size_t i) const { return data[i]; }
};

#endif