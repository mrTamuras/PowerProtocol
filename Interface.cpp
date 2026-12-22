#include "Interface.h"
#include "Game.h"
#include <cmath>
#include <string>
#include <sstream>
#include <iomanip>


void drawInterface(sf::RenderWindow& window)
{
    sf::RectangleShape panel({ 720, 720 });
    panel.setPosition({ 40, 40 });
    panel.setFillColor(sf::Color(48, 60, 70));
    panel.setOutlineColor(sf::Color(102, 119, 132));
    panel.setOutlineThickness(2);

    sf::RectangleShape header({ 668, 80 });
    header.setPosition({ 66, 66 });
    header.setFillColor(sf::Color(27, 36, 44));

    sf::RectangleShape circuitArea({ 668, 384 });
    circuitArea.setPosition({ 66, 170 });
    circuitArea.setFillColor(sf::Color(20, 31, 37));
    circuitArea.setOutlineColor(sf::Color(72, 89, 99));
    circuitArea.setOutlineThickness(1);

    sf::RectangleShape informationArea({ 420, 152 });
    informationArea.setPosition({ 66, 580 });
    informationArea.setFillColor(sf::Color(27, 36, 44));

    sf::RectangleShape doorArea({ 226, 152 });
    doorArea.setPosition({ 508, 580 });
    doorArea.setFillColor(sf::Color(27, 36, 44));

    window.draw(panel);
    window.draw(header);
    window.draw(circuitArea);
    window.draw(informationArea);
    window.draw(doorArea);
}

void drawWire(sf::RenderWindow& window, float x1, float y1, float x2, float y2, sf::Color color)
{
    float dx = x2 - x1;
    float dy = y2 - y1;

    float length = std::sqrt(dx * dx + dy * dy);
    float angle = std::atan2(dy, dx);

    sf::RectangleShape wire({ length, 2.5f });

    wire.setOrigin({ 0, 1.25f });
    wire.setPosition({ x1, y1 });
    wire.setRotation(sf::radians(angle));
    wire.setFillColor(color);

    window.draw(wire);
}

void drawCircuit(sf::RenderWindow& window, const bool switches[3])
{
    sf::Color activeColor(50, 220, 130);
    sf::Color inactiveColor(155, 180, 193);

    sf::Color mainColor = inactiveColor;
    sf::Color middleColor = inactiveColor;
    sf::Color lastColor = inactiveColor;

    // Проверяем наличие замкнутых ветвей
    for (int i = 0; i < 3; i++)
    {
        if (switches[i])
        {
            mainColor = activeColor;
        }
    }

    if (switches[1])
    {
        middleColor = activeColor;
    }

    if (switches[2])
    {
        middleColor = activeColor;
        lastColor = activeColor;
    }

    // Основные провода
    drawWire(window, 120, 330, 120, 220, mainColor);
    drawWire(window, 120, 220, 210, 220, mainColor);
    drawWire(window, 270, 220, 380, 220, mainColor);

    drawWire(window, 380, 220, 520, 220, middleColor);
    drawWire(window, 520, 220, 660, 220, lastColor);

    drawWire(window, 120, 370, 120, 510, mainColor);
    drawWire(window, 120, 510, 380, 510, mainColor);

    drawWire(window, 380, 510, 520, 510, middleColor);
    drawWire(window, 520, 510, 660, 510, lastColor);

    // Параллельные ветви
    float branchPositions[3] = { 380, 520, 660 };

    for (int i = 0; i < 3; i++)
    {
        sf::Color branchColor = inactiveColor;

        if (switches[i])
        {
            branchColor = activeColor;
        }

        float x = branchPositions[i];

        drawWire(window, x, 220, x, 280, branchColor);
        drawWire(window, x, 330, x, 395, branchColor);
        drawWire(window, x, 445, x, 510, branchColor);
    }

    // Соединение источника питания с проводами
    drawWire(window, 120, 330, 120, 339, mainColor);
    drawWire(window, 120, 362, 120, 370, mainColor);
}


