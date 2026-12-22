#pragma once
#include "CircuitPreview.h"
#include <algorithm>

struct Board {
    bool switches[3]{};
    int slots[3]{}; // Номинал в омах. Ноль обозначает свободное гнездо.
    int held = 0;
    int origin = -1;

    static int socket(int x, int y) {
        for (int i = 0; i < 3; ++i)
            if (x >= 341 + 140*i && x <= 419 + 140*i && y >= 376 && y <= 464)
                return i;
        return -1;
    }

    bool used(int value) const {
        return std::find(slots, slots + 3, value) != slots + 3;
    }

    void cancel() { held = 0; origin = -1; }

    void grab(int x, int y) {
        cancel();
        int i = socket(x, y);
        if (i >= 0 && slots[i]) {
            held = slots[i];
            origin = i;
        }
        for (int k = 0; k < 6; ++k) {
            int value = 2*(k+1);
            if (x >= 66+113*k && x < 169+113*k && y >= 824 && y <= 906 && !used(value))
                held = value;
        }
    }

    // До отпускания кнопки схема сохраняет последнее подтверждённое состояние.
    void drop(int x, int y) {
        if (!held) return;
        int target = socket(x, y);
        if (target >= 0) {
            if (origin >= 0) std::swap(slots[origin], slots[target]);
            else slots[target] = held;
        } else if (origin >= 0 && x >= 40 && x <= 760 && y >= 780 && y <= 922) {
            slots[origin] = 0;
        }
        cancel();
    }

    CircuitResult solve() const {
        Circuit c;
        for (int i = 0; i < 3; ++i) {
            c.keys[i].closed = switches[i];
            c.branches[i].installed = slots[i] != 0;
            if (slots[i]) c.branches[i].ohms = slots[i];
        }
        return calculateCircuit(c);
    }
};

inline bool checkDoor(const CircuitResult& r) {
    return !r.isOpen && r.resistance >= 4.5 && r.resistance <= 4.8;
}
