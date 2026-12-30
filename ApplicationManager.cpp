#include "ApplicationManager.h"
#include "Actions\AddStart.h"
#include "Actions\AddEnd.h"
#include "Actions\AddDeclaration.h"
#include "Actions\AddValueAssign.h"
#include "Actions\AddVarAssign.h"
#include "Actions\AddOprAssign.h"
#include "Actions\AddCondition.h"
#include "Actions\AddRead.h"
#include "Actions\AddWrite.h"
#include "Actions\AddConnector.h"
#include "Actions\Select.h"
#include "Actions\Edit.h"
#include "Actions\Delete.h"
#include "Actions\Copy.h"
#include "Actions\Cut.h"
#include "Actions\Paste.h"
#include "Actions\Save.h"
#include "Actions\Load.h"
#include "Actions\SwitchToSimMode.h"
#include "Actions\SwitchToDesignMode.h"
#include "Actions\Validate.h"
#include "Actions\Run.h"
#include "Actions\Debug.h"
#include "Actions\GenerateCode.h"
#include "Actions\Exit.h"
#include "GUI\Input.h"
#include "GUI\Output.h"
#include <queue>
#include <set>
#include <map>

using namespace std;

// Helper for recursive path-based variable validation during ValidateFlowchart
static bool ValidatePathVariables(Statement* pCurr, set<string> declaredVars,
	set<Statement*>& activePath, map<Statement*, set<set<string>>>& visitedStates, string& errMsg)
{
	if (pCurr == NULL)
		return true;

	// Avoid infinite recursion on cycles
	if (activePath.find(pCurr) != activePath.end())
		return true;

	// Avoid redundant re-exploration with the exact same declared-variable set
	if (visitedStates[pCurr].find(declaredVars) != visitedStates[pCurr].end())
		return true;
	visitedStates[pCurr].insert(declaredVars);

	if (!pCurr->ValidateVariables(declaredVars, errMsg))
		return false;

	if (pCurr->IsEnd())
		return true;

	activePath.insert(pCurr);

	bool ok = true;
	if (pCurr->IsConditional())
	{
		Connector* c1 = pCurr->GetOutConnector(1);
		Connector* c2 = pCurr->GetOutConnector(2);
		if (c1 && !ValidatePathVariables(c1->getDstStat(), declaredVars, activePath, visitedStates, errMsg))
			ok = false;
		if (ok && c2 && !ValidatePathVariables(c2->getDstStat(), declaredVars, activePath, visitedStates, errMsg))
			ok = false;
	}
	else
	{
		Connector* c = pCurr->GetOutConnector(0);
		if (c && !ValidatePathVariables(c->getDstStat(), declaredVars, activePath, visitedStates, errMsg))
			ok = false;
	}

	activePath.erase(pCurr);
	return ok;
}

// Constructor
ApplicationManager::ApplicationManager()
{
	pOut = new Output;
	pIn = pOut->CreateInput();

	StatCount = 0;
	ConnCount = 0;
	pSelectedStat = NULL;
	pSelectedConn = NULL;
	pClipboard = NULL;

	for (int i = 0; i < MaxCount; i++)
	{
		StatList[i] = NULL;
		ConnList[i] = NULL;
	}
}

//==================================================================================//
//								Actions Related Functions							//
//==================================================================================//

ActionType ApplicationManager::GetUserAction() const
{
	return pIn->GetUserAction();
}

void ApplicationManager::ExecuteAction(ActionType ActType)
{
	Action* pAct = NULL;

	switch (ActType)
	{
	case ADD_START:            pAct = new AddStart(this); break;
	case ADD_END:              pAct = new AddEnd(this); break;
	case ADD_DECLARE_VARIABLE: pAct = new AddDeclaration(this); break;
	case ADD_VALUE_ASSIGN:     pAct = new AddValueAssign(this); break;
	case ADD_VAR_ASSIGN:       pAct = new AddVarAssign(this); break;
	case ADD_OPER_ASSIGN:      pAct = new AddOprAssign(this); break;
	case ADD_CONDITION:        pAct = new AddCondition(this); break;
	case ADD_READ:             pAct = new AddRead(this); break;
	case ADD_WRITE:            pAct = new AddWrite(this); break;
	case ADD_CONNECTOR:        pAct = new AddConnector(this); break;

	case SELECT:               pAct = new Select(this); break;
	case EDIT_STAT:            pAct = new Edit(this); break;
	case DEL:                  pAct = new Delete(this); break;
	case COPY:                 pAct = new Copy(this); break;
	case CUT:                  pAct = new Cut(this); break;
	case PASTE:                pAct = new Paste(this); break;

	case SAVE:                 pAct = new Save(this); break;
	case LOAD:                 pAct = new Load(this); break;

	case SWITCH_SIM_MODE:      pAct = new SwitchToSimMode(this); break;
	case SWITCH_DSN_MODE:      pAct = new SwitchToDesignMode(this); break;
	case VALIDATE:             pAct = new Validate(this); break;
	case RUN:                  pAct = new Run(this); break;
	case DEBUG_CHART:          pAct = new Debug(this); break;
	case GENERATE_CODE:        pAct = new GenerateCode(this); break;

	case EXIT:                 pAct = new Exit(this); break;

	case STATUS:
	case DRAWING_AREA:
	case OUTPUT_AREA:
	case DSN_TOOL:
	case SIM_TOOL:
		return;
	}

	if (pAct != NULL)
	{
		pAct->Execute();
		delete pAct;
	}
}

