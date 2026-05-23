/***********************************************************************
 * Header File:
 *    ROOK
 * Author:
 *    Eric Petersen & Briant Woolley
 * Summary:
 *    The ROOK class
 ************************************************************************/

#pragma once

#include "piece.h"

/***************************************************
 * ROOK
 * The rook, aka "Castle"
 ***************************************************/
class Rook : public Piece
{
   public:
      Rook(const Position &pos, bool isWhite) : Piece(pos, isWhite) {}
      Rook(int c, int r, bool isWhite) : Piece(c, r, isWhite) {}
      ~Rook() {}
      PieceType getType() const { return PieceType::ROOK; }
      void getMoves(set<Move> &moves, const Board &board) const;
      void display(ogstream *pgout) const;
};