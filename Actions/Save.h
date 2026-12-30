#ifndef SAVE_H
#define SAVE_H

#include "Action.h"
#include <string>

using namespace std;

// Action class responsible for saving the entire flowchart (statements and connectors)
// to a text file following the project file format.
class Save : public Action
{
private:
	string FileName; // Target file path/name entered by the user

public:
	Save(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
