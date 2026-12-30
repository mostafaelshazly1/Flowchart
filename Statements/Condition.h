#ifndef CONDITION_H
#define CONDITION_H

#include "Statement.h"

// Conditional statement class (diamond shape): compares a variable against
// a value or another variable and branches along YES (branch 1) or NO (branch 2).
class Condition : public Statement
{
private:
	string LHS;           // Left-hand side variable name
	string RHS;           // Right-hand side (variable name or double value)
	string CompOp;        // Comparison operator (==, !=, >, <, >=, <=)

	Connector* pOutConn1; // YES (True) branch outgoing connector (branch 1)
	Connector* pOutConn2; // NO (False) branch outgoing connector (branch 2)

	Point Inlet;          // Top vertex of the diamond
	Point Outlet1;        // Right vertex of the diamond (YES branch)
	Point Outlet2;        // Left vertex of the diamond (NO branch)
	Point LeftCorner;     // Top-left corner of the diamond bounding box

	virtual void UpdateStatementText();

public:
	Condition(Point Lcorner = Point(0, 0), string LeftHS = "", string RightHS = "", string CompOp = "==");

	void setLHS(const string& L);
	void setRHS(const string& R);
	void setCompOp(const string& op);
	string GetConditionExpr() const;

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
	virtual bool IsConditional() const { return true; }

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
