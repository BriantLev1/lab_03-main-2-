/***********************************************************************
 * Header File:
 *    QUEEN
 * Author:
 *    Eric Petersen & Briant Woolley
 * Summary:
 *    The queen class
 ************************************************************************/

#pragma once

#include "piece.h"

/***************************************************
 * QUEEN
 * Her Highness
 ***************************************************/
class Queen : public Piece
{
   public:
      Queen(const Position &pos, bool isWhite) : Piece(pos, isWhite) {}
      Queen(int c, int r, bool isWhite) : Piece(c, r, isWhite) {}
      ~Queen() {}
      PieceType getType() const { return PieceType::QUEEN; }
      void getMoves(set<Move> &moves, const Board &board) const;
      void display(ogstream *pgout) const;
};