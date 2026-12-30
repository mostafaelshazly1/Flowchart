#include "Start.h"
#include <sstream>

using namespace std;

Start::Start(Point Lcorner)
{
	UpdateStatementText();
	pOutConn = NULL;
	SetPosition(Lcorner);
}

void Start::SetPosition(Point Lcorner)
{
	LeftCorner = Lcorner;
	Outlet.x = LeftCorner.x + UI.ASSGN_WDTH / 2;
	Outlet.y = LeftCorner.y + UI.ASSGN_HI;
}

void Start::Draw(Output* pOut) const
{
	pOut->DrawStart(LeftCorner, UI.ASSGN_WDTH, UI.ASSGN_HI, Selected);
}

bool Start::InSide(Point p) const
{
	return (p.x >= LeftCorner.x && p.x <= LeftCorner.x + UI.ASSGN_WDTH &&
		p.y >= LeftCorner.y && p.y <= LeftCorner.y + UI.ASSGN_HI);
}

Point Start::GetOutlet(int branch) const
{
	return Outlet;
}

Point Start::GetInlet() const
{
	return Point(-1, -1); // Start statement has no inlet
}

void Start::SetOutConnector(Connector* pConn, int branch)
{
	pOutConn = pConn;
}

Connector* Start::GetOutConnector(int branch) const
{
	return pOutConn;
}

void Start::RemoveOutConnector(Connector* pConn)
{
	if (pOutConn == pConn)
		pOutConn = NULL;
}

bool Start::CanAddOutConnector(int branch) const
{
	return (pOutConn == NULL);
}

bool Start::HasValidOutConnectors() const
{
	return (pOutConn != NULL);
}

void Start::Edit(Input* pIn, Output* pOut)
{
	pOut->PrintMessage("Start statement has no editable parameters.");
}

Statement* Start::Clone() const
{
	return new Start(LeftCorner);
}

void Start::Save(ofstream& OutFile) const
{
	OutFile << "STRT\t" << ID << "\t" << LeftCorner.x << "\t" << LeftCorner.y << "\n";
}

void Start::Load(ifstream& Infile)
{
	int id;
	Point p;
	Infile >> id >> p.x >> p.y;
	SetID(id);
	SetPosition(p);
	UpdateStatementText();
}

bool Start::ValidateVariables(set<string>& declaredVars, string& errMsg) const
{
	return true;
}

Statement* Start::Simulate(map<string, double>& vars, Input* pIn, Output* pOut,
	vector<string>& outputs, string& errMsg) const
{
	return pOutConn ? pOutConn->getDstStat() : NULL;
}

void Start::GenerateCode(ofstream& OutFile, int indentLevel) const
{
	OutFile << "#include <iostream>\n";
	OutFile << "using namespace std;\n\n";
	OutFile << "int main()\n";
	OutFile << "{\n";
}

void Start::UpdateStatementText()
{
	Text = "Start";
}
