#ifndef DEFS_H
#define DEFS_H

// Global constants, enumerations, and definitions used across the flowchart application.

enum MODE // Modes of operation
{
	DESIGN,
	SIMULATION
};

enum ActionType // All supported user actions
{
	ADD_START,            // Add Start statement
	ADD_END,              // Add End statement
	ADD_DECLARE_VARIABLE, // Add Declare Variable statement
	ADD_VALUE_ASSIGN,     // Add Value Assignment statement
	ADD_VAR_ASSIGN,       // Add Variable Assignment statement
	ADD_OPER_ASSIGN,      // Add Operator Assignment statement
	ADD_CONDITION,        // Add Conditional statement (for if and loop structures)
	ADD_READ,             // Add Read statement
	ADD_WRITE,            // Add Write statement

	ADD_CONNECTOR,        // Add a connector between two statements

	SELECT,               // Select or unselect a statement or connector
	EDIT_STAT,            // Edit the selected statement

	DEL,                  // Delete the selected statement or connector
	COPY,                 // Copy the selected statement to clipboard
	CUT,                  // Cut the selected statement to clipboard
	PASTE,                // Paste statement from clipboard

	SAVE,                 // Save the whole flowchart to a file
	LOAD,                 // Load a flowchart from a file

	SWITCH_DSN_MODE,      // Switch to Design mode
	SWITCH_SIM_MODE,      // Switch to Simulation mode
	VALIDATE,             // Validate the flowchart
	RUN,                  // Run the flowchart simulation
	DEBUG_CHART,          // [BONUS] Debug the flowchart step-by-step
	GENERATE_CODE,        // [BONUS] Generate equivalent C++ code file
	EXIT,                 // Exit the application

	DRAWING_AREA,         // A click on the drawing area
	OUTPUT_AREA,          // A click on the output area
	DSN_TOOL,             // A click on an empty place in the design toolbar
	SIM_TOOL,             // A click on an empty place in the simulation toolbar
	STATUS                // A click on the status bar
};

enum DesignMenuItem // Items of the Design Mode toolbar (order matches toolbar layout)
{
	ITM_START,            // Start statement
	ITM_END,              // End statement
	ITM_DECLARE,          // Variable declaration statement
	ITM_VALUE_ASSIGN,     // Value assignment statement
	ITM_VAR_ASSIGN,       // Variable assignment statement
	ITM_OP_ASSIGN,        // Operator assignment statement
	ITM_COND,             // Conditional statement
	ITM_READ,             // Read statement
	ITM_WRITE,            // Write statement

	ITM_CONNECT,          // Add connector

	ITM_SELECT,           // Select statement/connector
	ITM_EDIT,             // Edit statement
	ITM_DELETE,           // Delete statement/connector
	ITM_COPY,             // Copy statement
	ITM_CUT,              // Cut statement
	ITM_PASTE,            // Paste statement

	ITM_SAVE,             // Save flowchart
	ITM_LOAD,             // Load flowchart

	ITM_SIM_MODE,         // Switch to simulation mode
	ITM_EXIT,             // Exit application

	DSN_ITM_CNT           // Total number of design menu items (must remain last)
};

enum SimMenuItem // Items of the Simulation Mode toolbar (order matches toolbar layout)
{
	ITM_VALIDATE,         // Validate flowchart
	ITM_RUN,              // Run simulation
	ITM_DEBUG,            // [BONUS] Step-by-step debug
	ITM_GEN_CODE,         // [BONUS] Generate C++ code file
	ITM_DSN_MODE,         // Switch back to Design mode
	ITM_EXIT2,            // Exit application

	SIM_ITM_CNT           // Total number of simulation menu items (must remain last)
};

#ifndef NULL
#define NULL 0
#endif

#endif
