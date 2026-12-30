#include "Declaration.h"
#include <sstream>

using namespace std;

Declaration::Declaration(Point Lcorner, string LeftHS, double RightHS)
{
	LHS = LeftHS;
	RHS = RightHS;
	pOutConn = NULL;
	SetPosition(Lcorner);
	UpdateStatementText();
}

void Declaration::setLHS(const string& L)
{
	LHS = L;
	UpdateStatementText();
}

void Declaration::setRHS(double R)
{
	RHS = R;
	UpdateStatementText();
}

void Declaration::SetPosition(Point Lcorner)
{
	LeftCorner = Lcorner;
	Inlet.x = LeftCorner.x + UI.ASSGN_WDTH / 2;
	Inlet.y = LeftCorner.y;
	Outlet.x = Inlet.x;
	Outlet.y = LeftCorner.y + UI.ASSGN_HI;
}

void Declaration::Draw(Output* pOut) const
{
	pOut->DrawDeclareStat(LeftCorner, UI.ASSGN_WDTH, UI.ASSGN_HI, Text, Selected);
}

bool Declaration::InSide(Point p) const
{
	return (p.x >= LeftCorner.x && p.x <= LeftCorner.x + UI.ASSGN_WDTH &&
		p.y >= LeftCorner.y && p.y <= LeftCorner.y + UI.ASSGN_HI);
}

Point Declaration::GetOutlet(int branch) const
{
	return Outlet;
}

Point Declaration::GetInlet() const
{
	return Inlet;
}

void Declaration::SetOutConnector(Connector* pConn, int branch)
{
	pOutConn = pConn;
}

Connector* Declaration::GetOutConnector(int branch) const
{
	return pOutConn;
}

void Declaration::RemoveOutConnector(Connector* pConn)
{
	if (pOutConn == pConn)
		pOutConn = NULL;
}

bool Declaration::CanAddOutConnector(int branch) const
{
	return (pOutConn == NULL);
}

bool Declaration::HasValidOutConnectors() const
{
	return (pOutConn != NULL);
}

void Declaration::Edit(Input* pIn, Output* pOut)
{
	pOut->PrintMessage("Edit Declaration - Enter new variable name:");
	LHS = pIn->GetVariable(pOut);
	pOut->PrintMessage("Edit Declaration - Enter initial double value:");
	RHS = pIn->GetValue(pOut);
	UpdateStatementText();
	pOut->PrintMessage("Declaration statement updated.");
}

Statement* Declaration::Clone() const
{
	return new Declaration(LeftCorner, LHS, RHS);
}

void Declaration::Save(ofstream& OutFile) const
{
	OutFile << "DECLARE\t" << ID << "\t" << LeftCorner.x << "\t" << LeftCorner.y
		<< "\t" << LHS << "\t" << RHS << "\n";
}

void Declaration::Load(ifstream& Infile)
{
	int id;
	Point p;
	Infile >> id >> p.x >> p.y;
	string restOfLine;
	getline(Infile, restOfLine);
	istringstream iss(restOfLine);
	LHS = "x";
	RHS = 0.0;
	iss >> LHS;
	if (!(iss >> RHS))
		RHS = 0.0;

	SetID(id);
	SetPosition(p);
	UpdateStatementText();
}

bool Declaration::ValidateVariables(set<string>& declaredVars, string& errMsg) const
{
	declaredVars.insert(LHS);
	return true;
}

Statement* Declaration::Simulate(map<string, double>& vars, Input* pIn, Output* pOut,
	vector<string>& outputs, string& errMsg) const
{
	vars[LHS] = RHS;
	return pOutConn ? pOutConn->getDstStat() : NULL;
}

void Declaration::GenerateCode(ofstream& OutFile, int indentLevel) const
{
	WriteIndent(OutFile, indentLevel);
	OutFile << "double " << LHS << " = " << RHS << ";\n";
}

void Declaration::UpdateStatementText()
{
	ostringstream T;
	T << "double " << LHS << " = " << RHS;
	Text = T.str();
}
