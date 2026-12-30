#include "SwitchToSimMode.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Output.h"
#include "..\Statements\Statement.h"

SwitchToSimMode::SwitchToSimMode(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void SwitchToSimMode::ReadActionParameters()
{
}

void SwitchToSimMode::Execute()
{
	Output* pOut = pManager->GetOutput();

	// Unselect any currently selected item before entering Simulation Mode
	Statement* pSelStat = pManager->GetSelectedStatement();
	if (pSelStat != NULL)
	{
		pSelStat->SetSelected(false);
		pManager->SetSelectedStatement(NULL);
	}
	if (pManager->GetSelectedConnector() != NULL)
	{
		pManager->SetSelectedConnector(NULL);
	}

	pOut->CreateSimulationToolBar();
	pOut->ClearOutputBar();
	pOut->PrintMessage("Switched to Simulation Mode.");
}
