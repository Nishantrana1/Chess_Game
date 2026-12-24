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


bool isInCheck(const vector<vector<char>>& b, bool white);
bool isFullyLegal(const vector<vector<char>>& b, int fr, int fc, int tr, int tc, const CastleState& cs);
bool hasAnyLegalMove(const vector<vector<char>>& b, bool white, const CastleState& cs);


bool isLegalMove(const vector<vector<char>>& board,int fromRow, int fromCol, int toRow, int toCol, const CastleState& cs);
