#include "Save.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Input.h"
#include "..\GUI\Output.h"
#include <fstream>

using namespace std;

Save::Save(ApplicationManager* pAppManager) : Action(pAppManager)
{
	FileName = "";
}

void Save::ReadActionParameters()
{
	Input* pIn = pManager->GetInput();
	Output* pOut = pManager->GetOutput();

	pOut->PrintMessage("Save Flowchart: Enter file name (e.g. chart.txt):");
	FileName = pIn->GetString(pOut);
	pOut->ClearStatusBar();
}

void Save::Execute()
{
	Output* pOut = pManager->GetOutput();
	ReadActionParameters();

	if (FileName.empty())
	{
		pOut->PrintMessage("Save cancelled.");
		return;
	}

	ofstream OutFile(FileName.c_str());
	if (!OutFile.is_open())
	{
		pOut->PrintMessage("Error: Could not open file '" + FileName + "' for writing.");
		return;
	}

	pManager->SaveAll(OutFile);
	OutFile.close();
	pOut->PrintMessage("Flowchart saved successfully to '" + FileName + "'.");
}
