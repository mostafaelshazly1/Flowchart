#ifndef WRITE_H
#define WRITE_H

#include "Statement.h"

// Write statement class (parallelogram): outputs either a variable's value
// or a quoted text message to the Output Bar during simulation.
class Write : public Statement
{
private:
	string name;         // Variable name or quoted string message (e.g. "Enter a value")

	Connector* pOutConn; // Outgoing connector to the next statement
	Point Inlet;         // Point where incoming connectors enter
	Point Outlet;        // Point where the outgoing connector leaves
	Point LeftCorner;    // Top-left corner of the parallelogram

	virtual void UpdateStatementText();

public:
	Write(Point Lcorner = Point(0, 0), string name = "");

	void setName(const string& n);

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
