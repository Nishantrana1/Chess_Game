#pragma once
#include<vector>
using namespace std;

struct CastleState
{
    bool wKingMoved  = false;
    bool wRookAMoved = false;   // a-file rook (col 0)
    bool wRookHMoved = false;   // h-file rook (col 7)
    bool bKingMoved  = false;
    bool bRookAMoved = false;
    bool bRookHMoved = false;
};
bool isLegalMove(const vector<vector<char>>& board,int fromRow, int fromCol, int toRow, int toCol, const CastleState& cs);
