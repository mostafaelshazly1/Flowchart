#ifndef APPLICATION_MANAGER_H
#define APPLICATION_MANAGER_H

#include "DEFS.h"
#include "Statements\Statement.h"
#include "Connector.h"
#include <fstream>
#include <string>

using namespace std;

class Input;
class Output;

// Maestro class that manages the flowchart statements, connectors, clipboard,
// user actions, and GUI interface updates.
class ApplicationManager
{
	enum { MaxCount = 200 }; // Maximum number of statements or connectors in a flowchart

private:
	int StatCount;                  // Actual number of statements
	int ConnCount;                  // Actual number of connectors
	Statement* StatList[MaxCount];  // List of all statements (polymorphic array)
	Connector* ConnList[MaxCount];  // List of all connectors

	Statement* pSelectedStat;       // Pointer to the currently selected statement
	Connector* pSelectedConn;       // Pointer to the currently selected connector
	Statement* pClipboard;          // Pointer to the last copied/cut statement

	Input* pIn;                     // Pointer to the Input class
	Output* pOut;                   // Pointer to the Output class

public:
	ApplicationManager();
	~ApplicationManager();

	// == Actions Related Functions ==
	ActionType GetUserAction() const; // Reads the user action from Input
	void ExecuteAction(ActionType);   // Creates and executes the corresponding Action

	// == Statements & Connectors Management Functions ==
	void AddStatement(Statement* pStat);
	Statement* GetStatement(Point P) const;
	Statement* GetStatementByID(int id) const;
	Statement* GetStartStatement() const;
	void DeleteStatement(Statement* pStat);

	void AddConn(Connector* pConn);
	Connector* GetConnector(Point P) const;
	void DeleteConnector(Connector* pConn);

	void ClearAll();
	void SaveAll(ofstream& OutFile) const;
	bool ValidateFlowchart(string& errMsg) const;

	// == Selection & Clipboard Functions ==
	Statement* GetSelectedStatement() const;
	Connector* GetSelectedConnector() const;
	void SetSelectedStatement(Statement* pStat);
	void SetSelectedConnector(Connector* pConn);
	Statement* GetClipboard() const;
	void SetClipboard(Statement* pStat);

	// == Interface Management Functions ==
	Input* GetInput() const;
	Output* GetOutput() const;
	void UpdateInterface() const;
};

#endif
