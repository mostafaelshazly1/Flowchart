#ifndef CONNECTOR_H
#define CONNECTOR_H

#include "GUI\UI_Info.h"
#include "GUI\Output.h"
#include <fstream>

using namespace std;

class Statement;

// Represents a directed arrow connecting a source statement to a destination statement.
// No free connectors are allowed: every connector must have valid SrcStat and DstStat.
class Connector
{
private:
	Statement* SrcStat; // Source statement of the connector
	Statement* DstStat; // Destination statement of the connector
	Point Start;        // Start point (outlet of source statement)
	Point End;          // End point (inlet of destination statement)
	int OutletBranch;   // 0 for normal statements, 1 for Condition YES branch, 2 for NO branch
	bool Selected;      // True if the connector is currently selected

public:
	Connector(Statement* Src, Statement* Dst, int branch = 0);

	void setSrcStat(Statement* Src);
	Statement* getSrcStat() const;
	void setDstStat(Statement* Dst);
	Statement* getDstStat() const;

	void setStartPoint(Point P);
	Point getStartPoint() const;
	void setEndPoint(Point P);
	Point getEndPoint() const;

	void setOutletBranch(int branch);
	int getOutletBranch() const;

	void setSelected(bool s);
	bool isSelected() const;

	void Draw(Output* pOut) const;
	bool InSide(Point P) const;
	void Save(ofstream& OutFile) const;
};

#endif
