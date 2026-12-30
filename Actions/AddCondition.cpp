#include "AddCondition.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Input.h"
#include "..\GUI\Output.h"

using namespace std;

AddCondition::AddCondition(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void AddCondition::ReadActionParameters()
{
	Input* pIn = pManager->GetInput();
	Output* pOut = pManager->GetOutput();

	pOut->PrintMessage("Conditional Statement: Click in the drawing area to add the statement");
	pIn->GetPointClicked(Position);
	pOut->ClearStatusBar();

	if (Position.y < UI.ToolBarHeight || Position.y + UI.ASSGN_HI > UI.height - UI.StatusBarHeight ||
		Position.x - UI.ASSGN_WDTH / 2 < 0 || Position.x + UI.ASSGN_WDTH / 2 > UI.DrawingAreaWidth)
	{
		pOut->PrintMessage("Error: Click inside the drawing area to place the statement.");
		Position = Point(-1, -1);
		return;
	}

	pOut->PrintMessage("Conditional Statement: Enter LHS variable name:");
	LHS = pIn->GetVariable(pOut);
	pOut->ClearStatusBar();

	pOut->PrintMessage("Conditional Statement: Enter comparison operator (==, !=, <, <=, >, >=):");
	CompOp = pIn->GetCompOperator(pOut);
	pOut->ClearStatusBar();

	pOut->PrintMessage("Conditional Statement: Enter RHS (variable or double value):");
	RHS = pIn->GetValueOrVariable(pOut);
	pOut->ClearStatusBar();
}

void AddCondition::Execute()
{
	ReadActionParameters();
	if (Position.x < 0)
		return;

	Point Corner;
	Corner.x = Position.x - UI.ASSGN_WDTH / 2;
	Corner.y = Position.y;

	Condition* pCond = new Condition(Corner, LHS, RHS, CompOp);
	pManager->AddStatement(pCond);
}
