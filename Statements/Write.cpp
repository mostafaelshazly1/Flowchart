#include "Write.h"
#include "..\HelperFn.h"
#include <sstream>

using namespace std;

Write::Write(Point Lcorner, string n)
{
	name = n;
	pOutConn = NULL;
	SetPosition(Lcorner);
	UpdateStatementText();
}

void Write::setName(const string& n)
{
	name = n;
	UpdateStatementText();
}

void Write::SetPosition(Point Lcorner)
{
	LeftCorner = Lcorner;
	Inlet.x = LeftCorner.x + UI.ASSGN_WDTH / 2;
	Inlet.y = LeftCorner.y;
	Outlet.x = LeftCorner.x + UI.ASSGN_WDTH / 4; // Center of bottom edge of parallelogram
	Outlet.y = LeftCorner.y + UI.ASSGN_HI;
}

void Write::Draw(Output* pOut) const
{
	pOut->DrawWriteStat(LeftCorner, UI.ASSGN_WDTH, UI.ASSGN_HI, Text, Selected);
}

bool Write::InSide(Point p) const
{
	return (p.x >= LeftCorner.x - UI.ASSGN_WDTH / 4 && p.x <= LeftCorner.x + UI.ASSGN_WDTH &&
		p.y >= LeftCorner.y && p.y <= LeftCorner.y + UI.ASSGN_HI);
}

Point Write::GetOutlet(int branch) const
{
	return Outlet;
}

Point Write::GetInlet() const
{
	return Inlet;
}

void Write::SetOutConnector(Connector* pConn, int branch)
{
	pOutConn = pConn;
}

Connector* Write::GetOutConnector(int branch) const
{
	return pOutConn;
}

void Write::RemoveOutConnector(Connector* pConn)
{
	if (pOutConn == pConn)
		pOutConn = NULL;
}

bool Write::CanAddOutConnector(int branch) const
{
	return (pOutConn == NULL);
}

bool Write::HasValidOutConnectors() const
{
	return (pOutConn != NULL);
}

void Write::Edit(Input* pIn, Output* pOut)
{
	pOut->PrintMessage("Edit Write Statement - Enter variable name or quoted message:");
	name = pIn->GetVarOrMessage(pOut);
	UpdateStatementText();
	pOut->PrintMessage("Write statement updated.");
}

Statement* Write::Clone() const
{
	return new Write(LeftCorner, name);
}

void Write::Save(ofstream& OutFile) const
{
	OutFile << "WRITE\t" << ID << "\t" << LeftCorner.x << "\t" << LeftCorner.y
		<< "\t" << name << "\n";
}

void Write::Load(ifstream& Infile)
{
	int id;
	Point p;
	Infile >> id >> p.x >> p.y;
	string restOfLine;
	getline(Infile, restOfLine);
	// Trim leading and trailing whitespace
	size_t first = restOfLine.find_first_not_of(" \t\r\n");
	size_t last = restOfLine.find_last_not_of(" \t\r\n");
	if (first != string::npos)
		name = restOfLine.substr(first, last - first + 1);
	else
		name = "";

	SetID(id);
	SetPosition(p);
	UpdateStatementText();
}

bool Write::ValidateVariables(set<string>& declaredVars, string& errMsg) const
{
	if (IsStringLiteral(name))
		return true;

	if (declaredVars.find(name) == declaredVars.end())
	{
		errMsg = "Validation Error: Variable '" + name + "' in Write statement is not declared.";
		return false;
	}
	return true;
}

Statement* Write::Simulate(map<string, double>& vars, Input* pIn, Output* pOut,
	vector<string>& outputs, string& errMsg) const
{
	if (IsStringLiteral(name))
	{
		string msg = name.substr(1, name.length() - 2);
		outputs.push_back(msg);
	}
	else
	{
		ostringstream oss;
		oss << vars[name];
		outputs.push_back(oss.str());
	}
	return pOutConn ? pOutConn->getDstStat() : NULL;
}

void Write::GenerateCode(ofstream& OutFile, int indentLevel) const
{
	WriteIndent(OutFile, indentLevel);
	OutFile << "cout << " << name << " << endl;\n";
}

void Write::UpdateStatementText()
{
	ostringstream T;
	T << "Write " << name;
	Text = T.str();
}
