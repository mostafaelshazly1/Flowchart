#include "VarAssign.h"
#include <sstream>

using namespace std;

VarAssign::VarAssign(Point Lcorner, string LeftHS, string RightHS)
{
	LHS = LeftHS;
	RHS = RightHS;
	pOutConn = NULL;
	SetPosition(Lcorner);
	UpdateStatementText();
}

void VarAssign::setLHS(const string& L)
{
	LHS = L;
	UpdateStatementText();
}

void VarAssign::setRHS(const string& R)
{
	RHS = R;
	UpdateStatementText();
}

void VarAssign::SetPosition(Point Lcorner)
{
	LeftCorner = Lcorner;
	Inlet.x = LeftCorner.x + UI.ASSGN_WDTH / 2;
	Inlet.y = LeftCorner.y;
	Outlet.x = Inlet.x;
	Outlet.y = LeftCorner.y + UI.ASSGN_HI;
}

void VarAssign::Draw(Output* pOut) const
{
	pOut->DrawVarAssignStat(LeftCorner, UI.ASSGN_WDTH, UI.ASSGN_HI, Text, Selected);
}

bool VarAssign::InSide(Point p) const
{
	return (p.x >= LeftCorner.x && p.x <= LeftCorner.x + UI.ASSGN_WDTH &&
		p.y >= LeftCorner.y && p.y <= LeftCorner.y + UI.ASSGN_HI);
}

Point VarAssign::GetOutlet(int branch) const
{
	return Outlet;
}

Point VarAssign::GetInlet() const
{
	return Inlet;
}

void VarAssign::SetOutConnector(Connector* pConn, int branch)
{
	pOutConn = pConn;
}

Connector* VarAssign::GetOutConnector(int branch) const
{
	return pOutConn;
}

void VarAssign::RemoveOutConnector(Connector* pConn)
{
	if (pOutConn == pConn)
		pOutConn = NULL;
}

bool VarAssign::CanAddOutConnector(int branch) const
{
	return (pOutConn == NULL);
}

bool VarAssign::HasValidOutConnectors() const
{
	return (pOutConn != NULL);
}

void VarAssign::Edit(Input* pIn, Output* pOut)
{
	pOut->PrintMessage("Edit Variable Assignment - Enter new LHS variable:");
	LHS = pIn->GetVariable(pOut);
	pOut->PrintMessage("Edit Variable Assignment - Enter new RHS variable:");
	RHS = pIn->GetVariable(pOut);
	UpdateStatementText();
	pOut->PrintMessage("Variable Assignment statement updated.");
}

Statement* VarAssign::Clone() const
{
	return new VarAssign(LeftCorner, LHS, RHS);
}

void VarAssign::Save(ofstream& OutFile) const
{
	OutFile << "VAR_ASSIGN\t" << ID << "\t" << LeftCorner.x << "\t" << LeftCorner.y
		<< "\t" << LHS << "\t" << RHS << "\n";
}

void VarAssign::Load(ifstream& Infile)
{
	int id;
	Point p;
	Infile >> id >> p.x >> p.y >> LHS >> RHS;
	SetID(id);
	SetPosition(p);
	UpdateStatementText();
}

bool VarAssign::ValidateVariables(set<string>& declaredVars, string& errMsg) const
{
	if (declaredVars.find(LHS) == declaredVars.end())
	{
		errMsg = "Validation Error: Variable '" + LHS + "' used before declaration.";
		return false;
	}
	if (declaredVars.find(RHS) == declaredVars.end())
	{
		errMsg = "Validation Error: Variable '" + RHS + "' used before declaration.";
		return false;
	}
	return true;
}

Statement* VarAssign::Simulate(map<string, double>& vars, Input* pIn, Output* pOut,
	vector<string>& outputs, string& errMsg) const
{
	vars[LHS] = vars[RHS];
	return pOutConn ? pOutConn->getDstStat() : NULL;
}

void VarAssign::GenerateCode(ofstream& OutFile, int indentLevel) const
{
	WriteIndent(OutFile, indentLevel);
	OutFile << LHS << " = " << RHS << ";\n";
}

void VarAssign::UpdateStatementText()
{
	ostringstream T;
	T << LHS << " = " << RHS;
	Text = T.str();
}
