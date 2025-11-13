#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <iomanip>
using namespace std;

struct Symbol {
int index;
int address;
};

struct Literal {
int index;
int address;
string value;
};

map<string, string> OPTAB = {
{"STOP", "00"}, {"ADD", "01"}, {"SUB", "02"}, {"MULT", "03"},
{"MOVER", "04"}, {"MOVEM", "05"}, {"COMP", "06"}, {"BC", "07"},
{"DIV", "08"}, {"READ", "09"}, {"PRINT", "10"}
};

map<string, string> ADTAB = {
{"START", "01"}, {"END", "02"}, {"ORIGIN", "03"}, {"EQU", "04"}, {"LTORG", "05"}
};

map<string, string> DLTAB = {
{"DC", "01"}, {"DS", "02"}
};

map<string, string> REG = {
{"AREG", "1"}, {"BREG", "2"}, {"CREG", "3"}, {"DREG", "4"}
};

map<string, string> COND = {
{"LT", "1"}, {"LE", "2"}, {"EQ", "3"}, {"GT", "4"}, {"GE", "5"}, {"ANY", "6"}
};

vector<pair<string, Symbol>> SYMTAB;
vector<Literal> LITTAB;
vector<int> POOLTAB = {0};
bool ltorgUsed = false;

int LC = 0;
int symIndex = 1;
int litIndex = 1;

int searchSymbol(string sym) {
for (int i = 0; i < SYMTAB.size(); i++) {
if (SYMTAB[i].first == sym) return i;
}
SYMTAB.push_back({sym, {symIndex++, -1}});
return SYMTAB.size() - 1;
}

int addLiteral(string literal) {
for (int i = 0; i < LITTAB.size(); ++i) {
if (LITTAB[i].value == literal && LITTAB[i].address == -1)
return i;
}
LITTAB.push_back({litIndex++, -1, literal});
return LITTAB.size() - 1;
}

void processLiterals(ofstream& ic) {
for (int i = POOLTAB.back(); i < LITTAB.size(); ++i) {
if (LITTAB[i].address == -1) {
LITTAB[i].address = LC++;
ic << LITTAB[i].address << " (DL,01) (C," << LITTAB[i].value << ")\n";
}
}
if (!ltorgUsed) {
POOLTAB.push_back(LITTAB.size());
ltorgUsed = true;
}
}

int main() {
ifstream fin("input.asm");
ofstream ic("IC.txt");

string line;
while (getline(fin, line)) {
istringstream iss(line);
vector<string> tokens;
string word;
while (iss >> word) tokens.push_back(word);

string label = "", opcode, op1 = "", op2 = "";

if (OPTAB.count(tokens[0]) || ADTAB.count(tokens[0]) || DLTAB.count(tokens[0])) {
opcode = tokens[0];size_t plus = op1.find('+');
if (plus != string::npos) {
string sym = op1.substr(0, plus);
int offset = stoi(op1.substr(plus + 1));
int idx = searchSymbol(sym);
LC = SYMTAB[idx].second.address + offset;
ic << " (AD," << ADTAB[opcode] << ") (S," << idx + 1 << ")+" << offset << "\n";
}
if (tokens.size() > 1) op1 = tokens[1];
if (tokens.size() > 2) op2 = tokens[2];
} else {
label = tokens[0];
opcode = tokens[1];
if (tokens.size() > 2) op1 = tokens[2];
if (tokens.size() > 3) op2 = tokens[3];
}

if (label != "") {
int idx = searchSymbol(label);
SYMTAB[idx].second.address = LC;
}

if (ADTAB.count(opcode)) {
if (opcode == "START") {
LC = stoi(op1);
ic << " (AD," << ADTAB[opcode] << ") (C," << LC << ")\n";
} else if (opcode == "END") {
ic << " (AD," << ADTAB[opcode] << ")\n";
processLiterals(ic);
} else if (opcode == "LTORG") {
ic << " (AD," << ADTAB[opcode] << ")\n";
processLiterals(ic);
} else if (opcode == "ORIGIN") {
size_t plus = op1.find('+');
if (plus != string::npos) {
string sym = op1.substr(0, plus);
int offset = stoi(op1.substr(plus + 1));
int idx = searchSymbol(sym);
LC = SYMTAB[idx].second.address + offset;
ic << " (AD," << ADTAB[opcode] << ") (S," << idx + 1 << ")+" << offset << "\n";
}
} else if (opcode == "EQU") {
int idx = searchSymbol(label);
int idx2 = searchSymbol(op1);
SYMTAB[idx].second.address = SYMTAB[idx2].second.address;
}
} else if (DLTAB.count(opcode)) {
int val = stoi(op1.substr(op1.find("'") + 1));
int idx = searchSymbol(label);
SYMTAB[idx].second.address = LC;
ic << LC << " (DL," << DLTAB[opcode] << ") (C," << val << ")\n";
LC++;
} else if (OPTAB.count(opcode)) {
string inst = "(IS," + OPTAB[opcode] + ")";
string op1c = "", op2c = "";
if (REG.count(op1)) op1c = "(" + REG[op1] + ")";
else if (COND.count(op1)) op1c = "(" + COND[op1] + ")";
else if (op1 != "") op1c = "(S," + to_string(searchSymbol(op1) + 1) + ")";

if (op2 != "") {
if (op2[0] == '=') {
string lit = op2.substr(2, op2.length() - 3);
int lidx = addLiteral(lit);
op2c = "(L," + to_string(lidx + 1) + ")";
} else {
op2c = "(S," + to_string(searchSymbol(op2) + 1) + ")";
}
}

ic << LC << " " << inst << " " << op1c << " " << op2c << "\n";
LC++;
}
}

ofstream sym("SYMTAB.txt");
sym << "Index\tSymbol\tAddress\n";
for (auto& s : SYMTAB) {
if (s.first.find('+') == string::npos && s.first.find('-') == string::npos)
sym << s.second.index << "\t" << s.first << "\t" << s.second.address << "\n";
}

ofstream lit("LITTAB.txt");
lit << "Index\tLiteral\tAddress\n";
for (auto& l : LITTAB)
lit << l.index << "\t='" << l.value << "'\t" << l.address << "\n";

ofstream pool("POOLTAB.txt");
pool << "Pool\n";
for (auto p : POOLTAB)
pool << p + 1 << "\n";

return 0;
}