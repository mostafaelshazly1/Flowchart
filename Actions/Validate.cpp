#include "Validate.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Output.h"
#include <string>

using namespace std;

Validate::Validate(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void Validate::ReadActionParameters()
{
}

void Validate::Execute()
{
	Output* pOut = pManager->GetOutput();
	string errMsg;

	if (pManager->ValidateFlowchart(errMsg))
	{
		pOut->PrintMessage("Flowchart is valid and ready to run!");
	}
	else
	{
		pOut->PrintMessage(errMsg);
	}
}
