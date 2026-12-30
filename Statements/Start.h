#ifndef START_H
#define START_H

#include "Statement.h"

// Start statement class: marks the entry point of a flowchart.
class Start : public Statement
{
private:
	Connector* pOutConn; // Start has one outgoing connector
	Point Outlet;        // Point where the outgoing connector leaves
	Point LeftCorner;    // Top-left corner of the oval bounding box

	virtual void UpdateStatementText();

public:
	Start(Point Lcorner = Point(0, 0));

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
	virtual bool IsStart() const { return true; }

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