//==================================================================================//
//						Statements & Connectors Management							//
//==================================================================================//

void ApplicationManager::AddStatement(Statement* pStat)
{
	if (StatCount < MaxCount && pStat != NULL)
		StatList[StatCount++] = pStat;
}

Statement* ApplicationManager::GetStatement(Point P) const
{
	for (int i = 0; i < StatCount; i++)
	{
		if (StatList[i]->InSide(P))
			return StatList[i];
	}
	return NULL;
}

Statement* ApplicationManager::GetStatementByID(int id) const
{
	for (int i = 0; i < StatCount; i++)
	{
		if (StatList[i]->GetID() == id)
			return StatList[i];
	}
	return NULL;
}

Statement* ApplicationManager::GetStartStatement() const
{
	for (int i = 0; i < StatCount; i++)
	{
		if (StatList[i]->IsStart())
			return StatList[i];
	}
	return NULL;
}

void ApplicationManager::DeleteStatement(Statement* pStat)
{
	if (pStat == NULL)
		return;

	// Delete all connectors connected to or from this statement (no free connectors allowed)
	for (int i = ConnCount - 1; i >= 0; i--)
	{
		if (ConnList[i]->getSrcStat() == pStat || ConnList[i]->getDstStat() == pStat)
		{
			DeleteConnector(ConnList[i]);
		}
	}

	// Remove statement from StatList and deallocate it
	for (int i = 0; i < StatCount; i++)
	{
		if (StatList[i] == pStat)
		{
			if (pSelectedStat == pStat)
				pSelectedStat = NULL;

			delete StatList[i];
			for (int j = i; j < StatCount - 1; j++)
				StatList[j] = StatList[j + 1];
			StatList[--StatCount] = NULL;
			break;
		}
	}
}

void ApplicationManager::AddConn(Connector* pConn)
{
	if (ConnCount < MaxCount && pConn != NULL)
		ConnList[ConnCount++] = pConn;
}

Connector* ApplicationManager::GetConnector(Point P) const
{
	for (int i = 0; i < ConnCount; i++)
	{
		if (ConnList[i]->InSide(P))
			return ConnList[i];
	}
	return NULL;
}

void ApplicationManager::DeleteConnector(Connector* pConn)
{
	if (pConn == NULL)
		return;

	for (int i = 0; i < ConnCount; i++)
	{
		if (ConnList[i] == pConn)
		{
			if (pSelectedConn == pConn)
				pSelectedConn = NULL;

			// Clear outgoing connector pointer on source statement
			if (pConn->getSrcStat() != NULL)
				pConn->getSrcStat()->RemoveOutConnector(pConn);

			delete ConnList[i];
			for (int j = i; j < ConnCount - 1; j++)
				ConnList[j] = ConnList[j + 1];
			ConnList[--ConnCount] = NULL;
			break;
		}
	}
}

void ApplicationManager::ClearAll()
{
	for (int i = 0; i < ConnCount; i++)
	{
		delete ConnList[i];
		ConnList[i] = NULL;
	}
	ConnCount = 0;

	for (int i = 0; i < StatCount; i++)
	{
		delete StatList[i];
		StatList[i] = NULL;
	}
	StatCount = 0;

	pSelectedStat = NULL;
	pSelectedConn = NULL;
}

void ApplicationManager::SaveAll(ofstream& OutFile) const
{
	OutFile << StatCount << "\n";
	for (int i = 0; i < StatCount; i++)
		StatList[i]->Save(OutFile);

	OutFile << ConnCount << "\n";
	for (int i = 0; i < ConnCount; i++)
		ConnList[i]->Save(OutFile);
}

