#include "GenerateCode.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Input.h"
#include "..\GUI\Output.h"
#include "..\Statements\Condition.h"
#include <queue>

using namespace std;

GenerateCode::GenerateCode(ApplicationManager* pAppManager) : Action(pAppManager)
{
	FileName = "";
}

void GenerateCode::WriteIndent(ofstream& OutFile, int indentLevel)
{
	for (int i = 0; i < indentLevel; i++)
		OutFile << "    ";
}

bool GenerateCode::CanReach(Statement* from, Statement* target, Statement* stopNode) const
{
	if (from == NULL || target == NULL)
		return false;

	set<Statement*> visited;
	queue<Statement*> q;
	q.push(from);
	visited.insert(from);

	while (!q.empty())
	{
		Statement* curr = q.front();
		q.pop();

		if (curr == target)
			return true;
		if (curr == stopNode || curr->IsEnd())
			continue;

		if (curr->IsConditional())
		{
			Connector* c1 = curr->GetOutConnector(1);
			Connector* c2 = curr->GetOutConnector(2);
			if (c1 && c1->getDstStat() && visited.find(c1->getDstStat()) == visited.end())
			{
				visited.insert(c1->getDstStat());
				q.push(c1->getDstStat());
			}
			if (c2 && c2->getDstStat() && visited.find(c2->getDstStat()) == visited.end())
			{
				visited.insert(c2->getDstStat());
				q.push(c2->getDstStat());
			}
		}
		else
		{
			Connector* c = curr->GetOutConnector(0);
			if (c && c->getDstStat() && visited.find(c->getDstStat()) == visited.end())
			{
				visited.insert(c->getDstStat());
				q.push(c->getDstStat());
			}
		}
	}
	return false;
}

Statement* GenerateCode::FindMergeNode(Statement* branchA, Statement* branchB, Statement* stopNode) const
{
	// Collect all nodes reachable from branchB up to stopNode
	set<Statement*> reachB;
	queue<Statement*> qB;
	if (branchB != NULL)
	{
		qB.push(branchB);
		reachB.insert(branchB);
	}
	while (!qB.empty())
	{
		Statement* curr = qB.front();
		qB.pop();
		if (curr == stopNode || curr->IsEnd())
			continue;

		if (curr->IsConditional())
		{
			Connector* c1 = curr->GetOutConnector(1);
			Connector* c2 = curr->GetOutConnector(2);
			if (c1 && c1->getDstStat() && reachB.find(c1->getDstStat()) == reachB.end())
			{
				reachB.insert(c1->getDstStat());
				qB.push(c1->getDstStat());
			}
			if (c2 && c2->getDstStat() && reachB.find(c2->getDstStat()) == reachB.end())
			{
				reachB.insert(c2->getDstStat());
				qB.push(c2->getDstStat());
			}
		}
		else
		{
			Connector* c = curr->GetOutConnector(0);
			if (c && c->getDstStat() && reachB.find(c->getDstStat()) == reachB.end())
			{
				reachB.insert(c->getDstStat());
				qB.push(c->getDstStat());
			}
		}
	}

	// BFS from branchA to find the closest node that is also reachable from branchB
	set<Statement*> visitedA;
	queue<Statement*> qA;
	if (branchA != NULL)
	{
		qA.push(branchA);
		visitedA.insert(branchA);
	}
	while (!qA.empty())
	{
		Statement* curr = qA.front();
		qA.pop();

		if (reachB.find(curr) != reachB.end())
			return curr;

		if (curr == stopNode || curr->IsEnd())
			continue;

		if (curr->IsConditional())
		{
			Connector* c1 = curr->GetOutConnector(1);
			Connector* c2 = curr->GetOutConnector(2);
			if (c1 && c1->getDstStat() && visitedA.find(c1->getDstStat()) == visitedA.end())
			{
				visitedA.insert(c1->getDstStat());
				qA.push(c1->getDstStat());
			}
			if (c2 && c2->getDstStat() && visitedA.find(c2->getDstStat()) == visitedA.end())
			{
				visitedA.insert(c2->getDstStat());
				qA.push(c2->getDstStat());
			}
		}
		else
		{
			Connector* c = curr->GetOutConnector(0);
			if (c && c->getDstStat() && visitedA.find(c->getDstStat()) == visitedA.end())
			{
				visitedA.insert(c->getDstStat());
				qA.push(c->getDstStat());
			}
		}
	}

	return stopNode;
}

