#include "Statement.h"

int Statement::NextID = 1;

Statement::Statement()
{
	ID = NextID++;
	Text = "";
	Selected = false;
}

Statement::~Statement()
{
}

void Statement::SetSelected(bool s)
{
	Selected = s;
}

bool Statement::IsSelected() const
{
	return Selected;
}

int Statement::GetID() const
{
	return ID;
}

void Statement::SetID(int id)
{
	ID = id;
	if (id >= NextID)
		NextID = id + 1;
}

void Statement::ResetNextID(int nextId)
{
	NextID = nextId;
}

string Statement::GetText() const
{
	return Text;
}

void Statement::WriteIndent(ofstream& OutFile, int indentLevel)
{
	for (int i = 0; i < indentLevel; i++)
		OutFile << "    ";
}
