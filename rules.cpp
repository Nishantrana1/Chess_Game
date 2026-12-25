#include<bits/stdc++.h>
#include<algorithm>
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
bool kingMove  (const Board& b, int fr, int fc, int tr, int tc, const CastleState& cs) {
    int sr = tr - fr;      // signed
    int sc = tc - fc;
    int dr = abs(sr);      // absolute
    int dc = abs(sc);
    char piece = b[fr][fc];
    // white kingside 
    if (piece == 'K' && fr == 7 && fc == 4 && dr == 0 && dc == 2 && !cs.wKingMoved && !cs.wRookHMoved && b[7][7] == 'R' && b[7][5] == ' ' && b[7][6] == ' '){
        return true;
    }

    // white queenside
    if (piece == 'K' && fr == 7 && fc == 4 && dr == 0 && dc == -2 && !cs.wKingMoved && !cs.wRookAMoved && b[7][0] == 'R' && b[7][1] == ' ' && b[7][2] == ' '&& b[7][3] == ' '){
        return true;
    }

    // black kingside
    if (piece == 'k' && fr == 0 && fc == 4 && dr == 0 && dc == 2 && !cs.bKingMoved && !cs.bRookHMoved && b[0][7] == 'r' && b[0][5] == ' ' && b[0][6] == ' '){
        return true;
    }

    // black queenside
    if (piece == 'k' && fr == 0 && fc == 4 && dr == 0 && dc == -2 && !cs.bKingMoved && !cs.bRookAMoved && b[0][0] == 'r' && b[0][1] == ' ' && b[0][2] == ' '&& b[0][3] == ' '){
        return true;
    }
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



// true if any piece of the given color could capture on square (r, c)
bool isSquareAttacked(const Board& b, int r, int c, bool byWhite)
{
    for (int fr = 0; fr < 8; fr++)
    {
        for (int fc = 0; fc < 8; fc++)
        {
            char p = b[fr][fc];
            if (p == ' ' || isWhite(p) != byWhite) continue;

            switch (tolower(p))
            {
                case 'p':
                {
                    int dir = byWhite ? -1 : 1;
                    if (r - fr == dir && abs(c - fc) == 1) return true;
                    break;
                }
                case 'n': if (knightMove(b, fr, fc, r, c)) return true; break;
                case 'b': if (bishopMove(b, fr, fc, r, c)) return true; break;
                case 'r': if (rookMove(b, fr, fc, r, c))   return true; break;
                case 'q': if (rookMove(b, fr, fc, r, c) || bishopMove(b, fr, fc, r, c)) return true; break;
                case 'k':
                    if (abs(r - fr) <= 1 && abs(c - fc) <= 1) return true;
                    break;
            }
        }
    }
    return false;
}


// check if the king in check?
bool isInCheck(const Board& b, bool white)
{
    char king = white ? 'K' : 'k';

    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            if (b[r][c] == king)
                return isSquareAttacked(b, r, c, !white);
        }
    }
    return false;   // king not found (shouldn't happen)
}






bool leavesKingInCheck(const Board& b, int fr, int fc, int tr, int tc)
{
    Board copy = b;                  // a full copy
    copy[tr][tc] = copy[fr][fc];
    copy[fr][fc] = ' ';
    return isInCheck(copy, isWhite(b[fr][fc]));
}


// the real "legal move" the GUI should use from now on
bool isFullyLegal(const Board& b, int fr, int fc, int tr, int tc, const CastleState& cs)
{
    return isLegalMove(b, fr, fc, tr, tc, cs) && !leavesKingInCheck(b, fr, fc, tr, tc);
}




// when the king in the check is it has any legal move?
bool hasAnyLegalMove(const Board& b, bool white, const CastleState& cs)
{
    for (int fr = 0; fr < 8; fr++)
    {
        for (int fc = 0; fc < 8; fc++)
        {
            char p = b[fr][fc];
            if (p == ' ' || isWhite(p) != white) continue;   // skip empty and enemy pieces

            for (int tr = 0; tr < 8; tr++)
            {
                for (int tc = 0; tc < 8; tc++)
                {
                    if (isFullyLegal(b, fr, fc, tr, tc, cs))
                        return true;
                }
            }
        }
    }
    return false;   // no move found
}



// computer think
void applyMove(Board& b, CastleState& cs, const Move& m)
{
    char piece = b[m.fr][m.fc];
    b[m.tr][m.tc] = piece;
    b[m.fr][m.fc] = ' ';

    // castling: move the rook too
    if (tolower(piece) == 'k' && abs(m.tc - m.fc) == 2)
    {
        if (m.tc == 6) { b[m.tr][5] = b[m.tr][7]; b[m.tr][7] = ' '; }
        else           { b[m.tr][3] = b[m.tr][0]; b[m.tr][0] = ' '; }
    }

    // has-moved flags
    if (m.fr == 7 && m.fc == 4) cs.wKingMoved = true;
    if (m.fr == 0 && m.fc == 4) cs.bKingMoved = true;
    if ((m.fr == 7 && m.fc == 0) || (m.tr == 7 && m.tc == 0)) cs.wRookAMoved = true;
    if ((m.fr == 7 && m.fc == 7) || (m.tr == 7 && m.tc == 7)) cs.wRookHMoved = true;
    if ((m.fr == 0 && m.fc == 0) || (m.tr == 0 && m.tc == 0)) cs.bRookAMoved = true;
    if ((m.fr == 0 && m.fc == 7) || (m.tr == 0 && m.tc == 7)) cs.bRookHMoved = true;

    // the computer always promotes to a queen
    if (piece == 'P' && m.tr == 0) b[m.tr][m.tc] = 'Q';
    if (piece == 'p' && m.tr == 7) b[m.tr][m.tc] = 'q';
}




vector<Move> generateMoves(const Board& b, bool white, const CastleState& cs)
{
    vector<Move> moves;
    for (int fr = 0; fr < 8; fr++)
        for (int fc = 0; fc < 8; fc++)
        {
            char p = b[fr][fc];
            if (p == ' ' || isWhite(p) != white) continue;

            for (int tr = 0; tr < 8; tr++)
                for (int tc = 0; tc < 8; tc++)
                    if (isFullyLegal(b, fr, fc, tr, tc, cs))
                        moves.push_back({fr, fc, tr, tc});
        }

    // captures first: this makes alpha-beta prune much more
    stable_partition(moves.begin(), moves.end(),
        [&](const Move& m) { return b[m.tr][m.tc] != ' '; });
    return moves;
}





// main function that call the piece move functions.
bool isLegalMove(const vector<vector<char>>& board,int fr, int fc, int tr, int tc, const CastleState& cs)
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
        case 'k': return kingMove(board, fr, fc, tr, tc,cs);
        case 'p': return pawnMove(board, fr, fc, tr, tc);
    }



    return false;
}

