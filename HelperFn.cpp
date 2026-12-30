#include <cctype>
#include "HelperFn.h"

// Checks if the input string represents a valid double value
// (e.g. 12.5, -12.5, -23, -23., -23.0).
bool IsValue(string input)
{
	if (input.empty())
		return false;

	size_t i = 0;
	bool dotSeen = false;
	bool hasDigits = false;

	if (input[0] == '-' || input[0] == '+')
	{
		if (input.length() == 1)
			return false;
		i = 1;
	}

	for (; i < input.length(); i++)
	{
		char c = input[i];
		if (isdigit((unsigned char)c))
		{
			hasDigits = true;
			continue;
		}
		if (c == '.' && !dotSeen)
		{
			dotSeen = true;
			continue;
		}
		return false;
	}

	return hasDigits;
}

// Checks if the input string is a valid C++ variable identifier.
// Must start with an alphabetic letter or underscore, followed by
// letters, digits, or underscores only.
bool IsVariable(string input)
{
	if (input.empty())
		return false;

	char firstChar = input[0];
	if (!(isalpha((unsigned char)firstChar) || firstChar == '_'))
		return false;

	for (size_t i = 1; i < input.length(); i++)
	{
		char c = input[i];
		if (!(isalnum((unsigned char)c) || c == '_'))
			return false;
	}
	return true;
}

// Classifies an operand string as a double value, variable name, or invalid.
OpType ValueOrVariable(string input)
{
	if (IsValue(input))
		return VALUE_OP;
	else if (IsVariable(input))
		return VARIABLE_OP;
	else
		return INVALID_OP;
}

// Checks if the input string is a quoted string literal (e.g. "Enter a value").
bool IsStringLiteral(string input)
{
	return (input.length() >= 2 && input.front() == '"' && input.back() == '"');
}

// Converts an arithmetic operator character to its file format keyword.
string ArithOpToStr(char op)
{
	switch (op)
	{
	case '+': return "ADD";
	case '-': return "SUB";
	case '*': return "MUL";
	case '/': return "DIV";
	default:  return "ADD";
	}
}

// Converts a file format arithmetic keyword back to its operator character.
char StrToArithOp(const string& str)
{
	if (str == "ADD" || str == "+") return '+';
	if (str == "SUB" || str == "-") return '-';
	if (str == "MUL" || str == "*") return '*';
	if (str == "DIV" || str == "/") return '/';
	return '+';
}

// Converts a comparison operator string to its file format keyword.
string CompOpToStr(const string& op)
{
	if (op == "==") return "EQL";
	if (op == "!=") return "NEQ";
	if (op == ">")  return "GRT";
	if (op == "<")  return "SML";
	if (op == ">=") return "GRT_EQL";
	if (op == "<=") return "SML_EQL";
	return "EQL";
}

// Converts a file format comparison keyword back to its C++ operator string.
string StrToCompOp(const string& str)
{
	if (str == "EQL" || str == "==") return "==";
	if (str == "NEQ" || str == "!=") return "!=";
	if (str == "GRT" || str == ">")  return ">";
	if (str == "SML" || str == "<")  return "<";
	if (str == "GRT_EQL" || str == ">=") return ">=";
	if (str == "SML_EQL" || str == "<=") return "<=";
	return "==";
}
