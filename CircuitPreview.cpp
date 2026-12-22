#include "CircuitPreview.h"
#include <cmath>
#include <stdexcept>

namespace {
void checkResistance(double r)
{
    if (!std::isfinite(r) || r <= 0)
        throw std::invalid_argument("Resistance must be finite and positive");
}

double checked(double value)
{
    if (!std::isfinite(value))
        throw std::overflow_error("Circuit value outside double range");
    return value;
}
}

CircuitResult calculateCircuit(const Circuit& c)
{
    if (!std::isfinite(c.voltage) || c.voltage < 0)
        throw std::invalid_argument("Invalid source voltage");

    checkResistance(c.common.ohms);
    if (c.common.from != Node::Plus || c.common.to != Node::Bus)
        throw std::invalid_argument("Invalid common resistor connection");

    CircuitResult result;
    result.voltage = c.voltage;
    double conductance = 0;
    const Node junctions[] = {Node::A, Node::B, Node::C};

    // Каждая ветвь идёт от общей шины через ключ и резистор к минусу.
    for (int i = 0; i < 3; ++i) {
        const auto& key = c.keys[i];
        const auto& r = c.branches[i];
        checkResistance(r.ohms);
        if (key.from != Node::Bus || key.to != junctions[i] ||
            r.from != key.to || r.to != Node::Ground)
            throw std::invalid_argument("Invalid branch connection");

        if (key.closed && r.installed)
            conductance = checked(conductance + 1.0 / r.ohms);
    }

    // При разрыве всё напряжение источника приходится на открытые ключи.
    if (conductance == 0) {
        result.parallelVoltage = c.voltage;
        for (int i = 0; i < 3; ++i) {
            if (c.keys[i].closed) result.gapVoltage[i] = c.voltage;
            else if (c.branches[i].installed) result.switchVoltage[i] = c.voltage;
        }
        return result;
    }

    // Параллельный блок соединён последовательно с R0.
    result.isOpen = false;
    const double parallel = checked(1.0 / conductance);
    result.resistance = checked(c.common.ohms + parallel);
    result.current = checked(c.voltage / result.resistance);
    result.commonVoltage = checked(result.current * c.common.ohms);
    result.parallelVoltage = checked(result.current * parallel);

    for (int i = 0; i < 3; ++i) {
        if (c.keys[i].closed && c.branches[i].installed) {
            result.resistorVoltage[i] = result.parallelVoltage;
            result.branchCurrent[i] = checked(result.parallelVoltage / c.branches[i].ohms);
        } else if (c.keys[i].closed) {
            result.gapVoltage[i] = result.parallelVoltage;
        } else if (c.branches[i].installed) {
            result.switchVoltage[i] = result.parallelVoltage;
        }
    }
    return result;
}

// Адаптер для существующего интерфейса игры.
CircuitResult calculatePreview(const bool (&switches)[3])
{
    Circuit c;
    for (int i = 0; i < 3; ++i)
        c.keys[i].closed = switches[i];
    return calculateCircuit(c);
}

