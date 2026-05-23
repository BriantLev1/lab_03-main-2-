/***********************************************************************
 * Source File:
 *    BISHOP
 * Author:
 *    Eric Petersen & Briant Woolley
 * Summary:
 *    The bishop class
 ************************************************************************/

#include "pieceBishop.h"
#include "board.h"
#include "uiDraw.h" // for draw*()

/***************************************************
 * PIECE DRAW
 * Draw all the pieces.
 ***************************************************/
void Bishop::display(ogstream *pgout) const
{
   pgout->drawBishop(this->position, !this->fWhite);
}

/**********************************************
 * BISHOP : GET POSITIONS
 *********************************************/
void Bishop::getMoves(set<Move> &moves, const Board &board) const
{
   // TODO: IMPLEMENT SLIDING LOGIC
   printf("IMPLEMENT SLIDING LOGIC\n");
}