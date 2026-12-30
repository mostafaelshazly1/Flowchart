#ifndef CUT_H
#define CUT_H

#include "Action.h"

// Action class responsible for cutting the selected statement: removes it and all
// its connectors from the flowchart and places a copy in the application clipboard.
class Cut : public Action
{
public:
	Cut(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
