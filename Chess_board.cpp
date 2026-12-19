#include <SFML/Graphics.hpp>
#include <bits/stdc++.h>
#include "setup.h"

using namespace sf;
using namespace std;
int main() {
  RenderWindow window(VideoMode({680, 780}), "Chess Board");

  // Main text for Board
  Font font;
  if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    return -1;
  Text text(font, "Hello Chess!", 32);
  text.setFillColor(Color::White);
  text.setPosition({240.f, 20.f});


  // col naming & Raw naming;
  Text label(font, "", 24);
  label.setFillColor(Color::White);

  const float top = 100.f; // space above the board for the title
  const float margin = 40.f; // space for labels


  // Main board
  const float tile = 75.f;
  RectangleShape square({tile, tile});

  
  // Getting Input from the setup.h file.
  auto board = createBoard();
  map<char, Texture> textures;
  string pieces = "KQRBNPkqrbnp";

  // Getting the right Piece.
  for (char c : pieces) {
    string color = isupper(c) ? "w" : "b";
    string path = "Assets/" + color + (char)toupper(c) + ".png";
    if (!textures[c].loadFromFile(path))
      return -1;}
  Sprite sprite(textures['P']);


  // calling the main loop;
  while (window.isOpen()) {
    // if we cut from top then window goes off
    while (const optional event = window.pollEvent()) {
      if (event->is<Event::Closed>())
        window.close();
    }

    window.clear(Color::Black);
    // Main loop for the Board gird
    for (int row = 0; row < 8; row++) {
      for (int col = 0; col < 8; col++) {
        square.setPosition({margin + col * tile, top + row * tile});

        if ((row + col) % 2 == 0) {
          square.setFillColor(Color(255, 255, 255));
        } else {
          square.setFillColor(Color(0, 204, 0));
        }
        window.draw(square);





        // Place the pieces on the Board:
         char piece = board[row][col];
        if (piece == ' ') continue;
        sprite.setTexture(textures[piece]);
        sprite.setScale({tile / textures[piece].getSize().x,
                         tile / textures[piece].getSize().y});
        sprite.setPosition({margin + col * tile, top + row * tile});
        window.draw(sprite);
      }
    }

    for (int col = 0; col < 8; col++) {
      label.setString(string(1, 'a' + col));
      label.setPosition(
          {margin + col * tile + tile / 2.f - 7.f, top + 8 * tile + 5.f});
      window.draw(label);
    }
    for (int row = 0; row < 8; row++) {
      label.setString(to_string(8 - row));
      label.setPosition(
          {margin / 2.f - 5.f, top + row * tile + tile / 2.f - 15.f});
      window.draw(label);
    }

    window.draw(text);
    window.display();
  }

  return 0;
}
