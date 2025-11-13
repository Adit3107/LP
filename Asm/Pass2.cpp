#include <bits/stdc++.h>
using namespace std;

// ---------- Data Structures ----------
struct Symbol
{
    string name;
    int addr;
};

struct Literal
{
    string value;
    int addr;
};

int main()
{
    vector<Symbol> SYMTAB;
    vector<Literal> LITTAB;

    ifstream sym("symtab.txt");
    ifstream lit("littab.txt");
    ifstream inter("intermediate.txt");
    ofstream obj("objectcode.txt");

    if (!sym || !lit || !inter)
    {
        cout << "Error: Missing input file(s)!" << endl;
        return 0;
    }

    // ---------- Load Symbol Table ----------
    Symbol s;
    while (sym >> s.name >> s.addr)
        SYMTAB.push_back(s);

    // ---------- Load Literal Table ----------
    Literal l;
    while (lit >> l.value >> l.addr)
        LITTAB.push_back(l);

    // ---------- Process Intermediate Code ----------
    string word;
    while (inter >> word)
    {

        if (word.find("AD") != string::npos || word.find("DL") != string::npos)
        
            continue; // Skip assembler directives

        string opcode = "--", reg = "--", mem = "--";

        // Check operation type
        if (word.find("(IS,") != string::npos)
            opcode = word.substr(4, 2);

        // Remaining parts of line
        inter >> word;
        if (word.find("(RG,") != string::npos)
            reg = word.substr(4, 1);
        else if (word.find("(CC,") != string::npos)
            reg = word.substr(4, 1);
        else
            inter.seekg(-word.size(), ios::cur); // Rewind if no register

        // Third part (memory reference)
        inter >> word;
        if (word.find("(S,") != string::npos)
        {
            int idx = stoi(word.substr(3, word.size() - 4));
            mem = to_string(SYMTAB[idx - 1].addr);
        }
        else if (word.find("(L,") != string::npos)
        {
            int idx = stoi(word.substr(3, word.size() - 4));
            mem = to_string(LITTAB[idx - 1].addr);
        }
        else if (word.find("(C,") != string::npos)
        {
            mem = word.substr(3, word.size() - 4);
        }

        obj << opcode << " " << reg << " " << mem << endl;
    }

    cout << "\n✅ PASS-2 Completed Successfully!\n";
    cout << "👉 Check objectcode.txt for output.\n";
    return 0;
}
