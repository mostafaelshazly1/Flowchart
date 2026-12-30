#ifndef ACTION_H
#define ACTION_H

class ApplicationManager; // Forward class declaration
class Input;
class Output;

#include "..\GUI\UI_Info.h"

// Base abstract class for all user actions in Design and Simulation modes.
class Action
{
protected:
	ApplicationManager* pManager; // Pointer to the ApplicationManager

public:
	Action(ApplicationManager* pAppManager)
	{
		pManager = pAppManager;
	}

	virtual ~Action() {}

	// Reads parameters required for the action from the user
	virtual void ReadActionParameters() = 0;

	// Executes the action
	virtual void Execute() = 0;
};

#endif
