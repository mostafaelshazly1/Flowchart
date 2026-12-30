#include "Paste.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Input.h"
#include "..\GUI\Output.h"
#include "..\Statements\Statement.h"

Paste::Paste(ApplicationManager* pAppManager) : Action(pAppManager)
{
	Position = Point(-1, -1);
}

void Paste::ReadActionParameters()
{
	Input* pIn = pManager->GetInput();
	Output* pOut = pManager->GetOutput();

	pOut->PrintMessage("Paste: Click in the drawing area to paste the statement");
	pIn->GetPointClicked(Position);
	pOut->ClearStatusBar();

	if (Position.y < UI.ToolBarHeight || Position.y + UI.ASSGN_HI > UI.height - UI.StatusBarHeight ||
		Position.x - UI.ASSGN_WDTH / 2 < 0 || Position.x + UI.ASSGN_WDTH / 2 > UI.DrawingAreaWidth)
	{
		pOut->PrintMessage("Error: Click inside the drawing area to paste.");
		Position = Point(-1, -1);
	}
}

void Paste::Execute()
{
	Output* pOut = pManager->GetOutput();
	Statement* pClip = pManager->GetClipboard();

	if (pClip == NULL)
	{
		pOut->PrintMessage("Error: Clipboard is empty. Copy or Cut a statement first.");
		return;
	}

	ReadActionParameters();
	if (Position.x < 0)
		return;

	Point Corner;
	Corner.x = Position.x - UI.ASSGN_WDTH / 2;
	Corner.y = Position.y;

	// Clone creates a new independent statement with a fresh unique ID and no connectors
	Statement* pNewStat = pClip->Clone();
	pNewStat->SetPosition(Corner);
	pNewStat->SetSelected(false);

	pManager->AddStatement(pNewStat);
	pOut->PrintMessage("Statement pasted successfully.");
}
