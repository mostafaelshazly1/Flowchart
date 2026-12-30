#ifndef ADD_CONDITION_H
#define ADD_CONDITION_H

#include "Action.h"
#include "..\Statements\Condition.h"

//Add Operator Assignment Statement Action
//This class is responsible for 
// 1 - Getting Assignment stat. coordinates from the user (one of the parameters of this action)
// 2 - Getting the LHS and RHS of the statement from the user (some of the parameters of this action)
// 3 - Creating an object of Assignment class and passing it parameters
// 4 - Adding the created object to the list of statements of the application manager
class AddCondition : public Action
{
private:
	// in the data members of the actions
	// we put the parameters of the action
	// to be set in ReadActionParameters() then used in Execute()

	Point Position;	//Position where the user clicks to add the stat.
	string LHS;
	string RHS;
	string CompOp;


public:
	AddCondition(ApplicationManager* pAppManager);

	//Read Condition statements position
	virtual void ReadActionParameters();

	//Create and add a condition statement to the list of statements
	virtual void Execute();


};

#endif
