#ifndef SWITCH_TO_SIM_MODE_H
#define SWITCH_TO_SIM_MODE_H

#include "Action.h"

// Action class responsible for switching the application from Design Mode to Simulation Mode.
class SwitchToSimMode : public Action
{
public:
	SwitchToSimMode(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
