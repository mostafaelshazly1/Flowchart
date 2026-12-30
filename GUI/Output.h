#ifndef OUTPUT_H
#define OUTPUT_H

#include "Input.h"

// Responsible for all GUI rendering: toolbars, status bar, output bar,
// flowchart statements, and connectors.
class Output
{
private:
	window* pWind;	// Pointer to the Graphics Window

	// Draws text centered at (centerX, centerY) and auto-scales font to fit maxWidth
	void DrawCenteredText(int centerX, int centerY, int maxWidth, const string& text, int defaultFontSize = 16);

public:
	Output();

	window* CreateWind(int, int, int, int);
	Input* CreateInput(); // Creates a pointer to the Input object

	void CreateStatusBar();          // Draws the status bar border
	void CreateDesignToolBar();      // Draws the Design Mode toolbar
	void CreateSimulationToolBar();  // Draws the Simulation Mode toolbar
	void ClearDesignAndSimToolBar(); // Clears the toolbar region
	void ClearStatusBar();           // Clears the status bar
	void ClearDrawArea();            // Clears the drawing area
	void ClearOutputBar();           // Clears the output bar

	void PrintMessage(string msg);   // Prints a message on the status bar
	void DrawString(const int, const int, const string); // Writes a string at (x, y)
	void DrawOutputLine(int lineIndex, const string& text); // Writes a line in the Output Bar

	// -- Statements Drawing Functions --
	void DrawAssign(Point Left, int width, int height, string Text, bool Selected = false);
	void DrawDeclareStat(Point Left, int width, int height, string Text, bool Selected = false);
	void DrawConditionalStat(Point Left, int width, int height, string Text, bool Selected = false);
	void DrawStart(Point Left, int width, int height, bool Selected = false);
	void DrawEnd(Point Left, int width, int height, bool Selected = false);
	void DrawReadStat(Point Left, int width, int height, string Text, bool Selected = false);
	void DrawWriteStat(Point Left, int width, int height, string Text, bool Selected = false);
	void DrawOperatorAssignStat(Point Left, int width, int height, string Text, bool Selected = false);
	void DrawVarAssignStat(Point Left, int width, int height, string Text, bool Selected = false);

	// -- Connector Drawing Function --
	// branch: 0 = bottom outlet (normal statements), 1 = right outlet (Condition YES), 2 = left outlet (Condition NO)
	void DrawConnector(Point Start, Point End, bool Selected = false, int branch = 0);

	~Output();
};

#endif
