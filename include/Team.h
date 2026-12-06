#ifndef TEAM_H
#define TEAM_H

#include <utility>
#include "Exceptions.h"

template <typename T>
class Team {
private:
    T** items;          // dynamic array of base pointers
    int count;          // items currently stored
    int capacity;       // allocated pointer slots
    int limit;          // hard maximum (grows 2 -> limit)

    void grow() {
        if (capacity >= limit) return;
        int newCapacity = capacity + 1;
        T** fresh = new T*[newCapacity];
        for (int i = 0; i < count; ++i) {
            fresh[i] = items[i];
        }
        delete[] items;
        items = fresh;
        capacity = newCapacity;
    }

    void destroyAll() {
        for (int i = 0; i < count; ++i) {
            delete items[i];    // invokes virtual destructor
        }
        delete[] items;
        items = nullptr;
    }

public:
    explicit Team(int limit = 6)
        : items(nullptr), count(0),
          capacity(limit < 1 ? 1 : (limit < 2 ? limit : 2)),
          limit(limit < 1 ? 1 : limit) {
        items = new T*[capacity];
    }

    Team(const Team& other)
        : items(new T*[other.capacity]), count(other.count),
          capacity(other.capacity), limit(other.limit) {
        for (int i = 0; i < count; ++i) {
            items[i] = other.items[i]->clone();
        }
    }

    Team& operator=(const Team& other) {
        if (this != &other) {
            T** fresh = new T*[other.capacity];
            for (int i = 0; i < other.count; ++i) {
                fresh[i] = other.items[i]->clone();
            }
            destroyAll();
            items = fresh;
            count = other.count;
            capacity = other.capacity;
            limit = other.limit;
        }
        return *this;
    }

    ~Team() {
        destroyAll();
    }

    int  size() const { return count; }
    int  getLimit() const { return limit; }
    bool isFull() const { return count >= limit; }

    // Clones item onto the heap; throws TeamFullException if full.
    T& add(const T& item) {
        if (isFull()) throw TeamFullException(limit);
        if (count == capacity) grow();
        items[count] = item.clone();
        return *items[count++];
    }

    // Takes ownership of a heap-allocated object; deletes it if full to prevent leaks.
    T& addOwned(T* item) {
        if (isFull()) {
            delete item;
            throw TeamFullException(limit);
        }
        if (count == capacity) grow();
        items[count] = item;
        return *items[count++];
    }

    T& get(int index) {
        if (index < 0 || index >= count) throw IndexException(index, count);
        return *items[index];
    }

    const T& get(int index) const {
        if (index < 0 || index >= count) throw IndexException(index, count);
        return *items[index];
    }

    // Bubble sort descending by power (uses T::operator<).
    void sortDescending() {
        for (int pass = 0; pass < count - 1; ++pass) {
            for (int j = 0; j < count - 1 - pass; ++j) {
                if (*items[j] < *items[j + 1]) {
                    std::swap(items[j], items[j + 1]);
                }
            }
        }
    }
};

#endif