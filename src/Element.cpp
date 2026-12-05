#include "Element.h"

namespace Element {

namespace {
    const char* NAMES[COUNT] = {"Fire", "Water", "Earth", "Air", "Ice", "Electric", "Nature", "Dark"};

    // chart[attacker][defender] in percent. Built once, on first use.
    int chart[COUNT][COUNT];
    bool built = false;

    void build() {
        for (int a = 0; a < COUNT; ++a)
            for (int d = 0; d < COUNT; ++d)
                chart[a][d] = 100;

        // {attacker, defender}: the attacker is strong against the defender
        const int strong[][2] = {
            {FIRE, NATURE},  {FIRE, ICE},      {FIRE, DARK},
            {WATER, FIRE},   {WATER, EARTH},
            {EARTH, ELECTRIC}, {EARTH, FIRE},
            {ELECTRIC, WATER}, {ELECTRIC, AIR},
            {AIR, EARTH},    {AIR, NATURE},
            {ICE, AIR},      {ICE, NATURE},
            {NATURE, WATER}, {NATURE, EARTH},  {NATURE, DARK},
            {DARK, ICE},     {DARK, WATER}
        };
        const int pairs = sizeof(strong) / sizeof(strong[0]);

        for (int i = 0; i < pairs; ++i)
            chart[strong[i][0]][strong[i][1]] = 150;
        for (int i = 0; i < pairs; ++i)             // the reverse direction is weak
            if (chart[strong[i][1]][strong[i][0]] != 150)
                chart[strong[i][1]][strong[i][0]] = 50;
        built = true;
    }
}

std::string name(int id) {
    if (id < 0 || id >= COUNT) return "";
    return NAMES[id];
}

int idOf(const std::string& n) {
    for (int i = 0; i < COUNT; ++i)
        if (n == NAMES[i]) return i;
    return -1;
}

std::string label(int a, int b) {
    if (b < 0 || b == a) return name(a);
    return name(a) + "/" + name(b);
}

int multiplier(int attacker, int defender) {
    if (!built) build();
    if (attacker < 0 || attacker >= COUNT || defender < 0 || defender >= COUNT) return 100;
    return chart[attacker][defender];
}

}
