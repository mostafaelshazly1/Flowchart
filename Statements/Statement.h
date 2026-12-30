#ifndef STATEMENT_H
#define STATEMENT_H

#include "..\DEFS.h"
#include "..\Connector.h"
#include "..\GUI\Output.h"
#include "..\GUI\Input.h"
#include <fstream>
#include <map>
#include <set>
#include <vector>
#include <string>

using namespace std;

// Base abstract class for all flowchart statements.
// Derived classes must override the virtual functions to implement
// statement-specific drawing, editing, cloning, persistence, validation,
// simulation, and C++ code generation.
class Statement
{
protected:
	int ID;                 // Unique identifier for each statement
	static int NextID;      // Counter used to assign unique IDs
	string Text;            // Statement text displayed inside the shape
	bool Selected;          // True if the statement is currently selected

	virtual void UpdateStatementText() = 0; // Rebuilds Text when statement data changes

	// Helper to emit indentation spaces in generated C++ code
	static void WriteIndent(ofstream& OutFile, int indentLevel);

public:
	Statement();
	virtual ~Statement();

	void SetSelected(bool s);
	bool IsSelected() const;

	int GetID() const;
	void SetID(int id);
	static void ResetNextID(int nextId = 1);
	string GetText() const;

	// -- Geometry & Drawing --
	virtual void Draw(Output* pOut) const = 0;
	virtual bool InSide(Point p) const = 0;
	virtual Point GetOutlet(int branch = 0) const = 0; // branch: 0=default, 1=YES, 2=NO
	virtual Point GetInlet() const = 0;
	virtual void SetPosition(Point Lcorner) = 0;

	// -- Connector Management --
	virtual void SetOutConnector(Connector* pConn, int branch = 0) = 0;
	virtual Connector* GetOutConnector(int branch = 0) const = 0;
	virtual void RemoveOutConnector(Connector* pConn) = 0;
	virtual bool CanAddOutConnector(int branch = 0) const = 0;
	virtual bool HasValidOutConnectors() const = 0;
	virtual bool IsConditional() const { return false; }
	virtual bool IsStart() const { return false; }
	virtual bool IsEnd() const { return false; }

	// -- Editing & Cloning --
	virtual void Edit(Input* pIn, Output* pOut) = 0;
	virtual Statement* Clone() const = 0;

	// -- File Save / Load --
	virtual void Save(ofstream& OutFile) const = 0;
	virtual void Load(ifstream& Infile) = 0;

	// -- Validation, Simulation & C++ Code Generation --
	virtual bool ValidateVariables(set<string>& declaredVars, string& errMsg) const = 0;
	virtual Statement* Simulate(map<string, double>& vars, Input* pIn, Output* pOut,
		vector<string>& outputs, string& errMsg) const = 0;
	virtual void GenerateCode(ofstream& OutFile, int indentLevel) const = 0;
};

#endif
