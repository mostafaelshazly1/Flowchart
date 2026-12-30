#include "AddVarAssign.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Input.h"
#include "..\GUI\Output.h"

using namespace std;

AddVarAssign::AddVarAssign(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void AddVarAssign::ReadActionParameters()
{
	Input* pIn = pManager->GetInput();
	Output* pOut = pManager->GetOutput();

	pOut->PrintMessage("Variable Assignment Statement: Click in the drawing area to add the statement");
	pIn->GetPointClicked(Position);
	pOut->ClearStatusBar();

	if (Position.y < UI.ToolBarHeight || Position.y + UI.ASSGN_HI > UI.height - UI.StatusBarHeight ||
		Position.x - UI.ASSGN_WDTH / 2 < 0 || Position.x + UI.ASSGN_WDTH / 2 > UI.DrawingAreaWidth)
	{
		pOut->PrintMessage("Error: Click inside the drawing area to place the statement.");
		Position = Point(-1, -1);
		return;
	}

	pOut->PrintMessage("Variable Assignment: Enter LHS variable name:");
	LHS = pIn->GetVariable(pOut);
	pOut->ClearStatusBar();

	pOut->PrintMessage("Variable Assignment: Enter RHS variable name:");
	RHS = pIn->GetVariable(pOut);
	pOut->ClearStatusBar();
}

void AddVarAssign::Execute()
{
	ReadActionParameters();
	if (Position.x < 0)
		return;

	Point Corner;
	Corner.x = Position.x - UI.ASSGN_WDTH / 2;
	Corner.y = Position.y;

	VarAssign* pAssign = new VarAssign(Corner, LHS, RHS);
	pManager->AddStatement(pAssign);
}
