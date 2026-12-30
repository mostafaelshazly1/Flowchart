#include "AddStart.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Input.h"
#include "..\GUI\Output.h"

using namespace std;

AddStart::AddStart(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void AddStart::ReadActionParameters()
{
	Input* pIn = pManager->GetInput();
	Output* pOut = pManager->GetOutput();

	pOut->PrintMessage("Start Statement: Click in the drawing area to add the statement");
	pIn->GetPointClicked(Position);
	pOut->ClearStatusBar();

	if (Position.y < UI.ToolBarHeight || Position.y + UI.ASSGN_HI > UI.height - UI.StatusBarHeight ||
		Position.x - UI.ASSGN_WDTH / 2 < 0 || Position.x + UI.ASSGN_WDTH / 2 > UI.DrawingAreaWidth)
	{
		pOut->PrintMessage("Error: Click inside the drawing area to place the statement.");
		Position = Point(-1, -1);
	}
}

void AddStart::Execute()
{
	ReadActionParameters();
	if (Position.x < 0)
		return;

	Point Corner;
	Corner.x = Position.x - UI.ASSGN_WDTH / 2;
	Corner.y = Position.y;

	Start* pStart = new Start(Corner);
	pManager->AddStatement(pStart);
}
