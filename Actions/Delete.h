#ifndef DELETE_H
#define DELETE_H

#include "Action.h"

// Action class responsible for deleting the currently selected statement or connector.
// Deleting a statement automatically deletes all of its incoming and outgoing connectors.
class Delete : public Action
{
public:
	Delete(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
