#include<bits/stdc++.h>
#include "ai.h"
#include <algorithm>
#include <cctype>
using namespace std;

const int INF = 1000000;

int pieceScore(char p)
{
    switch (tolower(p))
    {
        case 'p': return 100;
        case 'n': return 320;
        case 'b': return 330;
        case 'r': return 500;
        case 'q': return 900;
    }
    return 0;   // king and empty
}

// positive = good for white, negative = good for black
int evaluate(const Board& b)
{
    int score = 0;
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
        {
            char p = b[r][c];
            if (p == ' ') continue;
            score += isupper(p) ? pieceScore(p) : -pieceScore(p);
        }
    return score;
}

int minimax(const Board& b, const CastleState& cs, int depth,
            int alpha, int beta, bool whiteToMove)
{
    if (depth == 0) return evaluate(b);

    vector<Move> moves = generateMoves(b, whiteToMove, cs);

    if (moves.empty())
    {
        if (isInCheck(b, whiteToMove))   // checkmate: sooner is better
            return whiteToMove ? -(100000 + depth) : (100000 + depth);
        return 0;                        // stalemate
    }

    if (whiteToMove)
    {
        int best = -INF;
        for (const Move& m : moves)
        {
            Board nb = b;
            CastleState ncs = cs;
            applyMove(nb, ncs, m);

            int score = minimax(nb, ncs, depth - 1, alpha, beta, false);
            best  = max(best, score);
            alpha = max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    else{
    int best = INF;

    for (const Move& m : moves)
    {
        Board nb = b;
        CastleState ncs = cs;
        applyMove(nb, ncs, m);

        int score = minimax(nb, ncs, depth - 1, alpha, beta, true);

        best  = min(best, score);
        beta  = min(beta, best);

        if (beta <= alpha) break;  // prune
    }

    return best;}
}

Move findBestMove(const Board& b, const CastleState& cs, bool white, int depth)
{
    vector<Move> moves = generateMoves(b, white, cs);
    if (moves.empty()) return {-1, -1, -1, -1};

    Move bestMove = moves[0];
    int bestScore = white ? -INF : INF;

    for (const Move& m : moves)
    {
        Board nb = b;
        CastleState ncs = cs;
        applyMove(nb, ncs, m);

        int score = minimax(nb, ncs, depth - 1, -INF, INF, !white);

        if (white ? score > bestScore : score < bestScore)
        {
            bestScore = score;
            bestMove = m;
        }
    }
    return bestMove;
}