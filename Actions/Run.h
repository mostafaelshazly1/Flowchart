#ifndef RUN_H
#define RUN_H

#include "Action.h"

// Action class responsible for validating and executing the flowchart in Simulation Mode,
// displaying program output in the Output Bar.
class Run : public Action
{
public:
	Run(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
