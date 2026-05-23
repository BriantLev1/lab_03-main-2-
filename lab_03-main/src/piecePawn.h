/***********************************************************************
 * Header File:
 *    PAWN
 * Author:
 *    Eric Petersen & Briant Woolley
 * Summary:
 *    The pawn class
 ************************************************************************/

#pragma once

#include "piece.h"

/***************************************************
 * PAWN
 * The lonely pawn
 ***************************************************/
class Pawn : public Piece
{
   public:
      Pawn(const Position &pos, bool isWhite) : Piece(pos, isWhite) {}
      Pawn(int c, int r, bool isWhite) : Piece(c, r, isWhite) {}
      ~Pawn() {}
      PieceType getType() const { return PieceType::PAWN; }
      void getMoves(set<Move> &moves, const Board &board) const;
      void display(ogstream *pgout) const;
};