#include "Connector.h"
#include "Statements\Statement.h"
#include <algorithm>
#include <vector>

using namespace std;

// Checks if point P lies within `tol` pixels of an axis-aligned segment (x1,y1)->(x2,y2)
static bool PointNearSegment(Point P, int x1, int y1, int x2, int y2, int tol = 6)
{
	int minX = min(x1, x2) - tol;
	int maxX = max(x1, x2) + tol;
	int minY = min(y1, y2) - tol;
	int maxY = max(y1, y2) + tol;
	return (P.x >= minX && P.x <= maxX && P.y >= minY && P.y <= maxY);
}

Connector::Connector(Statement* Src, Statement* Dst, int branch)
{
	SrcStat = Src;
	DstStat = Dst;
	OutletBranch = branch;
	Selected = false;

	Start = Src->GetOutlet(OutletBranch);
	End = Dst->GetInlet();
	Src->SetOutConnector(this, OutletBranch);
}

void Connector::setSrcStat(Statement* Src)
{
	SrcStat = Src;
}

Statement* Connector::getSrcStat() const
{
	return SrcStat;
}

void Connector::setDstStat(Statement* Dst)
{
	DstStat = Dst;
}

Statement* Connector::getDstStat() const
{
	return DstStat;
}

void Connector::setStartPoint(Point P)
{
	Start = P;
}

Point Connector::getStartPoint() const
{
	return Start;
}

void Connector::setEndPoint(Point P)
{
	End = P;
}

Point Connector::getEndPoint() const
{
	return End;
}

void Connector::setOutletBranch(int branch)
{
	OutletBranch = branch;
}

int Connector::getOutletBranch() const
{
	return OutletBranch;
}

void Connector::setSelected(bool s)
{
	Selected = s;
}

bool Connector::isSelected() const
{
	return Selected;
}

void Connector::Draw(Output* pOut) const
{
	pOut->DrawConnector(Start, End, Selected, OutletBranch);
}

bool Connector::InSide(Point P) const
{
	// Mirror the exact orthogonal waypoint geometry used in Output::DrawConnector
	const int stub = 20;
	const int sideOffset = 30;
	const int halfW = UI.ASSGN_WDTH / 2 + 25;
	const int minX = 10;
	const int maxX = UI.DrawingAreaWidth - 10;
	const int minY = UI.ToolBarHeight + 10;

	vector<Point> pts;
	pts.push_back(Start);

	if (OutletBranch == 1)
	{
		if (End.x >= Start.x + 10 && End.y >= Start.y + 10)
		{
			pts.push_back(Point(End.x, Start.y));
		}
		else if (End.y > Start.y + UI.ASSGN_HI / 2 + 10)
		{
			int rightX = min(maxX, Start.x + sideOffset);
			int clearBottomY = Start.y + UI.ASSGN_HI / 2 + 15;
			int midY = max(clearBottomY, (clearBottomY + End.y) / 2);
			if (midY > End.y - 10)
				midY = End.y - 10;
			pts.push_back(Point(rightX, Start.y));
			pts.push_back(Point(rightX, midY));
			pts.push_back(Point(End.x, midY));
		}
		else
		{
			int rightX = min(maxX, max(Start.x + sideOffset, End.x + halfW));
			int yAbove = max(minY, End.y - stub);
			pts.push_back(Point(rightX, Start.y));
			pts.push_back(Point(rightX, yAbove));
			pts.push_back(Point(End.x, yAbove));
		}
	}
	else if (OutletBranch == 2)
	{
		if (End.x <= Start.x - 10 && End.y >= Start.y + 10)
		{
			pts.push_back(Point(End.x, Start.y));
		}
		else if (End.y > Start.y + UI.ASSGN_HI / 2 + 10)
		{
			int leftX = max(minX, Start.x - sideOffset);
			int clearBottomY = Start.y + UI.ASSGN_HI / 2 + 15;
			int midY = max(clearBottomY, (clearBottomY + End.y) / 2);
			if (midY > End.y - 10)
				midY = End.y - 10;
			pts.push_back(Point(leftX, Start.y));
			pts.push_back(Point(leftX, midY));
			pts.push_back(Point(End.x, midY));
		}
		else
		{
			int leftX = max(minX, min(Start.x - sideOffset, End.x - halfW));
			int yAbove = max(minY, End.y - stub);
			pts.push_back(Point(leftX, Start.y));
			pts.push_back(Point(leftX, yAbove));
			pts.push_back(Point(End.x, yAbove));
		}
	}
	else
	{
		if (End.y >= Start.y + 10)
		{
			if (End.x != Start.x)
			{
				int midY = (Start.y + End.y) / 2;
				pts.push_back(Point(Start.x, midY));
				pts.push_back(Point(End.x, midY));
			}
		}
		else
		{
			int yDrop = min(UI.height - UI.StatusBarHeight - 10, Start.y + stub);
			int yAbove = max(minY, End.y - stub);
			int sideX;
			if (End.x >= Start.x)
				sideX = min(maxX, max(Start.x, End.x) + halfW);
			else
				sideX = max(minX, min(Start.x, End.x) - halfW);

			pts.push_back(Point(Start.x, yDrop));
			pts.push_back(Point(sideX, yDrop));
			pts.push_back(Point(sideX, yAbove));
			pts.push_back(Point(End.x, yAbove));
		}
	}

	pts.push_back(End);

	for (size_t i = 0; i + 1 < pts.size(); i++)
	{
		if (PointNearSegment(P, pts[i].x, pts[i].y, pts[i + 1].x, pts[i + 1].y))
			return true;
	}

	return false;
}

void Connector::Save(ofstream& OutFile) const
{
	OutFile << SrcStat->GetID() << "\t" << DstStat->GetID() << "\t" << OutletBranch << "\n";
}
