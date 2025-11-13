#include <bits/stdc++.h>
using namespace std;

struct Symbol
{
    string name;
    int addr = -1;
};
struct Literal
{
    string val;
    int addr = -1;
};

vector<Symbol> SYMTAB;
vector<Literal> LITTAB;
vector<int> POOLTAB = {0};
vector<string> IC;
int LC = 0;

map<string, string> IS = {
    {"ADD", "01"}, {"SUB", "02"}, {"MULT", "03"}, {"MOVER", "04"}, {"MOVEM", "05"}, {"COMP", "06"}, {"BC", "07"}, {"DIV", "08"}, {"READ", "09"}, {"PRINT", "10"}, {"STOP", "00"}};

map<string, string> AD = {
    {"START", "01"}, {"END", "02"}, {"ORIGIN", "03"}, {"EQU", "04"}, {"LTORG", "05"}};

map<string, string> DL = {{"DS", "01"}, {"DC", "02"}};
map<string, string> REG = {{"AREG", "1"}, {"BREG", "2"}, {"CREG", "3"}, {"DREG", "4"}};
map<string, string> COND = {{"LT", "1"}, {"LE", "2"}, {"EQ", "3"}, {"GT", "4"}, {"GE", "5"}, {"NE", "6"}};

int getSym(string s)
{
    for (int i = 0; i < SYMTAB.size(); i++)
        if (SYMTAB[i].name == s)
            return i;
    SYMTAB.push_back({s, -1});
    return SYMTAB.size() - 1;
}

int getLit(string s)
{
    for (int i = 0; i < LITTAB.size(); i++)
        if (LITTAB[i].val == s)
            return i;
    LITTAB.push_back({s, -1});
    return LITTAB.size() - 1;
}

int eval(string exp)
{
    int pos;
    if ((pos = exp.find("+")) != string::npos) // find position of '+' in expression
        return SYMTAB[getSym(exp.substr(0, pos))].addr + stoi(exp.substr(pos + 1)); // evaluate left part + right part
    if ((pos = exp.find("-")) != string::npos)
        return SYMTAB[getSym(exp.substr(0, pos))].addr - stoi(exp.substr(pos + 1)); // evaluate left part - right part
    return SYMTAB[getSym(exp)].addr; // just return address of symbol
}

void assignLiterals() // Assign addresses to literals in the current pool
{
    for (int i = POOLTAB.back(); i < LITTAB.size(); i++) // for each literal in current pool
    {
        if (LITTAB[i].addr == -1) // if address not assigned yet
        {
            LITTAB[i].addr = LC; // assign current LC as address
            IC.push_back("(DL,02) (C," + LITTAB[i].val.substr(1, LITTAB[i].val.size() - 2) + ")"); // add DC entry to IC 
            LC++;
        }
    }
    POOLTAB.push_back(LITTAB.size());
}

int main()
{
    ifstream fin("input.asm");
    string line;

    while (getline(fin, line))
    {
        if (line == "")
            continue;

        vector<string> p;
        stringstream ss(line);
        string w;

        while (ss >> w)
        {
            if (w.back() == ',')
                w.pop_back();
            p.push_back(w);
        }

        // START
        if (p[0] == "START")
        {
            LC = stoi(p[1]);
            IC.push_back("(AD,01) (C," + to_string(LC) + ")");
            continue;
        }

        // END
        if (p[0] == "END")
        {
            assignLiterals();
            IC.push_back("(AD,02)");
            break;
        }

        // LTORG
        if (p[0] == "LTORG")
        {
            assignLiterals();
            IC.push_back("(AD,05)");
            continue;
        }

        // EQU
        if (p.size() == 3 && p[1] == "EQU")
        {
            SYMTAB[getSym(p[0])].addr = eval(p[2]);
            IC.push_back("(AD,04)");
            continue;
        }

        // ORIGIN
        if (p[0] == "ORIGIN")
        {
            LC = eval(p[1]);
            IC.push_back("(AD,03)");
            continue;
        }

        // DS/DC
        if (p.size() >= 2 && DL.count(p[1]))
        {
            int idx = getSym(p[0]);
            SYMTAB[idx].addr = LC;

            IC.push_back("(DL," + DL[p[1]] + ") (C," + p[2] + ")");

            if (p[1] == "DS")
                LC += stoi(p[2]);
            else
                LC++;
            continue;
        }

        // LABEL handling for IS instructions
        if (p.size() > 1 && IS.count(p[1])) // if second part is an IS instruction
        {
            int idx = getSym(p[0]);
            SYMTAB[idx].addr = LC;
            p.erase(p.begin());
        }

        // STOP
        if (p[0] == "STOP")
        {
            IC.push_back("(IS,00)");
            LC++;
            continue;
        }

        // IS Instruction format
        string ic = "(IS," + IS[p[0]] + ") "; // is this for first part of instruction? = (yes or no)

        // Register case
        if (p.size() > 1 && REG.count(p[1]))
        {
            ic += "(RG," + REG[p[1]] + ") ";
            if (p.size() > 2)
            {
                if (p[2][0] == '=')
                    ic += "(L," + to_string(getLit(p[2])) + ")";
                else
                    ic += "(S," + to_string(getSym(p[2])) + ")";
            }
        }
        // BC condition
        else if (p[0] == "BC" && p.size() > 1 && COND.count(p[1]))
        {
            ic += "(CC," + COND[p[1]] + ") ";
            if (p.size() > 2)
                ic += "(S," + to_string(getSym(p[2])) + ")";
        }
        IC.push_back(ic);
        LC++;
    }

    ofstream st("symtab.txt"), lt("littab.txt"), pt("pooltab.txt"), inter("intermediate.txt");

    for (int i = 0; i < SYMTAB.size(); i++)
        st << i << " " << SYMTAB[i].name << " " << SYMTAB[i].addr << "\n";

    for (int i = 0; i < LITTAB.size(); i++)
        lt << i << " " << LITTAB[i].val << " " << LITTAB[i].addr << "\n";

    for (int x : POOLTAB)
        pt << x << "\n";

    for (string s : IC)
        inter << s << "\n";

    cout << "\n✅ PASS-1 COMPLETE — Output Files Generated.\n";
}
