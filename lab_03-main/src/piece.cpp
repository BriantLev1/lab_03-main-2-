/***********************************************************************
 * Source File:
 *    PIECE
 * Author:
 *    Eric Petersen & Briant Woolley
 * Summary:
 *    The Piece base class and all the derived classes:
 *       SPACE, KING, QUEEN, ROOK, KNIGHT, BISHOP, PAWN
 ************************************************************************/

#include "piece.h" // for all the PIECE class definitions
#include "board.h" // for BOARD
#include "pieceBishop.h"
#include "pieceKing.h"
#include "pieceKnight.h"
#include "piecePawn.h"
#include "pieceQueen.h"
#include "pieceRook.h"
#include "pieceSpace.h"
#include "position.h" // for POSITION
#include "uiDraw.h"   // for draw*()
#include <cassert>    // because we are paranoid
using namespace std;

/************************************************
 * PIECE : ASSIGN
 ***********************************************/
const Piece &Piece::operator=(const Piece &rhs)
{

   // We don't know, and don't want to know how to handle assignment logic for
   // child types. So we will just copy the parent type fields and let children
   // types add their own assignment operator, calling this operator for the
   // parent data.

   this->fWhite = rhs.fWhite;
   this->lastMove = rhs.lastMove;
   this->nMoves = rhs.nMoves;
   this->position = rhs.position;

   return *this;
}

/***************************************************
 * FACTORY
 * Create a piece
 ***************************************************/
Piece *factory(PieceType pt, int c, int r, bool white)
{
   switch (pt)
   {
      case PieceType::BISHOP:
         return new Bishop(c, r, white);
      case PieceType::KING:
         return new King(c, r, white);
      case PieceType::KNIGHT:
         return new Knight(c, r, white);
      case PieceType::PAWN:
         return new Pawn(c, r, white);
      case PieceType::QUEEN:
         return new Queen(c, r, white);
      case PieceType::ROOK:
         return new Rook(c, r, white);
      case PieceType::SPACE:
         return new Space(c, r);
      default:
         assert(false);
   }
}