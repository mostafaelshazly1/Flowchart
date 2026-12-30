#include "Edit.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Input.h"
#include "..\GUI\Output.h"
#include "..\Statements\Statement.h"

Edit::Edit(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void Edit::ReadActionParameters()
{
	// Parameters for editing depend on the statement type and are read polymorphically
	// inside Statement::Edit(pIn, pOut).
}

void Edit::Execute()
{
	Output* pOut = pManager->GetOutput();
	Input* pIn = pManager->GetInput();

	Statement* pStat = pManager->GetSelectedStatement();
	if (pStat == NULL)
	{
		pOut->PrintMessage("Error: Please select a statement first before editing.");
		return;
	}

	pStat->Edit(pIn, pOut);
}
