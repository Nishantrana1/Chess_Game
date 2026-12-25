#include <SFML/Graphics.hpp>
#include <bits/stdc++.h>
#include "setup.h"
#include "rules.h"
#include "ai.h"

using namespace sf;
using namespace std;



// helper to center text in box
void centerTextInBox(Text& t, const RectangleShape& box)
{
    FloatRect tb = t.getLocalBounds();
    t.setOrigin({tb.position.x + tb.size.x / 2.f, tb.position.y + tb.size.y / 2.f});
    FloatRect bb = box.getGlobalBounds();
    t.setPosition({bb.position.x + bb.size.x / 2.f, bb.position.y + bb.size.y / 2.f});
}




// gives value to each piece
int pieceValue(char p)
{
    switch (tolower(p))
    {
        case 'p': return 1;
        case 'n': return 3;
        case 'b': return 3;
        case 'r': return 5;
        case 'q': return 9;
    }
    return 0;   // empty square or king
}


int main() {
  RenderWindow window(VideoMode({680, 780}), "Chess Board");

  // Main text for Board
  Font font;
  if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    return -1;
  Text text(font, "", 32);
  text.setFillColor(Color::White);
  text.setPosition({240.f, 20.f});

    // the score text appear on board;
    Text scoreText(font, "", 22);
    scoreText.setFillColor(Color::White);


// menu screen
    enum class Screen { Menu, Playing };
Screen screen = Screen::Menu;
string menuMessage = "";






// main menu for the object
RectangleShape twoPlayerBtn({300.f, 70.f});
twoPlayerBtn.setPosition({190.f, 300.f});          // (680 - 300) / 2 = 190
twoPlayerBtn.setFillColor(Color(70, 160, 70));

RectangleShape computerBtn({300.f, 70.f});
computerBtn.setPosition({190.f, 400.f});
computerBtn.setFillColor(Color(70, 110, 180));

Text twoPlayerText(font, "Play Two Player", 26);
Text computerText(font, "Play with Computer", 26);
centerTextInBox(twoPlayerText, twoPlayerBtn);
centerTextInBox(computerText, computerBtn);

Text menuTitle(font, "Chess", 64);
menuTitle.setFillColor(Color::White);
menuTitle.setOrigin({menuTitle.getLocalBounds().size.x / 2.f, 0.f});
menuTitle.setPosition({340.f, 120.f});

Text menuInfo(font, "", 22);
menuInfo.setFillColor(Color(255, 200, 80));







  // col naming & Raw naming;
  Text label(font, "", 24);
  label.setFillColor(Color::White);

  const float top = 100.f; // space above the board for the title
  const float margin = 40.f; // space for labels



// new game button
    RectangleShape newGameButton({130.f, 40.f});
    newGameButton.setPosition({510.f, 740.f});
    newGameButton.setFillColor(Color(70, 160, 70));

    Text buttonText(font, "New Game", 20);
    buttonText.setFillColor(Color::White);
    buttonText.setPosition({525.f, 750.f});



  // Main board
  const float tile = 75.f;
  RectangleShape square({tile, tile});

 // game over flag;
  bool gameOver = false;
    string gameOverText = "";

  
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


  int selRow = -1;
  int selCol = -1;

// these variable for the promotion when a pawn reach 
  bool promoting = false;
  int promoRow = -1;
  int promoCol = -1;

  // white always start the chess means it's white turn
  bool whiteTurn = true;


  int whiteScore = 0;   // points white has captured
  int blackScore = 0;   // points black has captured

 
 
// call the rules fulle 
CastleState cs;



 // ai feature.
bool vsComputer = false;


  // calling the main loop;
  while (window.isOpen()) {

    // if we cut from top then window goes off
    while (const optional event = window.pollEvent()) {
      if (event->is<Event::Closed>())   
       window.close();



// handle the menu clicks
if (screen == Screen::Menu)
{
    if (const auto* m = event->getIf<Event::MouseButtonPressed>())
    {
        if (m->button == Mouse::Button::Left)
        {
            Vector2f p(m->position);
            if (twoPlayerBtn.getGlobalBounds().contains(p))
            {
                vsComputer = false;
                screen = Screen::Playing;
            }
            else if (computerBtn.getGlobalBounds().contains(p))
            {
                vsComputer = true;
                screen = Screen::Playing;
            }
        }
    }
    continue;
}



       if (const auto* btn = event->getIf<Event::MouseButtonPressed>())
{
    if (btn->button == Mouse::Button::Left &&
        newGameButton.getGlobalBounds().contains(Vector2f(btn->position)))
    {
        board = createBoard();
        cs = CastleState();
        selRow = -1;
        selCol = -1;
        whiteTurn = true;
        promoting = false;
        promoRow = -1;
        promoCol = -1;
        gameOver = false;
        gameOverText = "";
        whiteScore = 0;
        blackScore = 0;
    }
}


   if (const auto* click = event->getIf<Event::MouseButtonPressed>())
{
    if (click->button == Mouse::Button::Left && !gameOver && !(vsComputer && !whiteTurn))
    {
        float x = click->position.x;
        float y = click->position.y;

        if (promoting)
        {
            // popup click
            float boxX = margin + 2 * tile;
            float boxY = top + 3.5f * tile;

            if (x >= boxX && x < boxX + 4 * tile && y >= boxY && y < boxY + tile)
            {
                int index = (x - boxX) / tile;
                string choices = "qrbn";
                char pick = choices[index];

                bool white = isupper(board[promoRow][promoCol]);
                board[promoRow][promoCol] = white ? (char)toupper(pick) : pick;

                int gain = pieceValue(board[promoRow][promoCol]) - 1;   // new piece value minus the pawn
                if (white) whiteScore += gain;
                else       blackScore += gain;


                promoting = false;
            }
        }
          // ignore clicks outside the board
      else if (x >= margin && x < margin + 8 * tile &&
            y >= top    && y < top + 8 * tile){
            int col = (x - margin) / tile;
            int row = (y - top) / tile;


    // nothing is selected yet
    if (selRow == -1){
    char piece = board[row][col];
    bool isWhitePiece=isupper(piece);

    if (piece != ' ' && isWhitePiece == whiteTurn)
    {
        selRow = row;
        selCol = col;
    }
  }
    else{
     if (promoting)
{
    // popup pick the piece
    float x = click->position.x;
    float y = click->position.y;

    float boxX = margin + 2 * tile;
    float boxY = top + 3.5f * tile;

    if (x >= boxX && x < boxX + 4 * tile && y >= boxY && y < boxY + tile)
    {
        int index = (x - boxX) / tile;
        string choices = "qrbn";
        char pick = choices[index];

        bool white = isupper(board[promoRow][promoCol]);
        board[promoRow][promoCol] = white ? (char)toupper(pick) : pick;

        // new promotion gain = new piece value - 1 (the pawn it replaces)
        if (white) whiteScore += pieceValue(pick) - 1;
        else       blackScore += pieceValue(pick) - 1;


        promoting = false;
    }
}
else if (x >= margin && x < margin + 8 * tile &&
         y >= top && y < top + 8 * tile)
{
    int col = (x - margin) / tile;
    int row = (y - top) / tile;

    if (selRow == -1)
    {
        // nothing selected yet: pick one of your own pieces
        char piece = board[row][col];
        bool isWhitePiece = isupper(piece);
        if (piece != ' ' && isWhitePiece == whiteTurn)
        {
            selRow = row;
            selCol = col;
        }
    }
    else if (row == selRow && col == selCol)
    {
        // same square again: cancel
        selRow = -1;
        selCol = -1;
    }
    else
    {
        if (isFullyLegal(board, selRow, selCol, row, col, cs))
        {
            char captured = board[row][col];

            board[row][col] = board[selRow][selCol];
            board[selRow][selCol] = ' ';

            if (whiteTurn) whiteScore += pieceValue(captured);
            else           blackScore += pieceValue(captured);

            // castling rook move
            if (tolower(board[row][col]) == 'k' && abs(col - selCol) == 2)
            {
                if (col == 6) { board[row][5] = board[row][7]; board[row][7] = ' '; }
                else          { board[row][3] = board[row][0]; board[row][0] = ' '; }
            }

            // has-moved flags
            if (selRow == 7 && selCol == 4) cs.wKingMoved = true;
            if (selRow == 0 && selCol == 4) cs.bKingMoved = true;
            if ((selRow == 7 && selCol == 0) || (row == 7 && col == 0)) cs.wRookAMoved = true;
            if ((selRow == 7 && selCol == 7) || (row == 7 && col == 7)) cs.wRookHMoved = true;
            if ((selRow == 0 && selCol == 0) || (row == 0 && col == 0)) cs.bRookAMoved = true;
            if ((selRow == 0 && selCol == 7) || (row == 0 && col == 7)) cs.bRookHMoved = true;

            // promotion check
            char moved = board[row][col];
            if ((moved == 'P' && row == 0) || (moved == 'p' && row == 7))
            {
                promoting = true;
                promoRow = row;
                promoCol = col;
            }

            whiteTurn = !whiteTurn;
        }
        selRow = -1;
        selCol = -1;
    }
}


        }
    }
}
}


    } // closes the check  event loop

if (screen == Screen::Menu)
{
    window.clear(Color(30, 30, 30));
    menuInfo.setString(menuMessage);
    menuInfo.setOrigin({menuInfo.getLocalBounds().size.x / 2.f, 0.f});
    menuInfo.setPosition({340.f, 500.f});

    window.draw(menuTitle);
    window.draw(twoPlayerBtn);
    window.draw(twoPlayerText);
    window.draw(computerBtn);
    window.draw(computerText);
    window.draw(menuInfo);
    window.display();
    continue;      // skip everything below (board, status, drawing)
}




    bool whiteInCheck = isInCheck(board, true);
    bool blackInCheck = isInCheck(board, false);

    if (!promoting && !gameOver && !hasAnyLegalMove(board, whiteTurn, cs))
    {
        gameOver = true;
        bool inCheck = whiteTurn ? whiteInCheck : blackInCheck;
        if (inCheck) gameOverText = whiteTurn ? "Checkmate! Black wins" : "Checkmate! White wins";
        else         gameOverText = "Stalemate: draw";
    }





    

    // outside boarder of chess is set to black;
    window.clear(Color::Black);
    // Main loop for the Board gird
    for (int row = 0; row < 8; row++) {
      for (int col = 0; col < 8; col++) {
        square.setPosition({margin + col * tile, top + row * tile});

    if (board[row][col] == 'K' && whiteInCheck)
    square.setFillColor(Color(220, 50, 50));          // red
else if (board[row][col] == 'k' && blackInCheck)
    square.setFillColor(Color(220, 50, 50));          // red
else if ((row + col) % 2 == 0)
    square.setFillColor(Color(255, 255, 255));        // white
else
    square.setFillColor(Color(96, 96, 96));           // grey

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







    // the part where a window appear for piece choices
    if (promoting){
    // 1. dark overlay on the board
    RectangleShape overlay({8 * tile, 8 * tile});
    overlay.setPosition({margin, top});
    overlay.setFillColor(Color(0, 0, 0, 150));
    window.draw(overlay);

    // 2. light box behind the 4 choices
    RectangleShape box({4 * tile, tile});
    box.setPosition({margin + 2 * tile, top + 3.5f * tile});
    box.setFillColor(Color(240, 240, 240));
    window.draw(box);

    bool white = isupper(board[promoRow][promoCol]);
    string choices = "qrbn";

    for (int i = 0; i < 4; i++){
    char ch = white ? (char)toupper(choices[i]) : choices[i];
    sprite.setTexture(textures[ch]);
    sprite.setScale({tile / textures[ch].getSize().x,
                     tile / textures[ch].getSize().y});
    sprite.setPosition({margin + (2 + i) * tile, top + 3.5f * tile});
    window.draw(sprite);
}
}






    // for the col name
    for (int col = 0; col < 8; col++) {
      label.setString(string(1, 'a' + col));
      label.setPosition(
          {margin + col * tile + tile / 2.f - 7.f, top + 8 * tile + 5.f});
      window.draw(label);
    }
    // for the row number name
    for (int row = 0; row < 8; row++) {
      label.setString(to_string(8 - row));
      label.setPosition(
          {margin / 2.f - 5.f, top + row * tile + tile / 2.f - 15.f});
      window.draw(label);
    }





    // Turn wise text appear at top.
    if (whiteTurn)
    text.setString("White's Turn");
    else
    text.setString("Black's Turn");
    if (promoting)
    text.setString("Choose a piece");
    if (gameOver)                          // new, it must come last
    text.setString(gameOverText);
    FloatRect tb = text.getLocalBounds();
text.setOrigin({tb.position.x + tb.size.x / 2.f, 0.f});
text.setPosition({340.f, 20.f});
    window.draw(text);


    // show the difference between the score of players;
    int diff = whiteScore - blackScore;
    if(diff>0){
        scoreText.setString("+"+to_string(diff));
        scoreText.setPosition({margin, 745.f});}
    else if (diff < 0){
    scoreText.setString("+" + to_string(-diff));
    scoreText.setPosition({margin, 65.f});}
    else{
    scoreText.setString("");}

    window.draw(scoreText);

    window.draw(newGameButton);
    window.draw(buttonText);
    window.display();






    if (vsComputer && screen == Screen::Playing && !whiteTurn && !promoting && !gameOver)
{
    Move m = findBestMove(board, cs, false, 3);   // 3 = depth
    if (m.fr != -1)
    {
        char piece    = board[m.fr][m.fc];
        char captured = board[m.tr][m.tc];

        blackScore += pieceValue(captured);
        if (piece == 'p' && m.tr == 7) blackScore += pieceValue('q') - 1;

        applyMove(board, cs, m);
        whiteTurn = true;
    }
}







}// end of main loop



    



  return 0;
}
