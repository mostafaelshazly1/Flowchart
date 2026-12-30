#include "AddConnector.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Input.h"
#include "..\GUI\Output.h"

using namespace std;

AddConnector::AddConnector(ApplicationManager* pAppManager) : Action(pAppManager)
{
	SrcStat = NULL;
	DstStat = NULL;
	OutletBranch = 0;
}

void AddConnector::ReadActionParameters()
{
	Input* pIn = pManager->GetInput();
	Output* pOut = pManager->GetOutput();
	Point p;

	SrcStat = NULL;
	DstStat = NULL;
	OutletBranch = 0;

	pOut->PrintMessage("Add Connector: Click on the source statement");
	pIn->GetPointClicked(p);
	SrcStat = pManager->GetStatement(p);

	if (SrcStat == NULL)
	{
		pOut->PrintMessage("Error: No source statement clicked.");
		return;
	}

	if (SrcStat->IsEnd())
	{
		pOut->PrintMessage("Error: End statement cannot have outgoing connectors.");
		SrcStat = NULL;
		return;
	}

	if (SrcStat->IsConditional())
	{
		if (!SrcStat->CanAddOutConnector(1) && !SrcStat->CanAddOutConnector(2))
		{
			pOut->PrintMessage("Error: Conditional statement already has both YES and NO connectors.");
			SrcStat = NULL;
			return;
		}

		pOut->PrintMessage("Conditional source: Enter 1 for YES branch or 2 for NO branch:");
		string branchStr = pIn->GetString(pOut);
		if (branchStr == "1")
			OutletBranch = 1;
		else if (branchStr == "2")
			OutletBranch = 2;
		else
		{
			pOut->PrintMessage("Error: Invalid branch choice. Connector cancelled.");
			SrcStat = NULL;
			return;
		}

		if (!SrcStat->CanAddOutConnector(OutletBranch))
		{
			pOut->PrintMessage("Error: Selected branch already has an outgoing connector.");
			SrcStat = NULL;
			return;
		}
	}
	else
	{
		if (!SrcStat->CanAddOutConnector(0))
		{
			pOut->PrintMessage("Error: Source statement already has an outgoing connector.");
			SrcStat = NULL;
			return;
		}
		OutletBranch = 0;
	}

	pOut->PrintMessage("Add Connector: Click on the destination statement");
	pIn->GetPointClicked(p);
	DstStat = pManager->GetStatement(p);

	if (DstStat == NULL)
	{
		pOut->PrintMessage("Error: No destination statement clicked.");
		SrcStat = NULL;
		return;
	}

	if (DstStat->IsStart())
	{
		pOut->PrintMessage("Error: Cannot connect into a Start statement.");
		SrcStat = NULL;
		DstStat = NULL;
		return;
	}

	if (DstStat == SrcStat)
	{
		pOut->PrintMessage("Error: Cannot connect a statement to itself.");
		SrcStat = NULL;
		DstStat = NULL;
		return;
	}

	pOut->ClearStatusBar();
}

void AddConnector::Execute()
{
	ReadActionParameters();

	if (SrcStat == NULL || DstStat == NULL)
		return;

	Connector* pConnector = new Connector(SrcStat, DstStat, OutletBranch);
	pManager->AddConn(pConnector);
	pManager->GetOutput()->PrintMessage("Connector added successfully.");
}
