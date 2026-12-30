#include "Output.h"
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

Output::Output()
{
	// Initialize user interface parameters
	UI.width = 1200;
	UI.height = 620;
	UI.wx = 15;
	UI.wy = 15;

	UI.AppMode = DESIGN;	// Design Mode is the default mode

	UI.StatusBarHeight = 50;
	UI.ToolBarHeight = 50;
	UI.MenuItemWidth = 57;
	UI.DrawingAreaWidth = (int)(0.75 * UI.width);

	UI.DrawColor = BLUE;
	UI.HighlightColor = RED;
	UI.MsgColor = BLUE;

	UI.ASSGN_WDTH = 150;
	UI.ASSGN_HI = 50;

	// Create the output window
	pWind = CreateWind(UI.width, UI.height, UI.wx, UI.wy);
	pWind->ChangeTitle("Programming Techniques Project - Flowchart Designer & Simulator");

	pWind->SetPen(RED, 3);

	CreateDesignToolBar();
	CreateStatusBar();
	ClearDrawArea();
	ClearOutputBar();
}

Input* Output::CreateInput()
{
	Input* pIn = new Input(pWind);
	return pIn;
}

//======================================================================================//
//								Interface Functions										//
//======================================================================================//

window* Output::CreateWind(int wd, int h, int x, int y)
{
	return new window(wd, h, x, y);
}

void Output::CreateStatusBar()
{
	pWind->DrawLine(0, UI.height - UI.StatusBarHeight, UI.width, UI.height - UI.StatusBarHeight);
}

void Output::CreateDesignToolBar()
{
	UI.AppMode = DESIGN;
	ClearDesignAndSimToolBar();

	string MenuItemImages[DSN_ITM_CNT];
	MenuItemImages[ITM_START]        = "images\\Start.jpg";
	MenuItemImages[ITM_END]          = "images\\End.jpg";
	MenuItemImages[ITM_DECLARE]      = "images\\Declare.jpg";
	MenuItemImages[ITM_VALUE_ASSIGN] = "images\\Assign.jpg";
	MenuItemImages[ITM_VAR_ASSIGN]   = "images\\VarAssign.jpg";
	MenuItemImages[ITM_OP_ASSIGN]    = "images\\OpAssign.jpg";
	MenuItemImages[ITM_COND]         = "images\\Condition.jpg";
	MenuItemImages[ITM_READ]         = "images\\Read.jpg";
	MenuItemImages[ITM_WRITE]        = "images\\Write.jpg";
	MenuItemImages[ITM_CONNECT]      = "images\\Connect.jpg";
	MenuItemImages[ITM_SELECT]       = "images\\Select.jpg";
	MenuItemImages[ITM_EDIT]         = "images\\Edit.jpg";
	MenuItemImages[ITM_DELETE]       = "images\\Delete.jpg";
	MenuItemImages[ITM_COPY]         = "images\\Copy.jpg";
	MenuItemImages[ITM_CUT]          = "images\\Cut.jpg";
	MenuItemImages[ITM_PASTE]        = "images\\Paste.jpg";
	MenuItemImages[ITM_SAVE]         = "images\\Save.jpg";
	MenuItemImages[ITM_LOAD]         = "images\\Load.jpg";
	MenuItemImages[ITM_SIM_MODE]     = "images\\SimMode.jpg";
	MenuItemImages[ITM_EXIT]         = "images\\Exit.jpg";

	// Draw menu items one image at a time
	for (int i = 0; i < DSN_ITM_CNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);

	// Draw a separator line under the toolbar
	pWind->SetPen(BLUE, 2);
	pWind->DrawLine(0, UI.ToolBarHeight, UI.width, UI.ToolBarHeight);
}

