/***********************************************************************
 * Source File:
 *    TEST
 * Author:
 *    Br. Helfrich
 * Summary:
 *    The test runner for all the unit tests
 ************************************************************************/

#include "test.h"
#include "testBishop.h"
#include "testBoard.h"
#include "testKing.h"
#include "testKnight.h"
#include "testMove.h"
#include "testPawn.h"
#include "testPiece.h"
#include "testPosition.h"
#include "testQueen.h"
#include "testRook.h"
#include "testSpace.h"

#ifdef _WIN32
#include <iostream>
#include <windows.h>
using namespace std;
#endif

#include "piece.h" // for PIECE and company

// useful if we want to use the spy double to test our chess class.
int PieceSpy::numConstruct = 0;
int PieceSpy::numCopy = 0;
int PieceSpy::numDelete = 0;
int PieceSpy::numAssign = 0;
int PieceSpy::numMove = 0;

/*****************************************************************
 * TEST RUNNER
 * Runs all the unit tests
 ****************************************************************/
void testRunner()
{
#ifdef _WIN32
   AllocConsole();
   FILE *stream;
   errno_t err;
   err = freopen_s(&stream, "CONOUT$", "a", stdout);
#endif // _WIN32

   // Lab 03
   TestPosition().run();
   TestMove().run();
   TestBoard().run();

   // Lab 04
   TestPiece().run();
   TestSpace().run();
   TestKnight().run();

   // Lab 05
   TestPawn().run();
   TestQueen().run();
   TestRook().run();
   TestBishop().run();
   TestKing().run();
}
