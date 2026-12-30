#ifndef GENERATE_CODE_H
#define GENERATE_CODE_H

#include "Action.h"
#include "..\Statements\Statement.h"
#include <fstream>
#include <set>
#include <string>

using namespace std;

// [BONUS] Action class responsible for generating an equivalent C++ source file
// from the validated flowchart without using goto statements.
class GenerateCode : public Action
{
private:
	string FileName; // Output .cpp file name entered by the user

	// Graph helpers for structured control-flow emission (if/else and while loops)
	bool CanReach(Statement* from, Statement* target, Statement* stopNode) const;
	Statement* FindMergeNode(Statement* branchA, Statement* branchB, Statement* stopNode) const;
	void EmitSequence(Statement* pCurr, Statement* stopNode, ofstream& OutFile,
		int indentLevel, set<Statement*>& emittedInScope) const;
	static void WriteIndent(ofstream& OutFile, int indentLevel);

public:
	GenerateCode(ApplicationManager* pAppManager);

	virtual void ReadActionParameters();
	virtual void Execute();
};

#endif
