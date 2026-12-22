#include "Board.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>

void require(bool ok)
{
    if (!ok) throw std::runtime_error("Circuit check failed");
}

int main()
{
    Board b;
    b.switches[0]=b.switches[1]=true;
    require(b.solve().isOpen);
    b.grab(230,865); b.drop(380,420);
    require(b.solve().resistance==6);
    b.grab(230,865); require(!b.held);
    b.grab(456,865); b.drop(520,420);
    require(checkDoor(b.solve()));
    b.grab(380,420); b.drop(520,420);
    require(checkDoor(b.solve()) && b.slots[0]==8 && b.slots[1]==4);
    b.grab(520,420); b.drop(0,0);
    require(b.slots[1]==4);
    b.grab(520,420); b.drop(660,420);
    require(!b.slots[1] && b.slots[2]==4);
    b.grab(660,420); b.drop(300,850);
    require(!b.used(4));
    b.grab(230,865); b.drop(380,420);
    require(!b.used(8) && b.slots[0]==4);
    Board example{{true,true,true},{4,0,8}};
    require(checkDoor(example.solve()) && std::abs(example.solve().resistance-14./3)<1e-12);
    int total=0, wins=0;
    for(int a=0;a<=12;a+=2) for(int d=0;d<=12;d+=2) for(int e=0;e<=12;e+=2) {
        if ((a && (a==d || a==e)) || (d && d==e)) continue;
        for(int mask=0;mask<8;++mask) {
            Board p{{bool(mask&1),bool(mask&2),bool(mask&4)},{a,d,e}};
            auto r=p.solve();
            require(std::abs(r.current-r.branchCurrent[0]-r.branchCurrent[1]-r.branchCurrent[2])<1e-12);
            // Conductance in units of 1/120 S. Target: 5/14 <= G <= 2/5.
            int g=0;
            for(int i=0;i<3;++i)
                if(p.switches[i] && p.slots[i]) g+=120/p.slots[i];
            bool win=14*g>=600 && 5*g<=240;
            require(checkDoor(r)==win);
            ++total;
            if(win) ++wins;
        }
    }
    std::cout << "Board states: " << total << ", wins: " << wins << "\n";
    // Индекс = S1 + 2*S2 + 4*S3. Эталоны получены вручную.
    const double resistance[] = {0, 6, 10, 14./3, 14, 5, 34./5, 46./11};
    const double current[] = {0, 2, 1.2, 18./7, 6./7, 2.4, 30./17, 66./23};
    const double r[] = {4, 8, 12};
    double maxR = 0, maxI = 0, maxNode = 0, maxLoop = 0;
    std::cout << "S1 S2 S3   R   I   I1   I2   I3\n";
    for (int mask = 0; mask < 8; ++mask) {
        bool s[] = {bool(mask & 1), bool(mask & 2), bool(mask & 4)};
        auto v = calculatePreview(s);
        require(v.isOpen == (mask == 0));
        if (mask == 0) require(std::isinf(v.resistance) && v.current == 0);
        else maxR = std::max(maxR, std::abs(v.resistance - resistance[mask]));
        maxI = std::max(maxI, std::abs(v.current - current[mask]));
        require(std::abs(v.commonVoltage - 2 * current[mask]) < 1e-12);
        double sum = 0;
        for (int i = 0; i < 3; ++i) {
            double drop = 12 - 2 * current[mask];
            require(std::abs(v.branchCurrent[i] - (s[i] ? drop / r[i] : 0)) < 1e-12);
            require(std::abs(v.resistorVoltage[i] - r[i]*v.branchCurrent[i]) < 1e-12);
            require(std::abs(v.switchVoltage[i] - (s[i] ? 0 : drop)) < 1e-12);
            sum += v.branchCurrent[i];
            maxLoop = std::max(maxLoop, std::abs(12 - v.commonVoltage
                - v.resistorVoltage[i] - v.switchVoltage[i]));
            std::cout << s[i] << "  ";
        }
        maxNode = std::max(maxNode, std::abs(sum - v.current));
        std::cout << v.resistance << " " << v.current;
        for (double a : v.branchCurrent) std::cout << " " << a;
        std::cout << "\n";
    }
    require(maxR < 1e-12 && maxI < 1e-12 && maxNode < 1e-12 && maxLoop < 1e-12);
    Circuit c;
    c.keys[0].closed = true;
    c.voltage = 0;
    auto zero = calculateCircuit(c);
    require(!zero.isOpen && zero.current == 0 && zero.resistance == 6);
    for (int i = 0; i < 5; ++i) {
        Circuit bad;
        if (i == 0) bad.common.ohms = 0;
        if (i == 1) bad.branches[1].ohms = -4;
        if (i == 2) bad.voltage = NAN;
        if (i == 3) bad.branches[2].ohms = INFINITY;
        if (i == 4) bad.keys[0].to = Node::B;
        try { calculateCircuit(bad); }
        catch (const std::invalid_argument&) { continue; }
        return 1;
    }
    std::cout << "PASS. Max errors R, I, KCL, KVL: " << maxR << " " << maxI
              << " " << maxNode << " " << maxLoop << "\n";
}


