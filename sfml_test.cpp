#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;
int main()
{
    RenderWindow window(
        VideoMode({600, 700}),
        "Chess Board"
    );

    // Main text for Board
    Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    return -1;
    Text text(font, "Hello Chess!", 32);
    text.setFillColor(sf::Color::White);
    text.setPosition({200.f, 20.f});

    // Main board 
    RectangleShape block({500.f,500.f});
    block.setFillColor(Color(0, 204, 0));
    block.setPosition({50.f, 100.f});
    block.setOutlineColor(Color::White);
    block.setOutlineThickness(20.f);

    while (window.isOpen())
    {
        // if we cut from top then window goes off
        while (const optional event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
                window.close();
        }

        window.clear(Color::Black);
        window.draw(block);
        window.draw(text);
        window.display();
    }

    return 0;
}
