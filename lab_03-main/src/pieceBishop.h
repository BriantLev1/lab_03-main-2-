/***********************************************************************
 * Header File:
 *    BISHOP
 * Author:
 *    Eric Petersen & Briant Woolley
 * Summary:
 *    The BISHOP class
 ************************************************************************/

#pragma once

#include "piece.h"

/***************************************************
 * BISHOP
 * The bishop.
 ***************************************************/
class Bishop : public Piece
{
   public:
      Bishop(const Position &pos, bool isWhite) : Piece(pos, isWhite) {}
      Bishop(int c, int r, bool isWhite) : Piece(c, r, isWhite) {}
      ~Bishop() {}
      PieceType getType() const { return PieceType::BISHOP; }
      void getMoves(set<Move> &moves, const Board &board) const;
      void display(ogstream *pgout) const;
};