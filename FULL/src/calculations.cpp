#include "calculations.h"
#include "hutils.h"

#include <iostream>
#include <cmath>
#include <numeric>

int calculateMaxIngots(int p1, int p2) {
    const int percents[] = {p1, p2, 100 - p1 - p2};
    int ingots = 0;
    while(true) {
        ingots++;
        int slots = 0;
        for(int p: percents) slots += (20 * p * ingots + 12799) / 12800;
        if(slots > 4) return ingots - 1;
    }
}

Alloy computeAlloy(const AlloyDefinition &def, int p1, int p2, int ingots) {
    Alloy result;
    result.name = def.name;
    result.ingots = ingots;
    result.reqUnits = ingots * unitsPerIngot;
    result.reqBits = result.reqUnits / unitsPerBit;
    result.component = def.component;

    const int percents[] = {p1, p2, 100 - p1 - p2};
    for (int i = 0; i < 3; i++) {
        auto &c = result.component[i];
        c.percent = percents[i];
        c.bits = 20 * ingots * c.percent / 100;
        c.stacks = {c.bits / 128, c.bits % 128};
    }
    return result;
}