void Output::CreateSimulationToolBar()
{
	UI.AppMode = SIMULATION;
	ClearDesignAndSimToolBar();

	string MenuItemImages[SIM_ITM_CNT];
	MenuItemImages[ITM_VALIDATE] = "images\\Validate.jpg";
	MenuItemImages[ITM_RUN]      = "images\\Run.jpg";
	MenuItemImages[ITM_DEBUG]    = "images\\Debug.jpg";
	MenuItemImages[ITM_GEN_CODE] = "images\\GenerateCode.jpg";
	MenuItemImages[ITM_DSN_MODE] = "images\\DesignMode.jpg";
	MenuItemImages[ITM_EXIT2]    = "images\\Exit.jpg";

	// Draw menu items one image at a time
	for (int i = 0; i < SIM_ITM_CNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);

	// Draw a separator line under the toolbar
	pWind->SetPen(BLUE, 2);
	pWind->DrawLine(0, UI.ToolBarHeight, UI.width, UI.ToolBarHeight);
}

void Output::ClearStatusBar()
{
	// Clear Status bar by drawing a filled white rectangle
	pWind->SetPen(BLUE, 2);
	pWind->SetBrush(WHITE);
	pWind->DrawRectangle(0, UI.height - UI.StatusBarHeight, UI.width, UI.height);
}

void Output::ClearDrawArea()
{
	pWind->SetPen(BLUE, 2);
	pWind->SetBrush(WHITE);
	pWind->DrawRectangle(0, UI.ToolBarHeight, UI.DrawingAreaWidth, UI.height - UI.StatusBarHeight);
}

void Output::ClearOutputBar()
{
	// Create output bar by drawing a filled light-blue rectangle
	pWind->SetPen(BLUE, 2);
	pWind->SetBrush(LIGHTBLUE);
	pWind->DrawRectangle(UI.DrawingAreaWidth, UI.ToolBarHeight, UI.width, UI.height - UI.StatusBarHeight);
}

void Output::PrintMessage(string msg)
{
	ClearStatusBar();

	pWind->SetPen(UI.MsgColor, 50);
	pWind->SetFont(20, BOLD, BY_NAME, "Arial");
	pWind->DrawString(10, UI.height - (int)(UI.StatusBarHeight / 1.5), msg);
}

void Output::DrawString(const int iX, const int iY, const string Text)
{
	pWind->SetPen(BLACK, 2);
	pWind->SetFont(16, BOLD, BY_NAME, "Arial");
	pWind->DrawString(iX, iY, Text);
}

void Output::DrawOutputLine(int lineIndex, const string& text)
{
	int startX = UI.DrawingAreaWidth + 12;
	int startY = UI.ToolBarHeight + 15 + lineIndex * 22;
	if (startY < UI.height - UI.StatusBarHeight - 18)
	{
		pWind->SetPen(BLACK, 2);
		pWind->SetFont(16, BOLD, BY_NAME, "Arial");
		pWind->DrawString(startX, startY, text);
	}
}

void Output::ClearDesignAndSimToolBar()
{
	// Clear toolbar area by drawing a filled white rectangle
	pWind->SetPen(WHITE, 1);
	pWind->SetBrush(WHITE);
	pWind->DrawRectangle(0, 0, UI.width, UI.ToolBarHeight);
}

void Output::DrawCenteredText(int centerX, int centerY, int maxWidth, const string& text, int defaultFontSize)
{
	int fontSize = defaultFontSize;
	int textW = 0, textH = 0;

	pWind->SetPen(BLACK, 2);
	while (fontSize >= 10)
	{
		pWind->SetFont(fontSize, BOLD, BY_NAME, "Arial");
		pWind->GetStringSize(textW, textH, text);
		if (textW <= maxWidth)
			break;
		fontSize--;
	}

	int drawX = centerX - textW / 2;
	int drawY = centerY - textH / 2;
	pWind->DrawString(drawX, drawY, text);
}

//======================================================================================//
//								Statements Drawing Functions							//
//======================================================================================//

void Output::DrawAssign(Point Left, int width, int height, string Text, bool Selected)
{
	if (Selected)
		pWind->SetPen(UI.HighlightColor, 3);
	else
		pWind->SetPen(UI.DrawColor, 3);

	pWind->SetBrush(WHITE);
	pWind->DrawRectangle(Left.x, Left.y, Left.x + width, Left.y + height);

	DrawCenteredText(Left.x + width / 2, Left.y + height / 2, width - 14, Text, 16);
}

