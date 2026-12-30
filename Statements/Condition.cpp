#include "Condition.h"
#include "..\HelperFn.h"
#include <sstream>

using namespace std;

Condition::Condition(Point Lcorner, string LeftHS, string RightHS, string compop)
{
	LHS = LeftHS;
	RHS = RightHS;
	CompOp = compop;
	pOutConn1 = NULL;
	pOutConn2 = NULL;
	SetPosition(Lcorner);
	UpdateStatementText();
}

void Condition::setLHS(const string& L)
{
	LHS = L;
	UpdateStatementText();
}

void Condition::setRHS(const string& R)
{
	RHS = R;
	UpdateStatementText();
}

void Condition::setCompOp(const string& op)
{
	CompOp = op;
	UpdateStatementText();
}

string Condition::GetConditionExpr() const
{
	return LHS + " " + CompOp + " " + RHS;
}

void Condition::SetPosition(Point Lcorner)
{
	LeftCorner = Lcorner;
	Inlet.x = LeftCorner.x + UI.ASSGN_WDTH / 2;
	Inlet.y = LeftCorner.y;

	Outlet1.x = LeftCorner.x + UI.ASSGN_WDTH;      // Right vertex (YES branch)
	Outlet1.y = LeftCorner.y + UI.ASSGN_HI / 2;
	Outlet2.x = LeftCorner.x;                      // Left vertex (NO branch)
	Outlet2.y = LeftCorner.y + UI.ASSGN_HI / 2;
}

void Condition::Draw(Output* pOut) const
{
	pOut->DrawConditionalStat(LeftCorner, UI.ASSGN_WDTH, UI.ASSGN_HI, Text, Selected);
}

bool Condition::InSide(Point p) const
{
	return (p.x >= LeftCorner.x && p.x <= LeftCorner.x + UI.ASSGN_WDTH &&
		p.y >= LeftCorner.y && p.y <= LeftCorner.y + UI.ASSGN_HI);
}

Point Condition::GetInlet() const
{
	return Inlet;
}

Point Condition::GetOutlet(int branch) const
{
	if (branch == 1)
		return Outlet1;
	if (branch == 2)
		return Outlet2;
	// Fallback if branch not specified
	return (pOutConn1 == NULL) ? Outlet1 : Outlet2;
}

void Condition::SetOutConnector(Connector* pConn, int branch)
{
	if (branch == 1)
		pOutConn1 = pConn;
	else if (branch == 2)
		pOutConn2 = pConn;
	else if (pOutConn1 == NULL)
		pOutConn1 = pConn;
	else
		pOutConn2 = pConn;
}

Connector* Condition::GetOutConnector(int branch) const
{
	if (branch == 1)
		return pOutConn1;
	if (branch == 2)
		return pOutConn2;
	return pOutConn1;
}

void Condition::RemoveOutConnector(Connector* pConn)
{
	if (pOutConn1 == pConn)
		pOutConn1 = NULL;
	if (pOutConn2 == pConn)
		pOutConn2 = NULL;
}

bool Condition::CanAddOutConnector(int branch) const
{
	if (branch == 1)
		return (pOutConn1 == NULL);
	if (branch == 2)
		return (pOutConn2 == NULL);
	return (pOutConn1 == NULL || pOutConn2 == NULL);
}

bool Condition::HasValidOutConnectors() const
{
	return (pOutConn1 != NULL && pOutConn2 != NULL);
}

void Condition::Edit(Input* pIn, Output* pOut)
{
	pOut->PrintMessage("Edit Condition - Enter new LHS variable:");
	LHS = pIn->GetVariable(pOut);
	pOut->PrintMessage("Edit Condition - Enter comparison operator (==, !=, <, <=, >, >=):");
	CompOp = pIn->GetCompOperator(pOut);
	pOut->PrintMessage("Edit Condition - Enter new RHS (variable or value):");
	RHS = pIn->GetValueOrVariable(pOut);
	UpdateStatementText();
	pOut->PrintMessage("Conditional statement updated.");
}

Statement* Condition::Clone() const
{
	return new Condition(LeftCorner, LHS, RHS, CompOp);
}

void Condition::Save(ofstream& OutFile) const
{
	OutFile << "COND\t" << ID << "\t" << LeftCorner.x << "\t" << LeftCorner.y
		<< "\t" << LHS << "\t" << CompOpToStr(CompOp) << "\t" << RHS << "\n";
}

void Condition::Load(ifstream& Infile)
{
	int id;
	Point p;
	string compStr;
	Infile >> id >> p.x >> p.y >> LHS >> compStr >> RHS;
	CompOp = StrToCompOp(compStr);
	SetID(id);
	SetPosition(p);
	UpdateStatementText();
}

bool Condition::ValidateVariables(set<string>& declaredVars, string& errMsg) const
{
	if (ValueOrVariable(LHS) == VARIABLE_OP && declaredVars.find(LHS) == declaredVars.end())
	{
		errMsg = "Validation Error: Variable '" + LHS + "' used before declaration.";
		return false;
	}
	if (ValueOrVariable(RHS) == VARIABLE_OP && declaredVars.find(RHS) == declaredVars.end())
	{
		errMsg = "Validation Error: Variable '" + RHS + "' used before declaration.";
		return false;
	}
	return true;
}

Statement* Condition::Simulate(map<string, double>& vars, Input* pIn, Output* pOut,
	vector<string>& outputs, string& errMsg) const
{
	double val1 = (ValueOrVariable(LHS) == VALUE_OP) ? stod(LHS) : vars[LHS];
	double val2 = (ValueOrVariable(RHS) == VALUE_OP) ? stod(RHS) : vars[RHS];
	bool condResult = false;

	if (CompOp == "==")      condResult = (val1 == val2);
	else if (CompOp == "!=") condResult = (val1 != val2);
	else if (CompOp == ">")  condResult = (val1 > val2);
	else if (CompOp == "<")  condResult = (val1 < val2);
	else if (CompOp == ">=") condResult = (val1 >= val2);
	else if (CompOp == "<=") condResult = (val1 <= val2);

	if (condResult)
		return pOutConn1 ? pOutConn1->getDstStat() : NULL;
	else
		return pOutConn2 ? pOutConn2->getDstStat() : NULL;
}

void Condition::GenerateCode(ofstream& OutFile, int indentLevel) const
{
	WriteIndent(OutFile, indentLevel);
	OutFile << "if (" << GetConditionExpr() << ")\n";
}

void Condition::UpdateStatementText()
{
	ostringstream T;
	T << LHS << " " << CompOp << " " << RHS;
	Text = T.str();
}
