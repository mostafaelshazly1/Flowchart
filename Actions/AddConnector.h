#ifndef ADD_CONNECTOR_H
#define ADD_CONNECTOR_H

#include "Action.h"
#include "..\Connector.h"
#include "..\Statements\Statement.h"

// Action class responsible for adding a directed connector between two statements.
class AddConnector : public Action
{
private:
	Statement* SrcStat; // Source statement
	Statement* DstStat; // Destination statement
	int OutletBranch;   // 0 for normal, 1 for Condition YES branch, 2 for NO branch

public:
	AddConnector(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
