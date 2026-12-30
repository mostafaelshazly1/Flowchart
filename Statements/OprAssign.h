#ifndef OPR_ASSIGN_H
#define OPR_ASSIGN_H

#include "Statement.h"

// Operator Assignment statement class: assigns the result of a binary arithmetic
// operation (+, -, *, /) to a variable (LHS = RHS1 Op RHS2).
class OprAssign : public Statement
{
private:
	string LHS;          // Destination variable name
	string RHS1;         // First operand (variable name or double value)
	string RHS2;         // Second operand (variable name or double value)
	char Op;             // Arithmetic operator (+, -, *, /)

	Connector* pOutConn; // Outgoing connector to the next statement
	Point Inlet;         // Point where incoming connectors enter
	Point Outlet;        // Point where the outgoing connector leaves
	Point LeftCorner;    // Top-left corner of the statement rectangle

	virtual void UpdateStatementText();

public:
	OprAssign(Point Lcorner = Point(0, 0), string LeftHS = "", string RightHS1 = "",
		string RightHS2 = "", char operation = '+');

	void setLHS(const string& L);
	void setRHS1(const string& R1);
	void setRHS2(const string& R2);
	void setOp(char operation);

	virtual void Draw(Output* pOut) const;
	virtual bool InSide(Point p) const;
	virtual Point GetOutlet(int branch = 0) const;
	virtual Point GetInlet() const;
	virtual void SetPosition(Point Lcorner);

	virtual void SetOutConnector(Connector* pConn, int branch = 0);
	virtual Connector* GetOutConnector(int branch = 0) const;
	virtual void RemoveOutConnector(Connector* pConn);
	virtual bool CanAddOutConnector(int branch = 0) const;
	virtual bool HasValidOutConnectors() const;

	virtual void Edit(Input* pIn, Output* pOut);
	virtual Statement* Clone() const;

	virtual void Save(ofstream& OutFile) const;
	virtual void Load(ifstream& Infile);

	virtual bool ValidateVariables(set<string>& declaredVars, string& errMsg) const;
	virtual Statement* Simulate(map<string, double>& vars, Input* pIn, Output* pOut,
		vector<string>& outputs, string& errMsg) const;
	virtual void GenerateCode(ofstream& OutFile, int indentLevel) const;
};

#endif
