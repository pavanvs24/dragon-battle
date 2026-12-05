#ifndef ELEMENT_H
#define ELEMENT_H

#include <string>


namespace Element {
    enum Type { FIRE = 0, WATER, EARTH, AIR, ICE, ELECTRIC, NATURE, DARK, COUNT };

    std::string name(int id);                       // "Fire", ...   ("" if id is invalid)
    int         idOf(const std::string& name);      // -1 if unknown
    std::string label(int a, int b);                // "Fire" or "Fire/Water" (b = -1 for pure)

    // Damage multiplier in percent when an attack of element `attacker`
    // hits a defender of element `defender`: 150 strong, 100 normal, 50 weak.
    int multiplier(int attacker, int defender);
}

#endif