void Output::DrawDeclareStat(Point Left, int width, int height, string Text, bool Selected)
{
	if (Selected)
		pWind->SetPen(UI.HighlightColor, 3);
	else
		pWind->SetPen(UI.DrawColor, 3);

	pWind->SetBrush(WHITE);
	pWind->DrawRectangle(Left.x, Left.y, Left.x + width, Left.y + height);

	DrawCenteredText(Left.x + width / 2, Left.y + height / 2, width - 14, Text, 16);
}

void Output::DrawConditionalStat(Point Left, int width, int height, string Text, bool Selected)
{
	if (Selected)
		pWind->SetPen(UI.HighlightColor, 3);
	else
		pWind->SetPen(UI.DrawColor, 3);

	// Draw diamond shape
	int x[] = { Left.x + (width / 2), Left.x + width, Left.x + (width / 2), Left.x };
	int y[] = { Left.y, Left.y + (height / 2), Left.y + height, Left.y + (height / 2) };
	pWind->SetBrush(WHITE);
	pWind->DrawPolygon(x, y, 4);

	// Center condition text within the inner width of the diamond
	DrawCenteredText(Left.x + width / 2, Left.y + height / 2, (width * 62) / 100, Text, 15);

	// Draw branch indicators: Y (YES) on right vertex, N (NO) on left vertex
	pWind->SetPen(DARKGREEN, 2);
	pWind->SetFont(14, BOLD, BY_NAME, "Arial");
	pWind->DrawString(Left.x + width + 4, Left.y + height / 2 - 16, "Y");
	pWind->SetPen(RED, 2);
	pWind->DrawString(Left.x - 14, Left.y + height / 2 - 16, "N");
}

void Output::DrawStart(Point Left, int width, int height, bool Selected)
{
	if (Selected)
		pWind->SetPen(UI.HighlightColor, 3);
	else
		pWind->SetPen(UI.DrawColor, 3);

	pWind->SetBrush(WHITE);
	pWind->DrawEllipse(Left.x, Left.y, Left.x + width, Left.y + height);

	DrawCenteredText(Left.x + width / 2, Left.y + height / 2, width - 30, "Start", 16);
}

void Output::DrawEnd(Point Left, int width, int height, bool Selected)
{
	if (Selected)
		pWind->SetPen(UI.HighlightColor, 3);
	else
		pWind->SetPen(UI.DrawColor, 3);

	pWind->SetBrush(WHITE);
	pWind->DrawEllipse(Left.x, Left.y, Left.x + width, Left.y + height);

	DrawCenteredText(Left.x + width / 2, Left.y + height / 2, width - 30, "End", 16);
}

void Output::DrawReadStat(Point Left, int width, int height, string Text, bool Selected)
{
	if (Selected)
		pWind->SetPen(UI.HighlightColor, 3);
	else
		pWind->SetPen(UI.DrawColor, 3);

	// Draw parallelogram shape
	int x[] = { Left.x, Left.x + width, Left.x + (3 * width) / 4, Left.x - width / 4 };
	int y[] = { Left.y, Left.y, Left.y + height, Left.y + height };
	pWind->SetBrush(WHITE);
	pWind->DrawPolygon(x, y, 4);

	// Horizontal center of this parallelogram at y = Left.y + height/2 is Left.x + 3*width/8
	DrawCenteredText(Left.x + (3 * width) / 8, Left.y + height / 2, width - 16, Text, 15);
}

void Output::DrawWriteStat(Point Left, int width, int height, string Text, bool Selected)
{
	if (Selected)
		pWind->SetPen(UI.HighlightColor, 3);
	else
		pWind->SetPen(UI.DrawColor, 3);

	// Draw parallelogram shape
	int x[] = { Left.x, Left.x + width, Left.x + (3 * width) / 4, Left.x - width / 4 };
	int y[] = { Left.y, Left.y, Left.y + height, Left.y + height };
	pWind->SetBrush(WHITE);
	pWind->DrawPolygon(x, y, 4);

	DrawCenteredText(Left.x + (3 * width) / 8, Left.y + height / 2, width - 16, Text, 15);
}

