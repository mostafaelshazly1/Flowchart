#ifndef DECLARATION_H
#define DECLARATION_H

#include "Statement.h"

// Declaration statement class: declares and initializes a double variable.
class Declaration : public Statement
{
private:
	string LHS;          // Variable name to declare
	double RHS;          // Initial double value

	Connector* pOutConn; // Outgoing connector to the next statement
	Point Inlet;         // Point where incoming connectors enter
	Point Outlet;        // Point where the outgoing connector leaves
	Point LeftCorner;    // Top-left corner of the statement rectangle

	virtual void UpdateStatementText();

public:
	Declaration(Point Lcorner = Point(0, 0), string LeftHS = "x", double RightHS = 0.0);

	void setLHS(const string& L);
	void setRHS(double R);
	string getLHS() const { return LHS; }
	double getRHS() const { return RHS; }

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
