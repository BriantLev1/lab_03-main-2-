/***********************************************************************
 * Source File:
 *    KING
 * Author:
 *    Eric Petersen & Briant Woolley
 * Summary:
 *    The king class
 ************************************************************************/

#include "pieceKing.h"
#include "board.h"
#include "uiDraw.h" // for draw*()

/***************************************************
 * PIECE DRAW
 * Draw all the pieces.
 ***************************************************/
void King::display(ogstream *pgout) const
{
   pgout->drawKing(this->position, !this->fWhite);
}

/**********************************************
 * KING : GET POSITIONS
 *********************************************/
void King::getMoves(set<Move> &moves, const Board &board) const
{
   // 0 1 2 3 4 5 6 7
   // 1 . . . . . . .
   // 2 . . . . . . .
   // 3 . . . B . . .
   // 4 . . A # C . .
   // 5 . . . D . . .
   // 6 . . . . . . .
   // 7 . . . . . . .

   Delta offsets[] = {
      {-1, -0}, // A
      {+0, +1}, // B
      {+1, +0}, // C
      {-0, -1}, // D
   };

   for (const auto &off : offsets)
   {
      // Only consider valid targets - we cannot go out of bounds.
      Position target = this->position + off;
      if (target.isInvalid())
         continue;

      // If the target position is a space, we are free to move there.
      const bool regularMove = board[target] == PieceType::SPACE;
      // If the target position is not our color, we can capture the piece.
      const bool captureMove = board[target].isWhite() != this->fWhite;

      if (regularMove || captureMove)
      {
         // We move from this position to our target position. We can capture a
         // piece of the target type. We cannot promote as a knight. This will
         // be a move of our color.
         moves.insert(Move(
            this->position,
            target,
            // This means we can "capture" a PieceType::SPACE,
            // but it shouldn't lead to any troublesome behavior.
            board[target].getType(),
            PieceType::INVALID,
            Move::MoveType::MOVE,
            this->fWhite
         ));
      }
   }
}