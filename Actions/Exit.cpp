#include "Exit.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Output.h"

Exit::Exit(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void Exit::ReadActionParameters()
{
}

void Exit::Execute()
{
	Output* pOut = pManager->GetOutput();
	pOut->PrintMessage("Exiting application...");
	pManager->ClearAll();
}
