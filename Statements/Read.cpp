#include "Read.h"
#include <sstream>

using namespace std;

Read::Read(Point Lcorner, string n)
{
	name = n;
	pOutConn = NULL;
	SetPosition(Lcorner);
	UpdateStatementText();
}

void Read::setName(const string& n)
{
	name = n;
	UpdateStatementText();
}

void Read::SetPosition(Point Lcorner)
{
	LeftCorner = Lcorner;
	Inlet.x = LeftCorner.x + UI.ASSGN_WDTH / 2;
	Inlet.y = LeftCorner.y;
	Outlet.x = LeftCorner.x + UI.ASSGN_WDTH / 4; // Center of bottom edge of parallelogram
	Outlet.y = LeftCorner.y + UI.ASSGN_HI;
}

void Read::Draw(Output* pOut) const
{
	pOut->DrawReadStat(LeftCorner, UI.ASSGN_WDTH, UI.ASSGN_HI, Text, Selected);
}

bool Read::InSide(Point p) const
{
	return (p.x >= LeftCorner.x - UI.ASSGN_WDTH / 4 && p.x <= LeftCorner.x + UI.ASSGN_WDTH &&
		p.y >= LeftCorner.y && p.y <= LeftCorner.y + UI.ASSGN_HI);
}

Point Read::GetOutlet(int branch) const
{
	return Outlet;
}

Point Read::GetInlet() const
{
	return Inlet;
}

void Read::SetOutConnector(Connector* pConn, int branch)
{
	pOutConn = pConn;
}

Connector* Read::GetOutConnector(int branch) const
{
	return pOutConn;
}

void Read::RemoveOutConnector(Connector* pConn)
{
	if (pOutConn == pConn)
		pOutConn = NULL;
}

bool Read::CanAddOutConnector(int branch) const
{
	return (pOutConn == NULL);
}

bool Read::HasValidOutConnectors() const
{
	return (pOutConn != NULL);
}

void Read::Edit(Input* pIn, Output* pOut)
{
	pOut->PrintMessage("Edit Read Statement - Enter new variable name:");
	name = pIn->GetVariable(pOut);
	UpdateStatementText();
	pOut->PrintMessage("Read statement updated.");
}

Statement* Read::Clone() const
{
	return new Read(LeftCorner, name);
}

void Read::Save(ofstream& OutFile) const
{
	OutFile << "READ\t" << ID << "\t" << LeftCorner.x << "\t" << LeftCorner.y
		<< "\t" << name << "\n";
}

void Read::Load(ifstream& Infile)
{
	int id;
	Point p;
	Infile >> id >> p.x >> p.y >> name;
	SetID(id);
	SetPosition(p);
	UpdateStatementText();
}

bool Read::ValidateVariables(set<string>& declaredVars, string& errMsg) const
{
	if (declaredVars.find(name) == declaredVars.end())
	{
		errMsg = "Validation Error: Variable '" + name + "' in Read statement is not declared.";
		return false;
	}
	return true;
}

Statement* Read::Simulate(map<string, double>& vars, Input* pIn, Output* pOut,
	vector<string>& outputs, string& errMsg) const
{
	pOut->PrintMessage("Enter value for " + name + ":");
	double val = pIn->GetValue(pOut);
	vars[name] = val;
	return pOutConn ? pOutConn->getDstStat() : NULL;
}

void Read::GenerateCode(ofstream& OutFile, int indentLevel) const
{
	WriteIndent(OutFile, indentLevel);
	OutFile << "cin >> " << name << ";\n";
}

void Read::UpdateStatementText()
{
	ostringstream T;
	T << "Read " << name;
	Text = T.str();
}
