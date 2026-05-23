/***********************************************************************
 * Source File:
 *    PAWN
 * Author:
 *    Eric Petersen & Briant Woolley
 * Summary:
 *    The pawn class
 ************************************************************************/

#include "piecePawn.h"
#include "board.h"
#include "uiDraw.h" // for draw*()

/***************************************************
 * PIECE DRAW
 * Draw all the pieces.
 ***************************************************/
void Pawn::display(ogstream *pgout) const
{
   pgout->drawPawn(this->position, !this->fWhite);
}

/**********************************************
 * PAWN : GET POSITIONS
 *********************************************/
void Pawn::getMoves(set<Move> &moves, const Board &board) const
{
   // TODO: IMPLEMENT PAWN LOGIC - move, capture, enpassant, promotion
   printf("IMPLEMENT PAWN LOGIC - move, capture, enpassant, promotion\n");
}