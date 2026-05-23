/******************************************************************************
 * Header File:
 *    BOARD
 * Author:
 *    Eric Petersen & Briant Woolley
 * Summary:
 *    A collection of pieces and the state of the board
 *****************************************************************************/

#pragma once

#include "move.h"       // Because we return a set of Move
#include "piece.h"      // For Piece
#include "pieceSpace.h" // For Space
#include <cassert>

class ogstream;
class TestPawn;
class TestKnight;
class TestBishop;
class TestRook;
class TestQueen;
class TestKing;
class TestBoard;
class Position;
class Piece;

/******************************************************************************
 * BOARD
 * The game board
 *****************************************************************************/
class Board
{
      friend TestPawn;
      friend TestKnight;
      friend TestBishop;
      friend TestRook;
      friend TestQueen;
      friend TestKing;
      friend TestBoard;

   public:
      // Default constructor for board
      Board(ogstream *pgout = nullptr, bool noreset = true);
      // Default destructor for board
      virtual ~Board();

      // Get the current move
      virtual int getCurrentMove() const { return numMoves; }
      // Get whether it is white's turn
      virtual bool whiteTurn() const { return (numMoves & 1) == 0; }
      // Index the board with a Position to get a constant piece reference
      virtual const Piece &operator[](const Position &pos) const;
      // Display the board
      virtual void display(const Position &hover, const Position &select) const;
      // Serialize the board to a file
      void save(const char *fileName) const { assert(false); }

      // Execute a move on different pieces
      virtual void move(const Move &move);
      // Index the board with a Position to get a piece reference
      virtual Piece &operator[](const Position &pos);
      // Set a position to be a piece (for code in main.cpp)
      void setPiece(const Position &pos, Piece *piece)
      {
         board[pos.getRow()][pos.getCol()] = piece;
      }

      virtual void free();
      virtual void reset(bool free);

   protected:
      // the number of moves since the game began
      int numMoves;
      // a two dimentional array of pointers to each piece
      Piece *board[8][8];
      // graphics drawing stream instance pointer
      ogstream *pgout;
      // do not clear up memory via destructor
      bool noreset;
};

/******************************************************************************
 * BOARD DUMMY BOARD
 * A board double that does nothing but assert. Will need this for unit tests.
 *****************************************************************************/
class BoardDummy : public Board
{
      friend TestBoard;

   public:
      BoardDummy();
      ~BoardDummy() {}

      void display(const Position &hover, const Position &select) const
      {
         assert(false);
      }
      void move(const Move &move) { assert(false); }
      int getCurrentMove() const { assert(false); }
      bool whiteTurn() const { assert(false); }
      Piece &operator[](const Position &pos) { assert(false); }
      const Piece &operator[](const Position &pos) const { assert(false); }
      void free() { assert(false); }
      void reset(bool free = true) { assert(false); }
};

/******************************************************************************
 * BOARD EMPTY
 * The game board that is completely empty.
 * It does not even have spaces though each non-filled
 * spot will report it has a space. This is for unit testing
 *****************************************************************************/
class BoardEmpty : public BoardDummy
{
      friend TestBoard;

   public:
      Piece *pSpace;
      int moveNumber;

      BoardEmpty() : BoardDummy(), pSpace(new Space(0, 0)) {}
      ~BoardEmpty() { delete pSpace; }

      int getCurrentMove() const { return moveNumber; }
      const Piece &operator[](const Position &pos) const
      {
         assert(pos.isValid());
         if (board[pos.getCol()][pos.getRow()])
            return *(board[pos.getCol()][pos.getRow()]);
         else
            return *pSpace;
      }
};
