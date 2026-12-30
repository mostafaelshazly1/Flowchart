#include "AddRead.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Input.h"
#include "..\GUI\Output.h"

using namespace std;

AddRead::AddRead(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void AddRead::ReadActionParameters()
{
	Input* pIn = pManager->GetInput();
	Output* pOut = pManager->GetOutput();

	pOut->PrintMessage("Read Statement: Click in the drawing area to add the statement");
	pIn->GetPointClicked(Position);
	pOut->ClearStatusBar();

	if (Position.y < UI.ToolBarHeight || Position.y + UI.ASSGN_HI > UI.height - UI.StatusBarHeight ||
		Position.x - UI.ASSGN_WDTH / 2 < UI.ASSGN_WDTH / 4 || Position.x + UI.ASSGN_WDTH / 2 > UI.DrawingAreaWidth)
	{
		pOut->PrintMessage("Error: Click inside the drawing area to place the statement.");
		Position = Point(-1, -1);
		return;
	}

	pOut->PrintMessage("Read Statement: Enter variable name to read:");
	name = pIn->GetVariable(pOut);
	pOut->ClearStatusBar();
}

void AddRead::Execute()
{
	ReadActionParameters();
	if (Position.x < 0)
		return;

	Point Corner;
	Corner.x = Position.x - UI.ASSGN_WDTH / 2;
	Corner.y = Position.y;

	Read* pRead = new Read(Corner, name);
	pManager->AddStatement(pRead);
}
