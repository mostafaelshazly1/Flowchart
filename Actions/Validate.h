#ifndef VALIDATE_H
#define VALIDATE_H

#include "Action.h"

// Action class responsible for validating the flowchart in Simulation Mode.
class Validate : public Action
{
public:
	Validate(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
