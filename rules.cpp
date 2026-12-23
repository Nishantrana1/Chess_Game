#include<bits/stdc++.h>
#include"rules.h"
using namespace std;

typedef vector<vector<char>> Board;


bool isWhite(char p) { return isupper(p); }
// true if every square strictly BETWEEN start and end is empty
bool pathClear(const Board& b, int fr, int fc, int tr, int tc)
{
    int stepR = (tr > fr) - (tr < fr);
    int stepC = (tc > fc) - (tc < fc);

    int r = fr + stepR;
    int c = fc + stepC;
    while (r != tr || c != tc)
    {
        if (b[r][c] != ' ') return false;
        r += stepR;
        c += stepC;
    }
    return true;
}
bool rookMove  (const Board& b, int fr, int fc, int tr, int tc) {
    int dr=tr-fr;
    int dc=tc-fc;
    if((dc==0 || dr==0) && !(dr==0 && dc==0) &&pathClear(b, fr, fc, tr, tc)){
        return true;
    }
    return false; }

    //bishop mmove function
bool bishopMove(const Board& b, int fr, int fc, int tr, int tc) {
    int dr=tr-fr;
    int dc=tc-fc;
    if(abs(dr)==abs(dc)&& !(dr==0&&dc==0)&& pathClear(b, fr, fc, tr, tc)){
    return true;} 
    return false; }


// king move function
bool kingMove  (const Board& b, int fr, int fc, int tr, int tc) {
    int dr = abs(tr - fr);
    int dc = abs(tc - fc); 
    return dr<=1&& dc<=1 && !(dr==0&&dc==0);
}

// knight move function.
bool knightMove(const Board& b, int fr, int fc, int tr, int tc) {
    int dr = abs(tr - fr);
    int dc = abs(tc - fc);
    return (dr == 2 && dc == 1) || (dr == 1 && dc == 2);}


// pawn move function
bool pawnMove  (const Board& b, int fr, int fc, int tr, int tc) {
    char piece = b[fr][fc];
    char target = b[tr][tc];

    int dr = tr - fr;
    int dc = tc - fc;

    
    int dir = isWhite(piece) ? -1 : 1;
    int startRow = isWhite(piece) ? 6 : 1;
    // move one piece at a time.
    if (dc == 0 && dr == dir && target == ' ')
        return true;
    // if it's first pawn move then you can move two steps
    else if(dc ==0 && fr==startRow && dr== 2*dir &&b[fr + dir][fc] == ' ' && target==' '){
        return true;
    }
    // pawn cut side piece
    if(abs(dc)==1 &&dr==dir && target!=' '&& isWhite(piece)!=isWhite(target)){
        return true;
    }

    return false;
}



bool isLegalMove(const vector<vector<char>>& board,int fr, int fc, int tr, int tc)
{
    
    char piece=board[fr][fc];
    char target=board[tr][tc];

    // can't capture out own piece
    if (target != ' ' && isWhite(piece) == isWhite(target)){
    return false;}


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

