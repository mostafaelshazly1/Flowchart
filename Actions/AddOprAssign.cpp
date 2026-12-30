#include "AddOprAssign.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Input.h"
#include "..\GUI\Output.h"

using namespace std;

AddOprAssign::AddOprAssign(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void AddOprAssign::ReadActionParameters()
{
	Input* pIn = pManager->GetInput();
	Output* pOut = pManager->GetOutput();

	pOut->PrintMessage("Operator Assignment Statement: Click in the drawing area to add the statement");
	pIn->GetPointClicked(Position);
	pOut->ClearStatusBar();

	if (Position.y < UI.ToolBarHeight || Position.y + UI.ASSGN_HI > UI.height - UI.StatusBarHeight ||
		Position.x - UI.ASSGN_WDTH / 2 < 0 || Position.x + UI.ASSGN_WDTH / 2 > UI.DrawingAreaWidth)
	{
		pOut->PrintMessage("Error: Click inside the drawing area to place the statement.");
		Position = Point(-1, -1);
		return;
	}

	pOut->PrintMessage("Operator Assignment: Enter LHS variable name:");
	LHS = pIn->GetVariable(pOut);
	pOut->ClearStatusBar();

	pOut->PrintMessage("Operator Assignment: Enter first RHS operand (variable or value):");
	RHS1 = pIn->GetValueOrVariable(pOut);
	pOut->ClearStatusBar();

	pOut->PrintMessage("Operator Assignment: Enter arithmetic operator (+, -, *, /):");
	Operator = pIn->GetArithOperator(pOut);
	pOut->ClearStatusBar();

	pOut->PrintMessage("Operator Assignment: Enter second RHS operand (variable or value):");
	RHS2 = pIn->GetValueOrVariable(pOut);
	pOut->ClearStatusBar();
}

void AddOprAssign::Execute()
{
	ReadActionParameters();
	if (Position.x < 0)
		return;

	Point Corner;
	Corner.x = Position.x - UI.ASSGN_WDTH / 2;
	Corner.y = Position.y;

	OprAssign* pAssign = new OprAssign(Corner, LHS, RHS1, RHS2, Operator);
	pManager->AddStatement(pAssign);
}
