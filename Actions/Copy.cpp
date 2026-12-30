#include "Copy.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Output.h"
#include "..\Statements\Statement.h"

Copy::Copy(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void Copy::ReadActionParameters()
{
	// No additional parameters needed; operates on the currently selected statement.
}

void Copy::Execute()
{
	Output* pOut = pManager->GetOutput();
	Statement* pStat = pManager->GetSelectedStatement();

	if (pStat == NULL)
	{
		pOut->PrintMessage("Error: Please select a statement first to copy.");
		return;
	}

	// Store an independent deep copy so later edits do not affect the clipboard
	Statement* pCopy = pStat->Clone();
	pCopy->SetSelected(false);
	pManager->SetClipboard(pCopy);
	pOut->PrintMessage("Statement copied to clipboard.");
}
