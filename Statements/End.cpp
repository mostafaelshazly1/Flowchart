#include "End.h"

using namespace std;

End::End(Point Lcorner)
{
	UpdateStatementText();
	SetPosition(Lcorner);
}

void End::SetPosition(Point Lcorner)
{
	LeftCorner = Lcorner;
	Inlet.x = LeftCorner.x + UI.ASSGN_WDTH / 2;
	Inlet.y = LeftCorner.y;
}

void End::Draw(Output* pOut) const
{
	pOut->DrawEnd(LeftCorner, UI.ASSGN_WDTH, UI.ASSGN_HI, Selected);
}

bool End::InSide(Point p) const
{
	return (p.x >= LeftCorner.x && p.x <= LeftCorner.x + UI.ASSGN_WDTH &&
		p.y >= LeftCorner.y && p.y <= LeftCorner.y + UI.ASSGN_HI);
}

Point End::GetOutlet(int branch) const
{
	return Point(-1, -1); // End statement has no outlet
}

Point End::GetInlet() const
{
	return Inlet;
}

void End::SetOutConnector(Connector* pConn, int branch)
{
	// End statement cannot have outgoing connectors
}

Connector* End::GetOutConnector(int branch) const
{
	return NULL;
}

void End::RemoveOutConnector(Connector* pConn)
{
}

bool End::CanAddOutConnector(int branch) const
{
	return false;
}

bool End::HasValidOutConnectors() const
{
	return true; // End statement validly has 0 outgoing connectors
}

void End::Edit(Input* pIn, Output* pOut)
{
	pOut->PrintMessage("End statement has no editable parameters.");
}

Statement* End::Clone() const
{
	return new End(LeftCorner);
}

void End::Save(ofstream& OutFile) const
{
	OutFile << "END\t" << ID << "\t" << LeftCorner.x << "\t" << LeftCorner.y << "\n";
}

void End::Load(ifstream& Infile)
{
	int id;
	Point p;
	Infile >> id >> p.x >> p.y;
	SetID(id);
	SetPosition(p);
	UpdateStatementText();
}

bool End::ValidateVariables(set<string>& declaredVars, string& errMsg) const
{
	return true;
}

Statement* End::Simulate(map<string, double>& vars, Input* pIn, Output* pOut,
	vector<string>& outputs, string& errMsg) const
{
	return NULL; // Terminates simulation
}

void End::GenerateCode(ofstream& OutFile, int indentLevel) const
{
	WriteIndent(OutFile, indentLevel);
	OutFile << "return 0;\n";
	OutFile << "}\n";
}

void End::UpdateStatementText()
{
	Text = "End";
}