void drawComponents(sf::RenderWindow& window, const bool switches[3], const bool active[3])
{
    sf::Color activeColor(50, 220, 130);
    sf::Color inactiveColor(180, 195, 205);
    sf::Color offColor(255, 165, 50);

    // Последовательный резистор R0
    sf::RectangleShape resistor0({ 60, 20 });
    resistor0.setPosition({ 210, 210 });
    resistor0.setFillColor(sf::Color(65, 82, 92));
    resistor0.setOutlineColor(inactiveColor);
    resistor0.setOutlineThickness(2);

    for (int i = 0; i < 3; i++)
    {
        if (active[i])
        {
            resistor0.setOutlineColor(activeColor);
            resistor0.setFillColor(sf::Color(25, 70, 50));
        }
    }

    window.draw(resistor0);



    // Источник питания
    sf::RectangleShape batteryPositive({ 24, 3 });
    batteryPositive.setPosition({ 108, 339 });
    batteryPositive.setFillColor(sf::Color(230, 180, 90));

    sf::RectangleShape batteryNegative({ 14, 3 });
    batteryNegative.setPosition({ 113, 359 });
    batteryNegative.setFillColor(sf::Color(230, 180, 90));

    window.draw(batteryPositive);
    window.draw(batteryNegative);

    // Переключатели
    float switchPositions[3] = { 380, 520, 660 };

    for (int i = 0; i < 3; i++)
    {
        sf::Color switchColor = offColor;

        if (switches[i])
        {
            switchColor = activeColor;
        }

        // Верхний контакт
        sf::CircleShape topContact(4);
        topContact.setPosition({ switchPositions[i] - 4, 276 });
        topContact.setFillColor(switchColor);

        // Нижний контакт
        sf::CircleShape bottomContact(4);
        bottomContact.setPosition({ switchPositions[i] - 4, 326 });
        bottomContact.setFillColor(switchColor);

        // Рычаг переключателя
        if (switches[i])
        {
            drawWire(window, switchPositions[i], 330, switchPositions[i], 280, switchColor);
        }
        else
        {
            drawWire(window, switchPositions[i], 330, switchPositions[i] + 18, 286, switchColor);
        }

        window.draw(topContact);
        window.draw(bottomContact);
    }

    // Резисторы в параллельных ветвях
}

