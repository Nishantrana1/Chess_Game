#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;
int main()
{
    RenderWindow window(
        VideoMode({800, 800}),
        "Chess Board"
    );

    RectangleShape block({500.f,500.f});
    block.setFillColor(Color::Green);
    block.setPosition({300.f, 300.f});
    block.setOutlineColor(Color::White);
    block.setOutlineThickness(3.f);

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
        window.display();
    }

    return 0;
}
