#pragma once
#include <array>
#include <limits>

// Источник соединяет обратную шину с плюсом питания.
enum class Node { Plus, Bus, A, B, C, Ground };

struct Resistor {
    Node from, to;
    double ohms; bool installed = true;
};

struct Switch {
    Node from, to;
    bool closed = false;
};

// Фиксированный граф щитка. Меняются номиналы и состояния ключей.
struct Circuit {
    double voltage = 12.0;
    Resistor common{Node::Plus, Node::Bus, 2.0};
    std::array<Switch, 3> keys{{
        {Node::Bus, Node::A}, {Node::Bus, Node::B}, {Node::Bus, Node::C}
    }};
    std::array<Resistor, 3> branches{{
        {Node::A, Node::Ground, 4.0},
        {Node::B, Node::Ground, 8.0},
        {Node::C, Node::Ground, 12.0}
    }};
};

struct CircuitResult {
    double resistance = std::numeric_limits<double>::infinity();
    double current = 0;
    double voltage = 0;
    bool isOpen = true;
    double commonVoltage = 0;
    double parallelVoltage = 0;
    std::array<double, 3> branchCurrent{};
    std::array<double, 3> resistorVoltage{};
    std::array<double, 3> switchVoltage{}, gapVoltage{};
};

CircuitResult calculateCircuit(const Circuit& circuit);
CircuitResult calculatePreview(const bool (&switches)[3]);

