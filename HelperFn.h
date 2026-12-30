#pragma once

// Helper functions for validating double values, variable names, string literals,
// and converting operators for file serialization.

#include <string>
using namespace std;

enum OpType
{
	VALUE_OP,
	VARIABLE_OP,
	INVALID_OP
};

bool IsValue(string input);
bool IsVariable(string input);
OpType ValueOrVariable(string input);
bool IsStringLiteral(string input);

// Conversion helpers for Save / Load file format
string ArithOpToStr(char op);
char StrToArithOp(const string& str);
string CompOpToStr(const string& op);
string StrToCompOp(const string& str);
