#include "ValueAssign.h"
#include <sstream>

using namespace std;

ValueAssign::ValueAssign(Point Lcorner, string LeftHS, double RightHS)
{
	LHS = LeftHS;
	RHS = RightHS;
	pOutConn = NULL;
	SetPosition(Lcorner);
	UpdateStatementText();
}

void ValueAssign::setLHS(const string& L)
{
	LHS = L;
	UpdateStatementText();
}

void ValueAssign::setRHS(double R)
{
	RHS = R;
	UpdateStatementText();
}

void ValueAssign::SetPosition(Point Lcorner)
{
	LeftCorner = Lcorner;
	Inlet.x = LeftCorner.x + UI.ASSGN_WDTH / 2;
	Inlet.y = LeftCorner.y;
	Outlet.x = Inlet.x;
	Outlet.y = LeftCorner.y + UI.ASSGN_HI;
}

void ValueAssign::Draw(Output* pOut) const
{
	pOut->DrawAssign(LeftCorner, UI.ASSGN_WDTH, UI.ASSGN_HI, Text, Selected);
}

bool ValueAssign::InSide(Point p) const
{
	return (p.x >= LeftCorner.x && p.x <= LeftCorner.x + UI.ASSGN_WDTH &&
		p.y >= LeftCorner.y && p.y <= LeftCorner.y + UI.ASSGN_HI);
}

Point ValueAssign::GetOutlet(int branch) const
{
	return Outlet;
}

Point ValueAssign::GetInlet() const
{
	return Inlet;
}

void ValueAssign::SetOutConnector(Connector* pConn, int branch)
{
	pOutConn = pConn;
}

Connector* ValueAssign::GetOutConnector(int branch) const
{
	return pOutConn;
}

void ValueAssign::RemoveOutConnector(Connector* pConn)
{
	if (pOutConn == pConn)
		pOutConn = NULL;
}

bool ValueAssign::CanAddOutConnector(int branch) const
{
	return (pOutConn == NULL);
}

bool ValueAssign::HasValidOutConnectors() const
{
	return (pOutConn != NULL);
}

void ValueAssign::Edit(Input* pIn, Output* pOut)
{
	pOut->PrintMessage("Edit Value Assignment - Enter new LHS variable:");
	LHS = pIn->GetVariable(pOut);
	pOut->PrintMessage("Edit Value Assignment - Enter new RHS double value:");
	RHS = pIn->GetValue(pOut);
	UpdateStatementText();
	pOut->PrintMessage("Value Assignment statement updated.");
}

Statement* ValueAssign::Clone() const
{
	return new ValueAssign(LeftCorner, LHS, RHS);
}

void ValueAssign::Save(ofstream& OutFile) const
{
	OutFile << "VALUE_ASSIGN\t" << ID << "\t" << LeftCorner.x << "\t" << LeftCorner.y
		<< "\t" << LHS << "\t" << RHS << "\n";
}

void ValueAssign::Load(ifstream& Infile)
{
	int id;
	Point p;
	Infile >> id >> p.x >> p.y >> LHS >> RHS;
	SetID(id);
	SetPosition(p);
	UpdateStatementText();
}

bool ValueAssign::ValidateVariables(set<string>& declaredVars, string& errMsg) const
{
	if (declaredVars.find(LHS) == declaredVars.end())
	{
		errMsg = "Validation Error: Variable '" + LHS + "' used before declaration.";
		return false;
	}
	return true;
}

Statement* ValueAssign::Simulate(map<string, double>& vars, Input* pIn, Output* pOut,
	vector<string>& outputs, string& errMsg) const
{
	vars[LHS] = RHS;
	return pOutConn ? pOutConn->getDstStat() : NULL;
}

void ValueAssign::GenerateCode(ofstream& OutFile, int indentLevel) const
{
	WriteIndent(OutFile, indentLevel);
	OutFile << LHS << " = " << RHS << ";\n";
}

void ValueAssign::UpdateStatementText()
{
	ostringstream T;
	T << LHS << " = " << RHS;
	Text = T.str();
}
