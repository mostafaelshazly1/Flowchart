#ifndef DEBUG_H
#define DEBUG_H

#include "Action.h"

// [BONUS] Action class responsible for step-by-step debugging of the flowchart,
// highlighting each executed statement and displaying live variable values alongside output.
class Debug : public Action
{
public:
	Debug(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