void GenerateCode::EmitSequence(Statement* pCurr, Statement* stopNode, ofstream& OutFile,
	int indentLevel, set<Statement*>& emittedInScope) const
{
	while (pCurr != NULL && pCurr != stopNode)
	{
		if (pCurr->IsStart())
		{
			pCurr->GenerateCode(OutFile, indentLevel);
			Connector* c = pCurr->GetOutConnector(0);
			pCurr = c ? c->getDstStat() : NULL;
			continue;
		}

		if (pCurr->IsEnd())
		{
			pCurr->GenerateCode(OutFile, indentLevel);
			return;
		}

		// Prevent infinite recursion on unstructured cycles
		if (emittedInScope.find(pCurr) != emittedInScope.end())
			return;
		emittedInScope.insert(pCurr);

		if (pCurr->IsConditional())
		{
			Condition* pCond = dynamic_cast<Condition*>(pCurr);
			Statement* yesNode = pCurr->GetOutConnector(1) ? pCurr->GetOutConnector(1)->getDstStat() : NULL;
			Statement* noNode  = pCurr->GetOutConnector(2) ? pCurr->GetOutConnector(2)->getDstStat() : NULL;

			bool yesLoopsBack = CanReach(yesNode, pCurr, stopNode);
			bool noLoopsBack  = CanReach(noNode, pCurr, stopNode);

			if (yesLoopsBack && !noLoopsBack)
			{
				// Structured while-loop with body on YES branch
				WriteIndent(OutFile, indentLevel);
				OutFile << "while (" << pCond->GetConditionExpr() << ")\n";
				WriteIndent(OutFile, indentLevel);
				OutFile << "{\n";
				set<Statement*> loopVisited;
				EmitSequence(yesNode, pCurr, OutFile, indentLevel + 1, loopVisited);
				WriteIndent(OutFile, indentLevel);
				OutFile << "}\n";

				pCurr = noNode;
			}
			else if (noLoopsBack && !yesLoopsBack)
			{
				// Structured while-loop with body on NO branch (negated condition)
				WriteIndent(OutFile, indentLevel);
				OutFile << "while (!(" << pCond->GetConditionExpr() << "))\n";
				WriteIndent(OutFile, indentLevel);
				OutFile << "{\n";
				set<Statement*> loopVisited;
				EmitSequence(noNode, pCurr, OutFile, indentLevel + 1, loopVisited);
				WriteIndent(OutFile, indentLevel);
				OutFile << "}\n";

				pCurr = yesNode;
			}
			else
			{
				// Structured if / if-else statement
				Statement* mergeNode = FindMergeNode(yesNode, noNode, stopNode);

				pCurr->GenerateCode(OutFile, indentLevel); // Emits: if (cond)
				WriteIndent(OutFile, indentLevel);
				OutFile << "{\n";
				set<Statement*> yesVisited;
				EmitSequence(yesNode, mergeNode, OutFile, indentLevel + 1, yesVisited);
				WriteIndent(OutFile, indentLevel);
				OutFile << "}\n";

				if (noNode != mergeNode)
				{
					WriteIndent(OutFile, indentLevel);
					OutFile << "else\n";
					WriteIndent(OutFile, indentLevel);
					OutFile << "{\n";
					set<Statement*> noVisited;
					EmitSequence(noNode, mergeNode, OutFile, indentLevel + 1, noVisited);
					WriteIndent(OutFile, indentLevel);
					OutFile << "}\n";
				}

				pCurr = mergeNode;
			}
		}
		else
		{
			pCurr->GenerateCode(OutFile, indentLevel);
			Connector* c = pCurr->GetOutConnector(0);
			pCurr = c ? c->getDstStat() : NULL;
		}
	}
}

void GenerateCode::ReadActionParameters()
{
	Input* pIn = pManager->GetInput();
	Output* pOut = pManager->GetOutput();

	pOut->PrintMessage("Generate C++ Code: Enter output file name (e.g. program.cpp):");
	FileName = pIn->GetString(pOut);
	pOut->ClearStatusBar();
}

void GenerateCode::Execute()
{
	Output* pOut = pManager->GetOutput();
	string errMsg;

	// Validate flowchart before generating code
	if (!pManager->ValidateFlowchart(errMsg))
	{
		pOut->PrintMessage(errMsg);
		return;
	}

	ReadActionParameters();
	if (FileName.empty())
	{
		pOut->PrintMessage("Code generation cancelled.");
		return;
	}

	ofstream OutFile(FileName.c_str());
	if (!OutFile.is_open())
	{
		pOut->PrintMessage("Error: Could not open file '" + FileName + "' for writing.");
		return;
	}

	Statement* pStart = pManager->GetStartStatement();
	set<Statement*> emitted;
	EmitSequence(pStart, NULL, OutFile, 1, emitted);

	OutFile.close();
	pOut->PrintMessage("C++ code generated successfully in '" + FileName + "'.");
}
