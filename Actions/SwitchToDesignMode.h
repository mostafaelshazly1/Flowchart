#ifndef SWITCH_TO_DESIGN_MODE_H
#define SWITCH_TO_DESIGN_MODE_H

#include "Action.h"

// Action class responsible for switching the application from Simulation Mode back to Design Mode.
class SwitchToDesignMode : public Action
{
public:
	SwitchToDesignMode(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
