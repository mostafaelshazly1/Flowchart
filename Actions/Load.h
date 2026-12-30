#ifndef LOAD_H
#define LOAD_H

#include "Action.h"
#include <string>

using namespace std;

// Action class responsible for clearing the current flowchart and loading
// a saved flowchart from a text file.
class Load : public Action
{
private:
	string FileName; // Source file path/name entered by the user

public:
	Load(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
