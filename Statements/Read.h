#ifndef READ_H
#define READ_H

#include "Statement.h"

// Read statement class (parallelogram): reads a double value from the keyboard
// into a variable during simulation.
class Read : public Statement
{
private:
	string name;         // Name of the variable to read

	Connector* pOutConn; // Outgoing connector to the next statement
	Point Inlet;         // Point where incoming connectors enter
	Point Outlet;        // Point where the outgoing connector leaves
	Point LeftCorner;    // Top-left corner of the parallelogram

	virtual void UpdateStatementText();

public:
	Read(Point Lcorner = Point(0, 0), string name = "");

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
