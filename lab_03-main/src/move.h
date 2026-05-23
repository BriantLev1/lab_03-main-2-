/******************************************************************************
 * Header File:
 *    MOVE
 * Author:
 *    Eric Petersen & Briant Woolley
 * Summary:
 *    Everything we need to know about a single chess move
 *****************************************************************************/

#pragma once

#include "pieceType.h" // A piece type
#include "position.h"  // Every move has two Positions as attributes
#include <cassert>
#include <cstring>
#include <sstream> // for ostringstream
#include <string>

/******************************************************************************
 * MOVE
 * One move across the board
 *****************************************************************************/
class Move
{
   public:
      enum MoveType
      {
         MOVE,
         ENPASSANT,
         CASTLE_KING,
         CASTLE_QUEEN,
         MOVE_ERROR
      };

      friend class TestMove;
      friend class TestBoard;
      friend class TestKnight;
      friend class TestBishop;
      friend class TestRook;
      friend class TestQueen;
      friend class TestKing;
      friend class TestPawn;

      // Default constructor
      Move();
      // Constructor from C string
      Move(const char *str);
      // Constructor from C++ string
      Move(std::string str) { *this = Move(str.c_str()); }
      // Constructor from components
      Move(
         Position source, Position dest, PieceType capture, PieceType promote,
         MoveType moveType, bool white
      );

      // Constructor from C string - with "is white"
      Move(const char *str, bool isWhite) { assert(false); }

      // Transitivity for different moves based on destination index
      bool operator<(const Move &rhs) const { return rhs.dest < this->dest; }
      // Equality for different moves, from all fields
      bool operator==(const Move &rhs) const;
      // Equality for different moves (from C++ string), from all fields
      bool operator==(const string &rhs) const { assert(false); }
      // Inequality for different moves, from all fields
      bool operator!=(const Move &rhs) const { return !(*this == rhs); }
      // Inequality for different moves (from C++ string), from all fields
      bool operator!=(const string &rhs) const { return !(*this == rhs); }
      // Conversion to and from text (standard notation)
      std::string getText() const;

      // Get the source position
      Position getSource() const { return source; }
      // Get the destination position
      Position getDestination() const { return dest; }
      // Get promotion type - if any
      PieceType getPromotion() const { return promote; }
      // Get capture piece type - if any
      PieceType getCapture() const { return capture; }
      // Is this a move for the white side?
      bool isWhiteMove() const { return isWhite; }
      // Are we doing enpassant?
      bool getEnPassant() const { return moveType == ENPASSANT; }
      // Are we doing a king side castle?
      bool getCastleKing() const { return moveType == CASTLE_KING; }
      // Are we doing a queen side castle?
      bool getCastleQueen() const { return moveType == CASTLE_QUEEN; }
      // What type of move are we performing?
      MoveType getMoveType() const { return moveType; }

      // for file I/O though only file input is currently implemented
      friend ostream &operator<<(ostream &out, Move &rhs) { assert(false); }
      friend istream &operator>>(istream &in, Move &rhs) { assert(false); }

      // Assignment operator from another Move (PROBABLY A BUG)
      // const Move &operator=(const Move &rhs) { return *this = rhs; }

      // Assignment operator from C string
      const Move &operator=(const char *rhs) { return *this = Move(rhs); }
      // Assignment operator from C++ string
      const Move &operator=(std::string rhs) { return *this = Move(rhs); }
      // Function to copy from another Move
      void set(const Move &rhs) { *this = Move(rhs); }

      void update() { /* what does this even do!?!? */ }
      void setCapture(PieceType pt) { capture = pt; }
      void setWhiteMove(bool f) { isWhite = f; }
      void setSrc(const Position &src) { source = src; }
      void setDes(const Position &des) { dest = des; }
      void setEnPassant() { moveType = ENPASSANT; }
      void setPromote(PieceType pt) { promote = pt; }
      void setCastle(bool isKing)
      {
         // TODO: SPLIT INTO FUNCTION W/ REAL IF STATEMENTS
         moveType = isKing ? CASTLE_KING : CASTLE_QUEEN;
      }

   private:
      // Map a PieceType to a character
      static char letterFromPieceType(PieceType pt);
      // Map a character to a PieceType
      static PieceType pieceTypeFromLetter(char letter);
      // Parse the input into it's components?
      void read(const string &str) { assert(false); }

      Position source;   // where the move originated from
      Position dest;     // where the move finished
      PieceType promote; // piece to be promoted to
      PieceType capture; // did a capture happen this move?
      MoveType moveType; // what type of move is this?
      bool isWhite;      // whose turn is it anyway?

      // we can generate this on the fly, bud.
      // string test;
};