#include <iostream>
#include <string>
#include <cctype>
using namespace std;

bool isLetter(char ch) {
    return (isalpha(ch) || ch == '_');
}

bool isDigit(char ch) {
    return (ch >= '0' && ch <= '9');
}

void recognizeIdentifier(const string& input) {
    int state = 0;
    string lexeme = "";
    size_t i = 0;

    while (state != 2) {
        if (i == input.length()) {
            state = 2;
            break;
        }

        char ch = input[i];

        switch (state) {
            case 0:
                if (isLetter(ch)) {
                    state = 1;
                    lexeme += ch;
                    ++i;
                } else {
                    state = 2;
                }
                break;

            case 1:
                if (isLetter(ch) || isDigit(ch)) {
                    lexeme += ch;
                    ++i;
                } else {
                    state = 2;
                }
                break;
        }
    }

    if (!lexeme.empty()) {
        cout << "<ID, " << lexeme << " >" << endl;
    } 
    else {
        cout << "<Lexical Error>" << endl;
    }
}

int main() {
    while(true) {
        string input;
        cout << "Enter a token: ";
        cin >> input;
        recognizeIdentifier(input);
    }
    return 0;
}
