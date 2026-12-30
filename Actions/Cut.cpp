#include "Cut.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Output.h"
#include "..\Statements\Statement.h"

Cut::Cut(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void Cut::ReadActionParameters()
{
	// No additional parameters needed; operates on the currently selected statement.
}

void Cut::Execute()
{
	Output* pOut = pManager->GetOutput();
	Statement* pStat = pManager->GetSelectedStatement();

	if (pStat == NULL)
	{
		pOut->PrintMessage("Error: Please select a statement first to cut.");
		return;
	}

	// Save a clean copy (without connectors) into the clipboard, then delete original
	Statement* pCopy = pStat->Clone();
	pCopy->SetSelected(false);
	pManager->SetClipboard(pCopy);
	pManager->DeleteStatement(pStat);
	pOut->PrintMessage("Statement cut to clipboard.");
}