void Output::DrawOperatorAssignStat(Point Left, int width, int height, string Text, bool Selected)
{
	if (Selected)
		pWind->SetPen(UI.HighlightColor, 3);
	else
		pWind->SetPen(UI.DrawColor, 3);

	pWind->SetBrush(WHITE);
	pWind->DrawRectangle(Left.x, Left.y, Left.x + width, Left.y + height);

	DrawCenteredText(Left.x + width / 2, Left.y + height / 2, width - 14, Text, 15);
}

void Output::DrawVarAssignStat(Point Left, int width, int height, string Text, bool Selected)
{
	if (Selected)
		pWind->SetPen(UI.HighlightColor, 3);
	else
		pWind->SetPen(UI.DrawColor, 3);

	pWind->SetBrush(WHITE);
	pWind->DrawRectangle(Left.x, Left.y, Left.x + width, Left.y + height);

	DrawCenteredText(Left.x + width / 2, Left.y + height / 2, width - 14, Text, 16);
}

void Output::DrawConnector(Point Start, Point End, bool Selected, int branch)
{
	if (Selected)
	{
		pWind->SetPen(UI.HighlightColor, 3);
		pWind->SetBrush(UI.HighlightColor);
	}
	else
	{
		pWind->SetPen(UI.DrawColor, 3);
		pWind->SetBrush(UI.DrawColor);
	}

	const int stub = 20;
	const int sideOffset = 30;
	const int halfW = UI.ASSGN_WDTH / 2 + 25;
	const int minX = 10;
	const int maxX = UI.DrawingAreaWidth - 10;
	const int minY = UI.ToolBarHeight + 10;

	vector<Point> pts;
	pts.push_back(Start);

	if (branch == 1) // Right vertex of Condition diamond (YES branch) - must exit right
	{
		if (End.x >= Start.x + 10 && End.y >= Start.y + 10)
		{
			// Destination is below and to the right: clean L-bend
			pts.push_back(Point(End.x, Start.y));
		}
		else if (End.y > Start.y + UI.ASSGN_HI / 2 + 10)
		{
			// Destination is below the diamond (centered or left): go right, down below diamond, then left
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
			// Destination is above or level with the diamond (loop back): swing right and up above End
			int rightX = min(maxX, max(Start.x + sideOffset, End.x + halfW));
			int yAbove = max(minY, End.y - stub);
			pts.push_back(Point(rightX, Start.y));
			pts.push_back(Point(rightX, yAbove));
			pts.push_back(Point(End.x, yAbove));
		}
	}
	else if (branch == 2) // Left vertex of Condition diamond (NO branch) - must exit left
	{
		if (End.x <= Start.x - 10 && End.y >= Start.y + 10)
		{
			// Destination is below and to the left: clean L-bend
			pts.push_back(Point(End.x, Start.y));
		}
		else if (End.y > Start.y + UI.ASSGN_HI / 2 + 10)
		{
			// Destination is below the diamond (centered or right): go left, down below diamond, then right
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
			// Destination is above or level with the diamond (loop back): swing left and up above End
			int leftX = max(minX, min(Start.x - sideOffset, End.x - halfW));
			int yAbove = max(minY, End.y - stub);
			pts.push_back(Point(leftX, Start.y));
			pts.push_back(Point(leftX, yAbove));
			pts.push_back(Point(End.x, yAbove));
		}
	}
	else // branch == 0: Bottom outlet of normal statements - must exit downward
	{
		if (End.y >= Start.y + 10)
		{
			// Destination is below source
			if (End.x != Start.x)
			{
				int midY = (Start.y + End.y) / 2;
				pts.push_back(Point(Start.x, midY));
				pts.push_back(Point(End.x, midY));
			}
		}
		else
		{
			// Destination is above or level with source (loop back): drop down, swing around outside, enter from top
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

	// Draw all orthogonal segments
	for (size_t i = 0; i + 1 < pts.size(); i++)
	{
		pWind->DrawLine(pts[i].x, pts[i].y, pts[i + 1].x, pts[i + 1].y);
	}

	// Draw filled arrowhead pointing downward into End (all inlets are at the top of statements)
	pWind->DrawTriangle(End.x - 5, End.y - 10, End.x + 5, End.y - 10, End.x, End.y, FILLED);
}

Output::~Output()
{
	delete pWind;
}
