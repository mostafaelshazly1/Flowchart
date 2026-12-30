#ifndef INPUT_H
#define INPUT_H

#include "..\DEFS.h"
#include "UI_Info.h"
#include "..\HelperFn.h"
#include "..\CMUgraphicsLib\CMUgraphics.h"

class Output;   // Forward declaration

// Responsible for reading all user inputs (mouse clicks and keyboard input)
// from the graphical window.
class Input
{
private:
	window* pWind;	// Pointer to the Graphics Window

public:
	Input(window* pW);		// Constructor
	void GetPointClicked(Point& P) const; // Gets coordinates where user clicks

	double GetValue(Output* pO) const;    // Reads a validated double value from the user
	string GetString(Output* pO) const;   // Reads a string entered by the user
	string GetVariable(Output* pO) const; // Reads a validated variable name from the user
	char GetArithOperator(Output* pO) const; // Reads a validated arithmetic operator (+, -, *, /)
	string GetCompOperator(Output* pO) const; // Reads a validated comparison operator (==, !=, <, <=, >, >=)

	string GetValueOrVariable(Output* pO) const; // Reads either a valid double value or a valid variable name
	string GetVarOrMessage(Output* pO) const;    // Reads either a valid variable name or a quoted string message

	ActionType GetUserAction() const;     // Reads the user click and maps it to an ActionType

	~Input();
};

#endif
