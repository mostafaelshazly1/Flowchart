#include "Select.h"
#include "..\ApplicationManager.h"
#include "..\Statements\Statement.h"
#include "..\Connector.h"

Select::Select(ApplicationManager* pApp) : Action(pApp)
{
}

void Select::ReadActionParameters()
{
	Input* pIn = pManager->GetInput();
	Output* pOut = pManager->GetOutput();

	pOut->PrintMessage("Select: Click on a statement or connector");
	pIn->GetPointClicked(Position);
	pOut->ClearStatusBar();
}

void Select::Execute()
{
	ReadActionParameters();

	Statement* oldStat = pManager->GetSelectedStatement();
	Connector* oldConn = pManager->GetSelectedConnector();

	Statement* clickedStat = pManager->GetStatement(Position);
	Connector* clickedConn = pManager->GetConnector(Position);

	// Clicked on an empty area -> make no change
	if (!clickedStat && !clickedConn)
		return;

	// Case 1: Clicked on already-selected statement -> unselect it
	if (clickedStat && clickedStat == oldStat)
	{
		clickedStat->SetSelected(false);
		pManager->SetSelectedStatement(NULL);
		return;
	}

	// Case 2: Clicked on already-selected connector -> unselect it
	if (!clickedStat && clickedConn && clickedConn == oldConn)
	{
		pManager->SetSelectedConnector(NULL);
		return;
	}

	// Unselect previously selected statement or connector
	if (oldStat)
	{
		oldStat->SetSelected(false);
		pManager->SetSelectedStatement(NULL);
	}
	if (oldConn)
	{
		pManager->SetSelectedConnector(NULL);
	}

	// Case 3: Select newly clicked statement (statements take priority over connectors)
	if (clickedStat)
	{
		clickedStat->SetSelected(true);
		pManager->SetSelectedStatement(clickedStat);
		return;
	}

	// Case 4: Select newly clicked connector
	if (clickedConn)
	{
		pManager->SetSelectedConnector(clickedConn);
		return;
	}
}
