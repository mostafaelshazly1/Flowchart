#include "Delete.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Output.h"
#include "..\Statements\Statement.h"
#include "..\Connector.h"

Delete::Delete(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void Delete::ReadActionParameters()
{
	// No additional parameters needed; operates on the currently selected item.
}

void Delete::Execute()
{
	Output* pOut = pManager->GetOutput();

	Statement* pStat = pManager->GetSelectedStatement();
	Connector* pConn = pManager->GetSelectedConnector();

	if (pStat != NULL)
	{
		pManager->DeleteStatement(pStat);
		pOut->PrintMessage("Selected statement and its connectors deleted.");
	}
	else if (pConn != NULL)
	{
		pManager->DeleteConnector(pConn);
		pOut->PrintMessage("Selected connector deleted.");
	}
	else
	{
		pOut->PrintMessage("Error: Please select a statement or connector first to delete.");
	}
}
