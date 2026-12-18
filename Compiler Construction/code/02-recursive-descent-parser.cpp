//Grammar
/*
E  -> TE'
E' -> +TE' | null
T  -> FT'
T' -> *FT' | null
F  -> ID | NUM
*/

// Recursive Descent Parser ==> V ==> Function Calls & E ==> Checking / matching conditions

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>

using namespace std;

string current_Token();
bool match(string exptected);

void E();
void EPrime();
void T();
void TPrime();
void F();

vector <string> token;
size_t ptr = 0;

int main() {
	token = { "ID", "+", "ID", "*", "NUM" };
	//cout << current_Token()<<endl;
	//cout << match("ID");
	E();
	if (current_Token() == "$")
		cout << "Parsed Successfully\n";
	return 0;
}

string current_Token() {
	if (ptr < token.size()) {
		return token[ptr];
	}
	else
		return "$";
}

bool match(string expected) {
	if (current_Token() == expected) {
		ptr++;
		return true;
	}
	else 
	{
		cout << "Invalid Syntax\n";
		exit(1);
	}
}

// E -> TE'

void E() {
	T();
	EPrime();
}

// E' -> +TE' | null

void EPrime() {
	if (current_Token() == "+") {
		match("+");
		T();
		EPrime();
	}
}

// T -> FT'

void T() {
	F();
	TPrime();
}

// T' -> *FT' | null

void TPrime() {
	if (current_Token() == "*") {
		match("*");
		F();
		TPrime();
	}
}

//F-> ID | NUM

void F() {
	if (current_Token() == "ID")
		match("ID");
	else if (current_Token() == "NUM")
		match("NUM");
	else {
		cout << "Syntax Error\n";
		exit(1);
	}
}