void drawLabels(sf::RenderWindow& window, const sf::Font& font, const CircuitResult& result, bool doorUnlocked)
{
    // Название игры
    sf::Text title(font, "POWER PROTOCOL");
    title.setCharacterSize(28);
    title.setFillColor(sf::Color(210, 225, 235));
    title.setPosition({ 90, 76 });

    sf::Text subtitle(font, "ELECTRICAL CONTROL SYSTEM");
    subtitle.setCharacterSize(13);
    subtitle.setFillColor(sf::Color(130, 155, 170));
    subtitle.setPosition({ 92, 112 });

    window.draw(title);
    window.draw(subtitle);

    // Последовательный резистор
    sf::Text resistor0(font, "R0 = 2 Ohm");
    resistor0.setCharacterSize(13);
    resistor0.setFillColor(sf::Color(210, 225, 235));
    resistor0.setPosition({ 205, 185 });

    window.draw(resistor0);

    // Источник питания
    // Ток и падение напряжения на каждом резисторе.
    for (int i = 0; i < 4; ++i)
    {
        const double amps = i == 0 ? result.current : result.branchCurrent[i - 1];
        const double volts = i == 0 ? result.commonVoltage : result.resistorVoltage[i - 1];
        std::ostringstream line;
        line << "R" << i << "    " << std::fixed << std::setprecision(2)
             << amps << " A    " << volts << " V";
        sf::Text reading(font, line.str(), 13);
        reading.setPosition({ 191.f, 292.f + 26.f * i });
        reading.setFillColor(amps > 0 ? sf::Color(50, 220, 130) : sf::Color(165, 185, 200));
        window.draw(reading);
    }
    sf::Text voltage(font, "12 V");
    voltage.setCharacterSize(16);
    voltage.setFillColor(sf::Color(230, 180, 90));
    voltage.setPosition({ 135, 340 });

    window.draw(voltage);

    // Переключатели
    sf::Text switch1(font, "S1");
    sf::Text switch2(font, "S2");
    sf::Text switch3(font, "S3");

    switch1.setCharacterSize(14);
    switch2.setCharacterSize(14);
    switch3.setCharacterSize(14);

    switch1.setFillColor(sf::Color::White);
    switch2.setFillColor(sf::Color::White);
    switch3.setFillColor(sf::Color::White);

    switch1.setPosition({ 350, 285 });
    switch2.setPosition({ 490, 285 });
    switch3.setPosition({ 630, 285 });

    window.draw(switch1);
    window.draw(switch2);
    window.draw(switch3);

    // Резисторы параллельных ветвей
    std::ostringstream resistanceStream;

    if (result.isOpen)
    {
        resistanceStream << "Resistance: INF Ohm";
    }
    else
    {
        resistanceStream << "Resistance: " << std::fixed << std::setprecision(2) << result.resistance << " Ohm";
    }

    // Формирование строки силы тока
    std::ostringstream currentStream;

    currentStream << "Current: " << std::fixed << std::setprecision(2) << result.current << " A";

    // Формирование строки напряжения
    std::ostringstream voltageStream;

    voltageStream << "Voltage: " << std::fixed << std::setprecision(2) << result.voltage << " V";

    // Информационная панель
    sf::Text information(font, "CIRCUIT PARAMETERS");
    information.setCharacterSize(16);
    information.setFillColor(sf::Color(130, 190, 190));
    information.setPosition({ 85, 595 });

    sf::Text resistance(font, resistanceStream.str());
    resistance.setCharacterSize(15);
    resistance.setFillColor(sf::Color::White);
    resistance.setPosition({ 85, 622 });

    if (doorUnlocked)
    {
        resistance.setFillColor(sf::Color(50, 220, 130));
    }

    sf::Text current(font, currentStream.str());
    current.setCharacterSize(15);
    current.setFillColor(sf::Color::White);
    current.setPosition({ 85, 647 });

    sf::Text voltageInfo(font, voltageStream.str());
    voltageInfo.setCharacterSize(15);
    voltageInfo.setFillColor(sf::Color::White);
    voltageInfo.setPosition({ 85, 672 });

    sf::Text target(font, "Target: 4.5 - 4.8 Ohm");
    target.setCharacterSize(15);
    target.setFillColor(sf::Color(230, 180, 90));
    target.setPosition({ 85, 697 });

    window.draw(information);
    window.draw(resistance);
    window.draw(current);
    window.draw(voltageInfo);
    window.draw(target);

    // Панель состояния
    sf::Text systemStatus(font, "SYSTEM STATUS");
    systemStatus.setCharacterSize(15);
    systemStatus.setFillColor(sf::Color(130, 190, 190));
    systemStatus.setPosition({ 530, 595 });

    sf::Text doorStatus(font, "DOOR LOCKED");
    doorStatus.setCharacterSize(14);
    doorStatus.setFillColor(sf::Color(230, 120, 100));
    doorStatus.setPosition({ 530, 620 });

    if (doorUnlocked)
    {
        doorStatus.setString("DOOR UNLOCKED");
        doorStatus.setFillColor(sf::Color(50, 220, 130));
    }

    window.draw(systemStatus);
    window.draw(doorStatus);
}


