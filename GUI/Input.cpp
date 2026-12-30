#include "Input.h"
#include "Output.h"
#include "..\HelperFn.h"
#include <cctype>
#include <string>

Input::Input(window* pW)
{
	pWind = pW; // Point to the passed window
}

void Input::GetPointClicked(Point& P) const
{
	pWind->WaitMouseClick(P.x, P.y); // Wait for mouse click
}

string Input::GetString(Output* pO) const
{
	string Label;
	char Key;
	while (1)
	{
		pWind->WaitKeyPress(Key);
		if (Key == 27)	// ESCAPE key is pressed
			return "";	// Returns empty string as user cancelled input
		if (Key == 13)	// ENTER key is pressed
			return Label;
		if (Key == 8)	// BackSpace is pressed
		{
			if (Label.size() >= 1)
				Label.resize(Label.size() - 1);
		}
		else if (Key >= 32 && Key <= 126) // Printable ASCII characters
		{
			Label += Key;
		}
		if (pO)
			pO->PrintMessage(Label);
	}
}

double Input::GetValue(Output* pO) const
{
	double D = 0;
	string inputValue;

	while (1)
	{
		inputValue = GetString(pO);
		if (IsValue(inputValue))
		{
			D = stod(inputValue);
			return D;
		}
		else
		{
			pO->PrintMessage("Invalid value! Please enter a valid double number:");
		}
	}
}

string Input::GetVariable(Output* pO) const
{
	string inputVariable;

	while (1)
	{
		inputVariable = GetString(pO);
		if (IsVariable(inputVariable))
			return inputVariable;
		else
			pO->PrintMessage("Invalid variable name! Please enter a valid variable name:");
	}
}

char Input::GetArithOperator(Output* pO) const
{
	string inputArithOp;

	while (1)
	{
		inputArithOp = GetString(pO);
		if (inputArithOp == "+") return '+';
		if (inputArithOp == "-") return '-';
		if (inputArithOp == "*") return '*';
		if (inputArithOp == "/") return '/';
		pO->PrintMessage("Invalid operator! Please enter one of (+, -, *, /):");
	}
}

string Input::GetCompOperator(Output* pO) const
{
	string inputCompOp;

	while (1)
	{
		inputCompOp = GetString(pO);
		if (inputCompOp == "==" || inputCompOp == "!=" ||
			inputCompOp == "<"  || inputCompOp == "<=" ||
			inputCompOp == ">"  || inputCompOp == ">=")
		{
			return inputCompOp;
		}
		pO->PrintMessage("Invalid operator! Please enter one of (==, !=, <, <=, >, >=):");
	}
}

string Input::GetValueOrVariable(Output* pO) const
{
	string input;

	while (1)
	{
		input = GetString(pO);
		if (ValueOrVariable(input) != INVALID_OP)
			return input;
		pO->PrintMessage("Invalid operand! Enter a valid variable name or double value:");
	}
}

string Input::GetVarOrMessage(Output* pO) const
{
	string input;

	while (1)
	{
		input = GetString(pO);
		if (IsVariable(input) || IsStringLiteral(input))
			return input;
		pO->PrintMessage("Invalid input! Enter a variable name or a quoted message (e.g. \"Hello\"):");
	}
}

ActionType Input::GetUserAction() const
{
	// Reads the position where the user clicks to determine the desired action
	int x, y;
	pWind->WaitMouseClick(x, y);

	if (UI.AppMode == DESIGN) // Application is in Design mode
	{
		// [1] User clicks on the Toolbar
		if (y >= 0 && y < UI.ToolBarHeight)
		{
			int ClickedItem = (x / UI.MenuItemWidth);
			switch (ClickedItem)
			{
			case ITM_START:        return ADD_START;
			case ITM_END:          return ADD_END;
			case ITM_DECLARE:      return ADD_DECLARE_VARIABLE;
			case ITM_VALUE_ASSIGN: return ADD_VALUE_ASSIGN;
			case ITM_VAR_ASSIGN:   return ADD_VAR_ASSIGN;
			case ITM_OP_ASSIGN:    return ADD_OPER_ASSIGN;
			case ITM_COND:         return ADD_CONDITION;
			case ITM_READ:         return ADD_READ;
			case ITM_WRITE:        return ADD_WRITE;
			case ITM_CONNECT:      return ADD_CONNECTOR;
			case ITM_SELECT:       return SELECT;
			case ITM_EDIT:         return EDIT_STAT;
			case ITM_DELETE:       return DEL;
			case ITM_COPY:         return COPY;
			case ITM_CUT:          return CUT;
			case ITM_PASTE:        return PASTE;
			case ITM_SAVE:         return SAVE;
			case ITM_LOAD:         return LOAD;
			case ITM_SIM_MODE:     return SWITCH_SIM_MODE;
			case ITM_EXIT:         return EXIT;
			default:               return DSN_TOOL;
			}
		}

		// [2] User clicks on the drawing area or output area
		if (y >= UI.ToolBarHeight && y < UI.height - UI.StatusBarHeight)
		{
			if (x <= UI.DrawingAreaWidth)
				return DRAWING_AREA;
			else
				return OUTPUT_AREA;
		}

		// [3] User clicks on the status bar
		return STATUS;
	}
	else // Application is in Simulation mode
	{
		// [1] User clicks on the Simulation Toolbar
		if (y >= 0 && y < UI.ToolBarHeight)
		{
			int ClickedItem = (x / UI.MenuItemWidth);
			switch (ClickedItem)
			{
			case ITM_VALIDATE: return VALIDATE;
			case ITM_RUN:      return RUN;
			case ITM_DEBUG:    return DEBUG_CHART;
			case ITM_GEN_CODE: return GENERATE_CODE;
			case ITM_DSN_MODE: return SWITCH_DSN_MODE;
			case ITM_EXIT2:    return EXIT;
			default:           return SIM_TOOL;
			}
		}

		// [2] User clicks on the drawing area or output area
		if (y >= UI.ToolBarHeight && y < UI.height - UI.StatusBarHeight)
		{
			if (x <= UI.DrawingAreaWidth)
				return DRAWING_AREA;
			else
				return OUTPUT_AREA;
		}

		// [3] User clicks on the status bar
		return STATUS;
	}
}

Input::~Input()
{
}
