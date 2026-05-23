/***********************************************************************
 * Header File:
 *    KING
 * Author:
 *    Eric Petersen & Briant Woolley
 * Summary:
 *    The king class
 ************************************************************************/

#pragma once

#include "piece.h"

/***************************************************
 * KING
 * Long Live the King!
 ***************************************************/
class King : public Piece
{
   public:
      King(const Position &pos, bool isWhite) : Piece(pos, isWhite) {}
      King(int c, int r, bool isWhite) : Piece(c, r, isWhite) {}
      ~King() {}
      PieceType getType() const { return PieceType::KING; }
      void getMoves(set<Move> &moves, const Board &board) const;
      void display(ogstream *pgout) const;
};