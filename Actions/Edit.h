#ifndef EDIT_H
#define EDIT_H

#include "Action.h"

// Action class responsible for editing the currently selected statement.
class Edit : public Action
{
public:
	Edit(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
