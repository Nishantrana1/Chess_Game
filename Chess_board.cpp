#include <SFML/Graphics.hpp>
#include"setup.h"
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
    const float tile=100.f;
    RectangleShape square({tile,tile});
    

    //calling the main loop;
  //  auto board = createBoard();
    while (window.isOpen())
    {
        // if we cut from top then window goes off
        while (const optional event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
                window.close();
        }

        window.clear(Color::Black);
    //Main loop for the Board gird
    for (int row = 0; row < 8; row++)
    {
    for (int col = 0; col < 8; col++)
      {
        square.setPosition({col * tile, row * tile});
    if((row+col)%2==0){
            square.setFillColor(Color(255, 255, 255));
    }else{

        square.setFillColor(Color(0, 204, 0));
    }
      }
        window.draw(square);
        }
  
        window.draw(text);
        window.display();
    }

    return 0;
}
