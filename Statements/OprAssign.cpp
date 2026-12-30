#include "OprAssign.h"
#include "..\HelperFn.h"
#include <sstream>

using namespace std;

OprAssign::OprAssign(Point Lcorner, string LeftHS, string RightHS1, string RightHS2, char operation)
{
	LHS = LeftHS;
	RHS1 = RightHS1;
	RHS2 = RightHS2;
	Op = operation;
	pOutConn = NULL;
	SetPosition(Lcorner);
	UpdateStatementText();
}

void OprAssign::setLHS(const string& L)
{
	LHS = L;
	UpdateStatementText();
}

void OprAssign::setRHS1(const string& R1)
{
	RHS1 = R1;
	UpdateStatementText();
}

void OprAssign::setRHS2(const string& R2)
{
	RHS2 = R2;
	UpdateStatementText();
}

void OprAssign::setOp(char operation)
{
	Op = operation;
	UpdateStatementText();
}

void OprAssign::SetPosition(Point Lcorner)
{
	LeftCorner = Lcorner;
	Inlet.x = LeftCorner.x + UI.ASSGN_WDTH / 2;
	Inlet.y = LeftCorner.y;
	Outlet.x = Inlet.x;
	Outlet.y = LeftCorner.y + UI.ASSGN_HI;
}

void OprAssign::Draw(Output* pOut) const
{
	pOut->DrawOperatorAssignStat(LeftCorner, UI.ASSGN_WDTH, UI.ASSGN_HI, Text, Selected);
}

bool OprAssign::InSide(Point p) const
{
	return (p.x >= LeftCorner.x && p.x <= LeftCorner.x + UI.ASSGN_WDTH &&
		p.y >= LeftCorner.y && p.y <= LeftCorner.y + UI.ASSGN_HI);
}

Point OprAssign::GetOutlet(int branch) const
{
	return Outlet;
}

Point OprAssign::GetInlet() const
{
	return Inlet;
}

void OprAssign::SetOutConnector(Connector* pConn, int branch)
{
	pOutConn = pConn;
}

Connector* OprAssign::GetOutConnector(int branch) const
{
	return pOutConn;
}

void OprAssign::RemoveOutConnector(Connector* pConn)
{
	if (pOutConn == pConn)
		pOutConn = NULL;
}

bool OprAssign::CanAddOutConnector(int branch) const
{
	return (pOutConn == NULL);
}

bool OprAssign::HasValidOutConnectors() const
{
	return (pOutConn != NULL);
}

void OprAssign::Edit(Input* pIn, Output* pOut)
{
	pOut->PrintMessage("Edit Operator Assignment - Enter new LHS variable:");
	LHS = pIn->GetVariable(pOut);
	pOut->PrintMessage("Edit Operator Assignment - Enter first RHS operand (variable or value):");
	RHS1 = pIn->GetValueOrVariable(pOut);
	pOut->PrintMessage("Edit Operator Assignment - Enter arithmetic operator (+, -, *, /):");
	Op = pIn->GetArithOperator(pOut);
	pOut->PrintMessage("Edit Operator Assignment - Enter second RHS operand (variable or value):");
	RHS2 = pIn->GetValueOrVariable(pOut);
	UpdateStatementText();
	pOut->PrintMessage("Operator Assignment statement updated.");
}

Statement* OprAssign::Clone() const
{
	return new OprAssign(LeftCorner, LHS, RHS1, RHS2, Op);
}

void OprAssign::Save(ofstream& OutFile) const
{
	OutFile << "OP_ASSIGN\t" << ID << "\t" << LeftCorner.x << "\t" << LeftCorner.y
		<< "\t" << LHS << "\t" << RHS1 << "\t" << ArithOpToStr(Op) << "\t" << RHS2 << "\n";
}

void OprAssign::Load(ifstream& Infile)
{
	int id;
	Point p;
	string opStr;
	Infile >> id >> p.x >> p.y >> LHS >> RHS1 >> opStr >> RHS2;
	Op = StrToArithOp(opStr);
	SetID(id);
	SetPosition(p);
	UpdateStatementText();
}

bool OprAssign::ValidateVariables(set<string>& declaredVars, string& errMsg) const
{
	if (declaredVars.find(LHS) == declaredVars.end())
	{
		errMsg = "Validation Error: Variable '" + LHS + "' used before declaration.";
		return false;
	}
	if (ValueOrVariable(RHS1) == VARIABLE_OP && declaredVars.find(RHS1) == declaredVars.end())
	{
		errMsg = "Validation Error: Variable '" + RHS1 + "' used before declaration.";
		return false;
	}
	if (ValueOrVariable(RHS2) == VARIABLE_OP && declaredVars.find(RHS2) == declaredVars.end())
	{
		errMsg = "Validation Error: Variable '" + RHS2 + "' used before declaration.";
		return false;
	}
	return true;
}

Statement* OprAssign::Simulate(map<string, double>& vars, Input* pIn, Output* pOut,
	vector<string>& outputs, string& errMsg) const
{
	double val1 = (ValueOrVariable(RHS1) == VALUE_OP) ? stod(RHS1) : vars[RHS1];
	double val2 = (ValueOrVariable(RHS2) == VALUE_OP) ? stod(RHS2) : vars[RHS2];
	double result = 0.0;

	switch (Op)
	{
	case '+': result = val1 + val2; break;
	case '-': result = val1 - val2; break;
	case '*': result = val1 * val2; break;
	case '/':
		if (val2 == 0.0)
		{
			errMsg = "Runtime Error: Division by zero in '" + Text + "'.";
			return NULL;
		}
		result = val1 / val2;
		break;
	}

	vars[LHS] = result;
	return pOutConn ? pOutConn->getDstStat() : NULL;
}

void OprAssign::GenerateCode(ofstream& OutFile, int indentLevel) const
{
	WriteIndent(OutFile, indentLevel);
	OutFile << LHS << " = " << RHS1 << " " << Op << " " << RHS2 << ";\n";
}

void OprAssign::UpdateStatementText()
{
	ostringstream T;
	T << LHS << " = " << RHS1 << " " << Op << " " << RHS2;
	Text = T.str();
}
