#include<bits/stdc++.h>
#include"rules.h"
using namespace std;

typedef vector<vector<char>> Board;


bool isWhite(char p) { return isupper(p); }

// each piece function..
bool rookMove  (const Board& b, int fr, int fc, int tr, int tc) { return false; }
bool bishopMove(const Board& b, int fr, int fc, int tr, int tc) { return false; }
bool knightMove(const Board& b, int fr, int fc, int tr, int tc) { return false; }
bool kingMove  (const Board& b, int fr, int fc, int tr, int tc) { return false; }
bool pawnMove  (const Board& b, int fr, int fc, int tr, int tc) { return false; }

bool isLegalMove(const vector<vector<char>>& board,int fr, int fc, int tr, int tc)
{
    char piece=board[fr][fc];
    char target=board[tr][tc];


 switch (tolower(piece))
    {
        case 'r': return rookMove(board, fr, fc, tr, tc);
        case 'b': return bishopMove(board, fr, fc, tr, tc);
        case 'q': return rookMove(board, fr, fc, tr, tc) || bishopMove(board, fr, fc, tr, tc);
        case 'n': return knightMove(board, fr, fc, tr, tc);
        case 'k': return kingMove(board, fr, fc, tr, tc);
        case 'p': return pawnMove(board, fr, fc, tr, tc);
    }
    return false;
}

