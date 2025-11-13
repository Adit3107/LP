#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <string>
#include <vector>
using namespace std;

map<int, pair<string, int>> SYMTAB; // Index -> (Symbol, Address)
map<int, pair<string, int>> LITTAB; // Index -> (Literal, Address)

void loadSymbolTable() {
    ifstream sym("SYMTAB.txt");
    if (!sym) {
        cerr << "ERROR: Could not open SYMTAB.txt\n";
        return;
    }

    string line;
    getline(sym, line); // Skip header

    while (getline(sym, line)) {
        cout << "SYMTAB line: " << line << "\n";  // Debug
        istringstream iss(line);
        int index, addr;
        string symb;
        iss >> index >> symb >> addr;
        SYMTAB[index] = {symb, addr};
    }

    sym.close();
}

void loadLiteralTable() {
    ifstream lit("LITTAB.txt");
    if (!lit) {
        cerr << "ERROR: Could not open LITTAB.txt\n";
        return;
    }

    string line;
    getline(lit, line); // Skip header

    while (getline(lit, line)) {
        cout << "LITTAB line: " << line << "\n";  
        istringstream iss(line);
        int index, addr;
        string litval;
        iss >> index >> litval >> addr;

        if (litval.front() == '=')
            litval = litval.substr(2, litval.length() - 3);

        LITTAB[index] = {litval, addr};
    }

    lit.close();
}

void pass2() {
    ifstream ic("IC.txt");
    if (!ic) {
        cerr << "ERROR: Could not open IC.txt\n";
        return;
    }

    ofstream mc("MachineCode.txt");
    if (!mc) {
        cerr << "ERROR: Could not create MachineCode.txt\n";
        return;
    }

    cout << "Starting Pass-II...\n";

    string line;
    while (getline(ic, line)) {
        cout << "IC line: " << line << "\n"; // Debug

        istringstream iss(line);
        string token;
        vector<string> tokens;

        while (iss >> token) tokens.push_back(token);

        if (tokens.empty()) continue;

        // Skip AD lines
        if (tokens[0].find("(AD") != string::npos || (tokens.size() > 1 && tokens[1].find("(AD") != string::npos))
            continue;

        string lc = tokens[0];
        string instType = tokens[1];

        if (instType.find("(IS") != string::npos) {
            string opcode = instType.substr(4, 2); // e.g., (IS,04)

            string reg = "0", mem = "000";

            if (tokens.size() >= 3) {
                string regField = tokens[2];
                if (regField.length() >= 3 && regField[0] == '(') {
                    reg = regField.substr(1, 1);
                }
            }

            if (tokens.size() >= 4) {
                string opField = tokens[3];
                if (opField.find("(S,") != string::npos) {
                    int idx = stoi(opField.substr(3, opField.size() - 4));
                    mem = to_string(SYMTAB[idx].second);
                } else if (opField.find("(L,") != string::npos) {
                    int idx = stoi(opField.substr(3, opField.size() - 4));
                    mem = to_string(LITTAB[idx].second);
                }
            }

            mc << lc << " " << opcode << " " << reg << " " << mem << "\n";

        } else if (instType.find("(DL,01") != string::npos) {
            // DC instruction
            string val = tokens[2]; // (C,5)
            string constVal = val.substr(3, val.size() - 4);
            mc << lc << " 00 0 " << constVal << "\n";
        } else if (instType.find("(DL,02") != string::npos) {
            // DS instruction - reserve space
            mc << lc << " 00 0 0\n";
        }
    }

    mc.close();
    ic.close();

    cout << "Pass-II completed. Check 'MachineCode.txt'.\n";
}

int main() {
    loadSymbolTable();
    loadLiteralTable();
    pass2();
    return 0;
}
