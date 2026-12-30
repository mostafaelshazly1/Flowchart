#ifndef EXIT_H
#define EXIT_H

#include "Action.h"

// Action class responsible for performing cleanup before exiting the application.
class Exit : public Action
{
public:
	Exit(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
