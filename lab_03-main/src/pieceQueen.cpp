/***********************************************************************
 * Source File:
 *    QUEEN
 * Author:
 *    Br. Helfrich
 * Summary:
 *    The queen class
 ************************************************************************/

#include "pieceQueen.h"
#include "board.h"
#include "uiDraw.h" // for draw*()

/***************************************************
 * PIECE DRAW
 * Draw all the pieces.
 ***************************************************/
void Queen::display(ogstream *pgout) const
{
   pgout->drawQueen(this->position, !this->fWhite);
}

/**********************************************
 * QUEEN : GET POSITIONS
 *********************************************/
void Queen::getMoves(set<Move> &moves, const Board &board) const
{
   // TODO: IMPLEMENT SLIDING LOGIC
   printf("IMPLEMENT SLIDING LOGIC\n");
}