bool ApplicationManager::ValidateFlowchart(string& errMsg) const
{
	if (StatCount == 0)
	{
		errMsg = "Validation Error: Flowchart is empty.";
		return false;
	}

	// 1. Check that there is exactly one Start and one End statement
	int startCount = 0;
	int endCount = 0;
	Statement* pStart = NULL;
	Statement* pEnd = NULL;

	for (int i = 0; i < StatCount; i++)
	{
		if (StatList[i]->IsStart())
		{
			startCount++;
			pStart = StatList[i];
		}
		if (StatList[i]->IsEnd())
		{
			endCount++;
			pEnd = StatList[i];
		}
	}

	if (startCount == 0)
	{
		errMsg = "Validation Error: Flowchart must have a Start statement.";
		return false;
	}
	if (startCount > 1)
	{
		errMsg = "Validation Error: Flowchart must have only one Start statement.";
		return false;
	}
	if (endCount == 0)
	{
		errMsg = "Validation Error: Flowchart must have an End statement.";
		return false;
	}
	if (endCount > 1)
	{
		errMsg = "Validation Error: Flowchart must have only one End statement.";
		return false;
	}

	// 2. Check that every statement has the required number of outgoing connectors
	for (int i = 0; i < StatCount; i++)
	{
		if (!StatList[i]->HasValidOutConnectors())
		{
			errMsg = "Validation Error: Statement '" + StatList[i]->GetText() +
				"' does not have the required outgoing connector(s).";
			return false;
		}
	}

	// 3. Check full connectivity from Start (BFS)
	set<Statement*> reachable;
	queue<Statement*> q;
	q.push(pStart);
	reachable.insert(pStart);

	while (!q.empty())
	{
		Statement* curr = q.front();
		q.pop();

		if (curr->IsEnd())
			continue;

		if (curr->IsConditional())
		{
			Connector* c1 = curr->GetOutConnector(1);
			Connector* c2 = curr->GetOutConnector(2);
			if (c1 && c1->getDstStat() && reachable.find(c1->getDstStat()) == reachable.end())
			{
				reachable.insert(c1->getDstStat());
				q.push(c1->getDstStat());
			}
			if (c2 && c2->getDstStat() && reachable.find(c2->getDstStat()) == reachable.end())
			{
				reachable.insert(c2->getDstStat());
				q.push(c2->getDstStat());
			}
		}
		else
		{
			Connector* c = curr->GetOutConnector(0);
			if (c && c->getDstStat() && reachable.find(c->getDstStat()) == reachable.end())
			{
				reachable.insert(c->getDstStat());
				q.push(c->getDstStat());
			}
		}
	}

	if ((int)reachable.size() != StatCount)
	{
		errMsg = "Validation Error: Flowchart is not fully connected (unreachable statement found).";
		return false;
	}

	if (reachable.find(pEnd) == reachable.end())
	{
		errMsg = "Validation Error: End statement is not reachable from Start.";
		return false;
	}

	// 4. Check that all variables are declared and initialized before use along all paths
	set<string> declaredVars;
	set<Statement*> activePath;
	map<Statement*, set<set<string>>> visitedStates;
	if (!ValidatePathVariables(pStart, declaredVars, activePath, visitedStates, errMsg))
		return false;

	return true;
}

//==================================================================================//
//							Selection & Clipboard Functions							//
//==================================================================================//

Statement* ApplicationManager::GetSelectedStatement() const
{
	return pSelectedStat;
}

Connector* ApplicationManager::GetSelectedConnector() const
{
	return pSelectedConn;
}

void ApplicationManager::SetSelectedStatement(Statement* pStat)
{
	pSelectedStat = pStat;
}

void ApplicationManager::SetSelectedConnector(Connector* pConn)
{
	if (pSelectedConn != NULL)
		pSelectedConn->setSelected(false);

	pSelectedConn = pConn;

	if (pSelectedConn != NULL)
		pSelectedConn->setSelected(true);
}

Statement* ApplicationManager::GetClipboard() const
{
	return pClipboard;
}

void ApplicationManager::SetClipboard(Statement* pStat)
{
	// Deallocate any previously stored clipboard statement to avoid memory leaks
	if (pClipboard != NULL && pClipboard != pStat)
		delete pClipboard;

	pClipboard = pStat;
}

//==================================================================================//
//							Interface Management Functions							//
//==================================================================================//

void ApplicationManager::UpdateInterface() const
{
	pOut->ClearDrawArea();

	for (int i = 0; i < StatCount; i++)
		StatList[i]->Draw(pOut);

	for (int i = 0; i < ConnCount; i++)
		ConnList[i]->Draw(pOut);
}

Input* ApplicationManager::GetInput() const
{
	return pIn;
}

Output* ApplicationManager::GetOutput() const
{
	return pOut;
}

// Destructor: deallocates all dynamically allocated memory
ApplicationManager::~ApplicationManager()
{
	ClearAll();
	if (pClipboard != NULL)
		delete pClipboard;
	delete pIn;
	delete pOut;
}
