#ifndef COPY_H
#define COPY_H

#include "Action.h"

// Action class responsible for copying the selected statement (without connectors)
// to the application clipboard.
class Copy : public Action
{
public:
	Copy(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
