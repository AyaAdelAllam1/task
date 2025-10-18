// task.cpp
// SFML version: any ÕœÌÀ… (2.5.x works)
// ÷⁄ Â–« «·„·› ›Ì „‘—Ê⁄ Visual Studio „—»Êÿ »‹ SFML (sfml-graphics, sfml-window, sfml-system)

#include <SFML/Graphics.hpp>

int main()
{
    const unsigned int WINDOW_SIZE = 600;
    sf::RenderWindow window(sf::VideoMode(WINDOW_SIZE, WINDOW_SIZE), "House - task.cpp");
    window.setFramerateLimit(60);

    // Colors („’„„… · ‘«»Â «·’Ê—…)
    sf::Color darkGrayBackground(38, 38, 38);      // „ÕÌÿ Œ«—ÃÌ
    sf::Color whitePaper(255, 255, 255);           // «·≈ÿ«— «·√»Ì÷ «·œ«Œ·Ì
    sf::Color bodyOrange(255, 146, 8);             // Ã”„ «·»Ì  (»— ﬁ«·Ì)
    sf::Color roofRed(230, 36, 36);                // «·”ﬁ› (√Õ„—)
    sf::Color windowDoorYellow(253, 214, 18);      // «·‰Ê«›– Ê«·»«» (√’›—)
    sf::Color outlineBlack(0, 0, 0);               // ÕœÊœ ”Êœ«¡

    // --- White inner frame („À· «·Ê—ﬁ… œ«Œ· «·Œ·›Ì…) ---
    sf::RectangleShape whiteFrame(sf::Vector2f(360.0f, 400.0f)); // width=480-120=360, height=500-100=400
    whiteFrame.setPosition(120.0f, 100.0f);
    whiteFrame.setFillColor(whitePaper);

    // thin black border around white frame
    sf::RectangleShape whiteFrameBorder(whiteFrame);
    whiteFrameBorder.setFillColor(sf::Color::Transparent);
    whiteFrameBorder.setOutlineColor(outlineBlack);
    whiteFrameBorder.setOutlineThickness(2.5f);

    // --- House body ---
    sf::RectangleShape body(sf::Vector2f(280.0f, 220.0f)); // width=440-160=280, height=360-140=220
    body.setPosition(160.0f, 140.0f);
    body.setFillColor(bodyOrange);
    // thick black outline
    body.setOutlineColor(outlineBlack);
    body.setOutlineThickness(8.0f);

    // Because SFML draws outline outside shape, to get visually similar result
    // we leave as is (gives bold border like in image).

    // --- Roof (convex polygon) ---
    sf::ConvexShape roof;
    roof.setPointCount(5);
    roof.setPoint(0, sf::Vector2f(150.0f, 360.0f)); // left outer
    roof.setPoint(1, sf::Vector2f(300.0f, 470.0f)); // peak
    roof.setPoint(2, sf::Vector2f(450.0f, 360.0f)); // right outer
    roof.setPoint(3, sf::Vector2f(440.0f, 360.0f)); // right top on body
    roof.setPoint(4, sf::Vector2f(160.0f, 360.0f)); // left top on body
    roof.setFillColor(roofRed);
    roof.setOutlineColor(outlineBlack);
    roof.setOutlineThickness(8.0f);

    // --- Left window ---
    const float winSize = 60.0f;
    sf::RectangleShape leftWindow(sf::Vector2f(winSize, winSize));
    leftWindow.setOrigin(winSize / 2.0f, winSize / 2.0f);
    leftWindow.setPosition(220.0f, 290.0f);
    leftWindow.setFillColor(windowDoorYellow);
    leftWindow.setOutlineColor(outlineBlack);
    leftWindow.setOutlineThickness(7.0f);

    // --- Right window ---
    sf::RectangleShape rightWindow(leftWindow);
    rightWindow.setPosition(380.0f, 290.0f);

    // --- Door (center) ---
    const float doorW = 60.0f, doorH = 110.0f;
    sf::RectangleShape door(sf::Vector2f(doorW, doorH));
    door.setOrigin(doorW / 2.0f, 0.0f); // origin at top-center of door? We'll align bottom to y=140
    door.setPosition(300.0f, 140.0f); // position uses origin: this places top-left at (300- doorW/2,140)
    // But we want the door bottom at y=140. So instead set position bottom-left properly:
    door.setOrigin(doorW / 2.0f, 0.0f);
    door.setPosition(300.0f, 140.0f);
    // To make door extend upward from y=140, we will move it up by doorH (since origin at top)
    door.setPosition(300.0f, 140.0f); // top-edge at y=140
    // set fill and outline
    door.setFillColor(windowDoorYellow);
    door.setOutlineColor(outlineBlack);
    door.setOutlineThickness(8.0f);

    // Actually, better to place door with bottom aligned at y=140.
    // We'll create a transform rectangle for precise placement:
    sf::RectangleShape doorCorrect(sf::Vector2f(doorW, doorH));
    doorCorrect.setFillColor(windowDoorYellow);
    doorCorrect.setOutlineColor(outlineBlack);
    doorCorrect.setOutlineThickness(8.0f);
    // bottom aligns to y=140 -> top y = 140 + (outline is drawn outward) so we position top at 140
    doorCorrect.setPosition(300.0f - doorW / 2.0f, 140.0f); // top-left at (center - w/2, 140)
    // But we need door to extend upward (so top-left.y should be 140). In the OpenGL version earlier top-left was 140,
    // but visually we want door bottom at 140. To match earlier GL, body bottom at y=140 and door sits on it upwards.
    // So set door top-left y = 140, and door extends up by doorH.
    doorCorrect.setPosition(300.0f - doorW / 2.0f, 140.0f);

    // However SFML draws shapes from top-left by default, and y increases downward ó so to extend upward we must place
    // the door's top at (140 + (body height - doorH)) BUT to match the earlier coordinates we will compute correctly:
    // body bottom is at y=140 (in earlier coordinates y increases upward). SFML's origin is top-left and y increases downward.
    // To avoid confusion, we will adopt the same coordinate system by flipping Y when drawing:
    // Simpler approach: compute positions using the same numbers but convert to SFML coordinates where origin is top-left:
    // We'll switch to a helper that maps original coordinates (0..600 with origin bottom-left) to SFML (origin top-left).

    // ---- Setup a lambda to convert coordinates ----
    auto toSF = [](sf::Vector2f v) -> sf::Vector2f {
        // input v: (x, y) with origin at bottom-left (like earlier design), output: top-left origin for SFML
        return sf::Vector2f(v.x, 600.0f - v.y);
        };

    // Recreate shapes using bottom-left origin coordinates (matching earlier design)
    // White frame: placed at (120,100) bottom-left in earlier coords -> top-left in SFML is (120, 600- (100+400)) = (120,100)
    // For clarity, rebuild all shapes with proper conversion:

    // White frame (rebuild)
    sf::RectangleShape wf(sf::Vector2f(360.0f, 400.0f));
    wf.setPosition(toSF(sf::Vector2f(120.0f, 500.0f))); // top-left = (x, 600 - (y_top)) ; y_top = 100 + height = 500
    wf.setFillColor(whitePaper);
    sf::RectangleShape wfBorder(wf);
    wfBorder.setFillColor(sf::Color::Transparent);
    wfBorder.setOutlineColor(outlineBlack);
    wfBorder.setOutlineThickness(2.5f);

    // Body (rebuild): body bottom-left (160,140), top-right (440,360) -> width 280, height 220
    sf::RectangleShape body2(sf::Vector2f(280.0f, 220.0f));
    // top-left y for SFML = 600 - (140 + 220) = 600 - 360 = 240
    body2.setPosition(160.0f, 600.0f - 360.0f); // (160,240)
    body2.setFillColor(bodyOrange);
    body2.setOutlineColor(outlineBlack);
    body2.setOutlineThickness(8.0f);

    // Roof (rebuild using converted points)
    sf::ConvexShape roof2;
    roof2.setPointCount(5);
    roof2.setPoint(0, toSF(sf::Vector2f(150.0f, 360.0f)));
    roof2.setPoint(1, toSF(sf::Vector2f(300.0f, 470.0f)));
    roof2.setPoint(2, toSF(sf::Vector2f(450.0f, 360.0f)));
    roof2.setPoint(3, toSF(sf::Vector2f(440.0f, 360.0f)));
    roof2.setPoint(4, toSF(sf::Vector2f(160.0f, 360.0f)));
    roof2.setFillColor(roofRed);
    roof2.setOutlineColor(outlineBlack);
    roof2.setOutlineThickness(8.0f);

    // Windows (rebuild)
    sf::RectangleShape leftWin2(sf::Vector2f(winSize, winSize));
    leftWin2.setOrigin(winSize / 2.0f, winSize / 2.0f);
    leftWin2.setPosition(toSF(sf::Vector2f(220.0f, 290.0f)));
    leftWin2.setFillColor(windowDoorYellow);
    leftWin2.setOutlineColor(outlineBlack);
    leftWin2.setOutlineThickness(7.0f);

    sf::RectangleShape rightWin2 = leftWin2;
    rightWin2.setPosition(toSF(sf::Vector2f(380.0f, 290.0f)));

    // Door (rebuild with bottom aligned to y=140)
    sf::RectangleShape door2(sf::Vector2f(doorW, doorH));
    // top-left y = 600 - (140 + doorH)  (since door bottom y = 140 in bottom-left coords)
    float doorTopY = 600.0f - (140.0f + doorH);
    door2.setPosition(300.0f - doorW / 2.0f, doorTopY);
    door2.setFillColor(windowDoorYellow);
    door2.setOutlineColor(outlineBlack);
    door2.setOutlineThickness(8.0f);

    // Small thick black base line under the house (draw as rectangle)
    sf::RectangleShape baseLine(sf::Vector2f(280.0f, 8.0f)); // width same as body, thickness ~8
    // place it slightly below body bottom: body bottom y = 140 -> in SFML top-left = 600 - (140 + 8) ??? We'll place at y = 600 - (140 + 8)
    baseLine.setPosition(160.0f, 600.0f - (140.0f + 8.0f));
    baseLine.setFillColor(outlineBlack);

    // Main loop
    while (window.isOpen())
    {
        sf::Event ev;
        while (window.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed) window.close();
            if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Escape) window.close();
        }

        window.clear(darkGrayBackground);

        // draw white inner paper and its border
        window.draw(wf);
        window.draw(wfBorder);

        // draw house parts
        window.draw(roof2);
        window.draw(body2);

        // windows & door
        window.draw(leftWin2);
        window.draw(rightWin2);
        window.draw(door2);

        // base line
        window.draw(baseLine);

        // small black border around the white frame already drawn (wfBorder)

        window.display();
    }

    return 0;
}