void drawDoor(sf::RenderWindow& window, float doorProgress, bool doorUnlocked)
{
    sf::Color doorColor(230, 120, 100);

    if (doorUnlocked)
    {
        doorColor = sf::Color(50, 220, 130);
    }

    // Корпус двери
    sf::RectangleShape frame({ 140, 70 });
    frame.setPosition({ 550, 645 });
    frame.setFillColor(sf::Color(45, 60, 70));
    frame.setOutlineColor(doorColor);
    frame.setOutlineThickness(2);

    window.draw(frame);

    // Пространство за дверью
    sf::RectangleShape opening({ 128, 58 });
    opening.setPosition({ 556, 651 });
    opening.setFillColor(sf::Color(10, 15, 20));

    window.draw(opening);

    // Расчет видимой ширины створок
    float doorWidth = 64.0f - 54.0f * doorProgress;

    // Левая створка
    sf::RectangleShape leftDoor({ doorWidth, 58 });
    leftDoor.setPosition({ 556, 651 });
    leftDoor.setFillColor(sf::Color(75, 90, 100));
    leftDoor.setOutlineColor(sf::Color(130, 150, 160));
    leftDoor.setOutlineThickness(1);

    // Правая створка
    sf::RectangleShape rightDoor({ doorWidth, 58 });
    rightDoor.setPosition({ 684 - doorWidth, 651 });
    rightDoor.setFillColor(sf::Color(75, 90, 100));
    rightDoor.setOutlineColor(sf::Color(130, 150, 160));
    rightDoor.setOutlineThickness(1);

    window.draw(leftDoor);
    window.draw(rightDoor);

    // Индикатор состояния
    sf::CircleShape indicator(4);
    indicator.setPosition({ 710, 625 });
    indicator.setFillColor(doorColor);

    window.draw(indicator);
}

void drawResetButton(sf::RenderWindow& window, const sf::Font& font)
{
    sf::RectangleShape button({ 110, 40 });
    button.setPosition({ 600, 85 });
    button.setFillColor(sf::Color(45, 60, 70));
    button.setOutlineColor(sf::Color(130, 155, 170));
    button.setOutlineThickness(1);

    sf::Vector2i mousePosition = sf::Mouse::getPosition(window);

    if (isResetClicked(mousePosition))
    {
        button.setFillColor(sf::Color(65, 85, 95));
        button.setOutlineColor(sf::Color(210, 225, 235));
    }

    sf::Text buttonText(font, "RESET");
    buttonText.setCharacterSize(16);
    buttonText.setFillColor(sf::Color(210, 225, 235));
    buttonText.setPosition({ 630, 94 });

    window.draw(button);
    window.draw(buttonText);
}

void drawInstruction(sf::RenderWindow& window, const sf::Font& font)
{
    sf::Text instruction(font, "Drag resistors into slots. Click switches to close branches. Right-click a resistor to remove it.");
    instruction.setCharacterSize(13);
    instruction.setFillColor(sf::Color(130, 155, 170));
    instruction.setPosition({ 90, 530 });

    window.draw(instruction);
}

void drawGrid(sf::RenderWindow& window)
{
    sf::Color gridColor(30, 42, 49);

    for (int x = 80; x < 734; x += 20)
    {
        sf::RectangleShape line({ 1, 382 });
        line.setPosition({ static_cast<float>(x), 171 });
        line.setFillColor(gridColor);

        window.draw(line);
    }

    for (int y = 180; y < 554; y += 20)
    {
        sf::RectangleShape line({ 666, 1 });
        line.setPosition({ 67, static_cast<float>(y) });
        line.setFillColor(gridColor);

        window.draw(line);
    }
}

void drawScrews(sf::RenderWindow& window)
{
    sf::Vector2f positions[4] = { { 53, 53 },{ 747, 53 },{ 53, 747 },{ 747, 747 } };

    for (int i = 0; i < 4; i++)
    {
        sf::CircleShape screw(5);
        screw.setOrigin({ 5, 5 });
        screw.setPosition(positions[i]);
        screw.setFillColor(sf::Color(110, 130, 140));
        screw.setOutlineColor(sf::Color(20, 25, 30));
        screw.setOutlineThickness(1);

        window.draw(screw);

        sf::RectangleShape slot({ 6, 2 });
        slot.setOrigin({ 3, 1 });
        slot.setPosition(positions[i]);
        slot.setFillColor(sf::Color(40, 50, 60));
        slot.setRotation(sf::degrees(45));

        window.draw(slot);
    }
}

