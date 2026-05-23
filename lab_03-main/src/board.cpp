/******************************************************************************
 * Source File:
 *    BOARD
 * Author:
 *    Eric Petersen & Briant Woolley
 * Summary:
 *    A collection of pieces and the state of the board
 *****************************************************************************/

#include "board.h"
#include "pieceBishop.h"
#include "pieceKing.h"
#include "pieceKnight.h"
#include "piecePawn.h"
#include "pieceQueen.h"
#include "pieceRook.h"
#include "position.h"
#include <cassert>
#include <iostream>
using namespace std;

/******************************************************************************
 * Default constructor for board
 * - sets each piece pointer to null
 *****************************************************************************/
Board::Board(ogstream *pgout, bool noreset)
{
   this->numMoves = 0;
   this->pgout = pgout;
   this->noreset = noreset;

   // Reset the board to the initial state:
   //     A B C D E F G H
   //
   // 1   r n b q k b n r
   // 2   p p p p p p p p
   // 3   . . . . . . . .
   // 4   . . . . . . . .
   // 5   . . . . . . . .
   // 6   . . . . . . . .
   // 7   P P P P P P P P
   // 8   R N B Q K B N R

   // Rows 3 through 6 are empty (space pieces)
   for (uint8_t row = 2; row < 6; row++)
      for (uint8_t col = 0; col < 8; col++)
         board[col][row] = new Space(col, row);

   // Set up the pawns for both sides
   for (uint8_t col = 0; col < 8; col++)
   {
      // Row 2 consists of a bunch of black pawns
      board[col][1] = new Pawn(col, 6, false);
      // Row 7 consists of a bunch of white pawns
      board[col][6] = new Pawn(col, 1, true);
   }

   // Set up the board's black home row
   board[0][0] = new Rook(0, 0, false);
   board[1][0] = new Knight(1, 0, false);
   board[2][0] = new Bishop(2, 0, false);
   board[3][0] = new Queen(3, 0, false);
   board[4][0] = new King(4, 0, false);
   board[5][0] = new Bishop(5, 0, false);
   board[6][0] = new Knight(6, 0, false);
   board[7][0] = new Rook(7, 0, false);

   // Set up the board's white home row
   board[0][7] = new Rook(0, 7, true);
   board[1][7] = new Knight(1, 7, true);
   board[2][7] = new Bishop(2, 7, true);
   board[3][7] = new Queen(3, 7, true);
   board[4][7] = new King(4, 7, true);
   board[5][7] = new Bishop(5, 7, true);
   board[6][7] = new Knight(6, 7, true);
   board[7][7] = new Rook(7, 7, true);
}

/******************************************************************************
 * Default deconstructor for board
 * - frees memory of non-null pieces, if noreset is false
 *****************************************************************************/
Board::~Board()
{
   if (!this->noreset)
      this->free();
}

/******************************************************************************
 * Execute a move on two different pieces
 * - The piece in the destination position is NOT deleted by this function
 * ^ Memory management must be performed by the caller.
 *****************************************************************************/
void Board::move(const Move &move)
{
   const Position src = move.getSource();
   const Position dest = move.getDestination();

   // Move the piece pointer
   board[dest.getCol()][dest.getRow()] = board[src.getCol()][src.getRow()];
   // Replace source with an empty space
   board[src.getCol()][src.getRow()] = new Space(src.getCol(), src.getRow());
   // Mark the piece as having moved
   board[dest.getCol()][dest.getRow()]->setLastMove(numMoves);

   // Not implemented yet: castling logic, promotions.

   numMoves++;
}

/******************************************************************************
 * BOARD : GET (constant reference)
 *         Get a piece from a given position.
 *         - asserts that the position is valid
 *****************************************************************************/
const Piece &Board::operator[](const Position &pos) const
{
   assert(pos.isValid());
   return *(board[pos.getCol()][pos.getRow()]);
}

/******************************************************************************
 * BOARD : GET (mutable reference)
 *         Get a piece from a given position.
 *         - asserts that the position is valid
 *****************************************************************************/
Piece &Board::operator[](const Position &pos)
{
   assert(pos.isValid());
   return *(board[pos.getCol()][pos.getRow()]);
}

/******************************************************************************
 * Display the board
 * - each piece must display themselves using the provided ogstream
 *****************************************************************************/
void Board::display(const Position &hover, const Position &select) const
{
   pgout->drawBoard();
   pgout->drawHover(hover);
   pgout->drawSelected(select);

   for (uint8_t row = 0; row < 8; row++)
      for (uint8_t col = 0; col < 8; col++)
         if (board[row][col] != nullptr)
            board[row][col]->display(pgout);
}

/******************************************************************************
 * Reset the board - fill the board with the known pieces in their order
 * - If `free` is true, this function deinitializes and frees memory beforehand
 *****************************************************************************/
void Board::reset(bool free)
{
   if (free)
      this->free();
   *this = Board(this->pgout, this->noreset);
}

/******************************************************************************
 * Free all the allocated memory for the pieces in the board
 *****************************************************************************/
void Board::free()
{
   // Free memory of allocated pieces
   for (uint8_t row = 0; row < 8; row++)
      for (uint8_t col = 0; col < 8; col++)
         if (board[row][col] != nullptr)
            delete board[row][col];
}

/* Constructor for board dummy: all nullptr pieces */
BoardDummy::BoardDummy()
{
   for (uint8_t row = 0; row < 8; row++)
      for (uint8_t col = 0; col < 8; col++)
         board[row][col] = nullptr;
}