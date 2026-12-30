#include "Debug.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Input.h"
#include "..\GUI\Output.h"
#include "..\Statements\Statement.h"
#include <map>
#include <vector>
#include <sstream>
#include <string>

using namespace std;

Debug::Debug(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void Debug::ReadActionParameters()
{
}

void Debug::Execute()
{
	Input* pIn = pManager->GetInput();
	Output* pOut = pManager->GetOutput();
	string errMsg;

	// Validate the flowchart before debugging
	if (!pManager->ValidateFlowchart(errMsg))
	{
		pOut->PrintMessage(errMsg);
		return;
	}

	pOut->ClearOutputBar();
	map<string, double> vars;
	vector<string> outputs;
	string runtimeErr;

	Statement* pCurr = pManager->GetStartStatement();
	const int MAX_STEPS = 100000;
	int steps = 0;

	while (pCurr != NULL && steps < MAX_STEPS)
	{
		// Highlight the statement about to be executed
		pCurr->SetSelected(true);
		pManager->UpdateInterface();
		pOut->PrintMessage("Debug Step " + to_string(steps + 1) + ": [" + pCurr->GetText() + "] - Click anywhere to execute");

		Point clickPt;
		pIn->GetPointClicked(clickPt);

		Statement* pNext = pCurr->Simulate(vars, pIn, pOut, outputs, runtimeErr);
		pCurr->SetSelected(false);

		// Render live variable values and accumulated program output in the Output Bar
		pOut->ClearOutputBar();
		int line = 0;
		pOut->DrawOutputLine(line++, "--- Variables ---");
		for (map<string, double>::const_iterator it = vars.begin(); it != vars.end(); ++it)
		{
			ostringstream oss;
			oss << it->first << " = " << it->second;
			pOut->DrawOutputLine(line++, oss.str());
		}

		line++;
		pOut->DrawOutputLine(line++, "--- Program Output ---");
		for (size_t i = 0; i < outputs.size(); i++)
		{
			pOut->DrawOutputLine(line++, outputs[i]);
		}

		if (!runtimeErr.empty())
		{
			pManager->UpdateInterface();
			pOut->PrintMessage(runtimeErr);
			return;
		}

		pCurr = pNext;
		steps++;
	}

	pManager->UpdateInterface();
	if (steps >= MAX_STEPS)
		pOut->PrintMessage("Debug Error: Execution halted (possible infinite loop).");
	else
		pOut->PrintMessage("Debug completed successfully.");
}
