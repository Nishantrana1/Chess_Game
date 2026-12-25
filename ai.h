#pragma once
#include "rules.h"

Move findBestMove(const Board& b, const CastleState& cs, bool white, int depth);