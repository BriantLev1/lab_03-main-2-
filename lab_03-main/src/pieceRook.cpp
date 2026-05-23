/***********************************************************************
 * Source File:
 *    ROOK
 * Author:
 *    Eric Petersen & Briant Woolley
 * Summary:
 *    The rook class
 ************************************************************************/

#include "pieceRook.h"
#include "board.h"
#include "uiDraw.h" // for draw*()

/***************************************************
 * PIECE DRAW
 * Draw all the pieces.
 ***************************************************/
void Rook::display(ogstream *pgout) const
{
   pgout->drawRook(this->position, !this->fWhite);
}

/**********************************************
 * ROOK : GET POSITIONS
 *********************************************/
void Rook::getMoves(set<Move> &moves, const Board &board) const
{
   // TODO: IMPLEMENT SLIDING LOGIC
   printf("IMPLEMENT SLIDING LOGIC\n");
}