/**********************************************************************
 * Source File:
 *    Lab 06: Chess
 * Author:
 *    Eric Petersen & Briant Woolley
 * Summary:
 *    Play the game of chess
 ************************************************************************/

#include "board.h"    // for BOARD
#include "piece.h"    // for PIECE and company
#include "position.h" // for POSITION
#include "test.h"
#include "uiDraw.h"     // for OGSTREAM
#include "uiInteract.h" // for Interface
#include <cassert>      // for ASSERT
#include <fstream>      // for IFSTREAM
#include <set>          // for STD::SET
#include <string>       // for STRING
using namespace std;

/*************************************
 * All the interesting work happens here, when
 * I get called back from OpenGL to draw a frame.
 * When I am finished drawing, then the graphics
 * engine will wait until the proper amount of
 * time has passed and put the drawing on the screen.
 **************************************/
void callBack(Interface *pUI, void *p)
{

   // handle key presses
   switch (pUI->getKey())
   {
      case 'q':
         exit(EXIT_SUCCESS);
   }
   pUI->resetKey();
}

/********************************************************
 * READ FILE
 * Read a file where moves are encoded in Smith notation
 *******************************************************/
void readFile(const char *fileName, Board &board) {}

/*********************************
 * MAIN - Where it all begins...
 *********************************/
#ifdef _WIN32
#include <windows.h>
int WINAPI WinMain(
   _In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance,
   _In_ PSTR pCmdLine, _In_ int nCmdShow
)
#else  // !_WIN32
int main(int argc, char **argv)
#endif // !_WIN32
{
#ifndef NDEBUG
   // run all the unit tests
   testRunner();
#endif // NDEBUG

   // Instantiate the graphics window
   Interface ui("Chess");

   // Initialize the game class
   ogstream *pgout = new ogstream;
   Board board(pgout);

   // Read a file if necessary
#ifdef _WIN32
   if (__argc == 2)
      readFile(__argv[1], board);
#else  // !_WIN32
   if (argc == 2)
      readFile(argv[1], board);
#endif // !_WIN32

   // set everything into action
   //   ui.run(callBack, (void *)(&board));

   // All done.
   delete pgout;
   return 0;
}
