#ifndef UTILS_H
#define UTILS_H

#include <string>

namespace Utils {
    std::string readLine(const std::string& prompt);
    int readInt(const std::string& prompt, int low, int high);
    std::string hpBar(int hp, int maxHp, int width = 10);
    void banner(const std::string& title);
    void pause();

    // ---- FUNCTION TEMPLATES (one definition works for any type T) ----

    // Keeps value inside [low, high]. Used by Dragon for hp and stats.
    template <typename T>
    T clampValue(T value, T low, T high) {
        if (value < low)  return low;
        if (value > high) return high;
        return value;
    }

    // Swaps two values of the same type. Used by Team<T> when sorting.
    template <typename T>
    void swapValues(T& a, T& b) {
        T temp = a;
        a = b;
        b = temp;
    }
}

#endif
