#include "Load.h"
#include "..\ApplicationManager.h"
#include "..\GUI\Input.h"
#include "..\GUI\Output.h"
#include "..\Statements\Start.h"
#include "..\Statements\End.h"
#include "..\Statements\Declaration.h"
#include "..\Statements\ValueAssign.h"
#include "..\Statements\VarAssign.h"
#include "..\Statements\OprAssign.h"
#include "..\Statements\Condition.h"
#include "..\Statements\Read.h"
#include "..\Statements\Write.h"
#include "..\Connector.h"
#include <fstream>

using namespace std;

Load::Load(ApplicationManager* pAppManager) : Action(pAppManager)
{
	FileName = "";
}

void Load::ReadActionParameters()
{
	Input* pIn = pManager->GetInput();
	Output* pOut = pManager->GetOutput();

	pOut->PrintMessage("Load Flowchart: Enter file name to load (e.g. chart.txt):");
	FileName = pIn->GetString(pOut);
	pOut->ClearStatusBar();
}

void Load::Execute()
{
	Output* pOut = pManager->GetOutput();
	ReadActionParameters();

	if (FileName.empty())
	{
		pOut->PrintMessage("Load cancelled.");
		return;
	}

	ifstream InFile(FileName.c_str());
	if (!InFile.is_open())
	{
		pOut->PrintMessage("Error: Could not open file '" + FileName + "' for reading.");
		return;
	}

	// Clear any existing flowchart before loading the new one
	pManager->ClearAll();
	Statement::ResetNextID(1);

	int statCount = 0;
	if (!(InFile >> statCount))
	{
		InFile.close();
		pOut->PrintMessage("Error: Invalid flowchart file format.");
		return;
	}

	for (int i = 0; i < statCount; i++)
	{
		string statType;
		InFile >> statType;

		Statement* pStat = NULL;
		if (statType == "STRT")
			pStat = new Start();
		else if (statType == "END")
			pStat = new End();
		else if (statType == "DECLARE")
			pStat = new Declaration();
		else if (statType == "VALUE_ASSIGN" || statType == "SMPL_ASSIGN")
			pStat = new ValueAssign();
		else if (statType == "VAR_ASSIGN")
			pStat = new VarAssign();
		else if (statType == "OP_ASSIGN")
			pStat = new OprAssign();
		else if (statType == "COND")
			pStat = new Condition();
		else if (statType == "READ")
			pStat = new Read();
		else if (statType == "WRITE")
			pStat = new Write();

		if (pStat != NULL)
		{
			pStat->Load(InFile);
			pManager->AddStatement(pStat);
		}
		else
		{
			// Skip unrecognized line safely
			string dummy;
			getline(InFile, dummy);
		}
	}

	int connCount = 0;
	if (InFile >> connCount)
	{
		for (int i = 0; i < connCount; i++)
		{
			int srcID, dstID, branch;
			if (InFile >> srcID >> dstID >> branch)
			{
				Statement* pSrc = pManager->GetStatementByID(srcID);
				Statement* pDst = pManager->GetStatementByID(dstID);
				if (pSrc != NULL && pDst != NULL)
				{
					Connector* pConn = new Connector(pSrc, pDst, branch);
					pManager->AddConn(pConn);
				}
			}
		}
	}

	InFile.close();
	pOut->PrintMessage("Flowchart loaded successfully from '" + FileName + "'.");
}
