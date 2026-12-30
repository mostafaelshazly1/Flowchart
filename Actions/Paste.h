#ifndef PASTE_H
#define PASTE_H

#include "Action.h"

// Action class responsible for pasting the statement currently stored in the
// application clipboard at a user-clicked location (without connectors).
class Paste : public Action
{
private:
	Point Position; // Location clicked by the user to paste the statement

public:
	Paste(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
