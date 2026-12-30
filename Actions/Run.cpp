#include "Run.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Input.h"
#include "..\GUI\Output.h"
#include "..\Statements\Statement.h"
#include <map>
#include <vector>
#include <string>

using namespace std;

Run::Run(ApplicationManager* pAppManager) : Action(pAppManager)
{
}

void Run::ReadActionParameters()
{
}

void Run::Execute()
{
	Input* pIn = pManager->GetInput();
	Output* pOut = pManager->GetOutput();
	string errMsg;

	// Always validate the flowchart before running
	if (!pManager->ValidateFlowchart(errMsg))
	{
		pOut->PrintMessage(errMsg);
		return;
	}

	pOut->ClearOutputBar();
	pOut->DrawOutputLine(0, "--- Program Output ---");

	map<string, double> vars;
	vector<string> outputs;
	string runtimeErr;
	int printedCount = 0;

	Statement* pCurr = pManager->GetStartStatement();
	const int MAX_STEPS = 100000;
	int steps = 0;

	while (pCurr != NULL && steps < MAX_STEPS)
	{
		pCurr = pCurr->Simulate(vars, pIn, pOut, outputs, runtimeErr);

		// Immediately render any newly produced Write outputs
		while (printedCount < (int)outputs.size())
		{
			pOut->DrawOutputLine(printedCount + 1, outputs[printedCount]);
			printedCount++;
		}

		if (!runtimeErr.empty())
		{
			pOut->PrintMessage(runtimeErr);
			return;
		}
		steps++;
	}

	if (steps >= MAX_STEPS)
	{
		pOut->PrintMessage("Runtime Error: Execution halted (possible infinite loop).");
		return;
	}

	pOut->PrintMessage("Simulation completed successfully.");
}