void drawSwitchStates(sf::RenderWindow& window, const sf::Font& font, const bool switches[3])
{
    float switchPositions[3] = { 380, 520, 660 };

    for (int i = 0; i < 3; i++)
    {
        sf::Text state(font, "OFF");
        state.setCharacterSize(11);
        state.setFillColor(sf::Color(255, 165, 50));
        state.setPosition({ switchPositions[i] - 30, 305 });

        if (switches[i])
        {
            state.setString("ON");
            state.setFillColor(sf::Color(50, 220, 130));
        }

        window.draw(state);
    }
}

void drawAccessMessage(sf::RenderWindow& window, const sf::Font& font, float doorProgress, bool doorUnlocked)
{
    if (doorUnlocked)
    {
        if (doorProgress >= 1.0f)
        {
            sf::Text message(font, "ACCESS GRANTED");
            message.setCharacterSize(10);
            message.setFillColor(sf::Color(50, 220, 130));

            sf::FloatRect bounds = message.getLocalBounds();

            message.setOrigin({ bounds.position.x + bounds.size.x / 2, bounds.position.y + bounds.size.y / 2 });
            message.setPosition({ 620, 680 });

            window.draw(message);
        }
    }
}




void drawInventory(sf::RenderWindow& w, const sf::Font& font, const Board& b,
                   const CircuitResult& r, sf::Vector2i mouse)
{
    using C = sf::Color;
    const C mint(62,228,162), blue(106,202,236), grey(140,163,178), dark(23,35,43);
    auto box = [&](float x,float y,float a,float h,C fill,C edge) {
        sf::RectangleShape shape({a,h});
        shape.setOrigin({a/2,h/2});
        shape.setPosition({x,y});
        shape.setFillColor(fill);
        shape.setOutlineThickness(1.5f);
        shape.setOutlineColor(edge);
        w.draw(shape);
    };
    auto label = [&](float x,float y,std::string str,C color,unsigned size=14) {
        sf::Text text(font,str,size);
        auto bounds=text.getLocalBounds();
        text.setOrigin(bounds.position+bounds.size/2.f);
        text.setPosition({x,y});
        text.setFillColor(color);
        w.draw(text);
    };
    auto part = [&](float x,float y,int ohms,bool vertical,bool ghost) {
        C body(44,76,88,ghost ? 190 : 255);
        box(x,y,vertical?38.f:72.f,vertical?54.f:32.f,body,ghost?mint:blue);
        label(x,y,std::to_string(ohms)+(vertical?"":" Ohm"),C::White,15);
    };
    label(382,608,"TOTAL RESISTANCE",blue,15);
    const char* status = r.isOpen ? "OPEN CIRCUIT" : checkDoor(r) ? "IN RANGE" :
                         r.resistance < 4.5 ? "TOO LOW" : "TOO HIGH";
    label(382,656,status,checkDoor(r)?mint:grey,16);
    box(400,851,720,142,dark,grey);
    label(400,802,"RESISTORS    /    Drag to swap or return here    /    R to reset",blue,15);
    int target=Board::socket(mouse.x,mouse.y);
    for(int k=0;k<6;++k) {
        float x=117.f+113*k;
        int value=2*k+2;
        box(x,865,101,80,C(30,46,57),b.held && mouse.y>=780?mint:C(67,90,102));
        if(b.used(value) || b.held==value)
            label(x,865,std::to_string(value)+" Ohm",grey);
        else part(x,865,value,false,false);
    }
    for(int i=0;i<3;++i) {
        float x=380.f+140*i;
        bool occupied=b.slots[i] && b.origin!=i;
        C edge=b.held?(i==target?mint:blue):(r.branchCurrent[i]>0?mint:grey);
        box(x,420,72,76,dark,edge);
        label(x+32,364,"R"+std::to_string(i+1),grey,13);
        if(occupied) {
            box(x,420,2,75,edge,edge);
            part(x,420,b.slots[i],true,false);
        }
        else label(x,420,"+",edge,23);
    }
    if(b.held) part(float(mouse.x),float(mouse.y),b.held,target>=0,true);
}


