#include "SwitchToDesignMode.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Output.h"

SwitchToDesignMode::SwitchToDesignMode(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void SwitchToDesignMode::ReadActionParameters()
{
}

void SwitchToDesignMode::Execute()
{
	Output* pOut = pManager->GetOutput();

	pOut->CreateDesignToolBar();
	pOut->ClearOutputBar();
	pOut->PrintMessage("Switched to Design Mode.");
}
