#include <bits/stdc++.h>
using namespace std;

// ----------- TABLE ENTRY STRUCTS -----------
struct MNTEntry {
    string name;
    int mdtIndex, kpdtIndex, pp, kp;
};

struct KPDTEntry {
    string paramName, defaultVal;
};

struct PNTEntry {
    int no;
    string paramName;
};

// ----------- TABLES -----------
vector<MNTEntry> MNT;
vector<string> MDT;
vector<KPDTEntry> KPDT;
vector<PNTEntry> PNT;
vector<string> intermediate;

// Find parameter index in PNT
int findPNTIndex(const string &arg) {
    for (auto &p : PNT)
        if (p.paramName == arg)
            return p.no;
    return -1;
}

int main() {
    ifstream in("input.asm");
    if (!in) {
        cout << "Could not open input.asm\n";
        return 0;
    }

    string line;
    bool inMacro = false;
    int mdtIndex = 1, kpdtIndex = 1, paramNo = 1; // why = 1? // because index 0 is not used 
    string macroName = ""; // current macro name

    while (getline(in, line)) {
        if (line.empty()) continue;

        stringstream ss(line); // meaning = create a string stream object 'ss' initialized with 'line' 
        vector<string> parts; // tokens in the line
        string temp; // temporary token holder 

        while (ss >> temp) parts.push_back(temp); // meaning = push each token into parts vector

        if (parts.empty()) continue;

        // Start of macro
        if (parts[0] == "MACRO") {
            inMacro = true;
            PNT.clear(); // clear previous PNT entries
            continue;
        }

        if (inMacro) {

            // First line after MACRO is macro prototype
            if (macroName == "") {
                macroName = parts[0];
                int pp = 0, kp = 0;

                for (int i = 1; i < parts.size(); i++) {
                    string arg = parts[i];
                    arg.erase(remove(arg.begin(), arg.end(), ','), arg.end()); // remove commas

                    if (arg.find('=') != -1) { // keyword parameter npos = no position meaning = not found
                        kp++;
                        string pname = arg.substr(0, arg.find('=')); // parameter name
                        string def = arg.substr(arg.find('=') + 1); // default value
                        if (def == "") def = "-"; // if no default value, use '-'

                        PNT.push_back({paramNo, pname});
                        KPDT.push_back({pname, def});
                    } else {
                        pp++;
                        PNT.push_back({paramNo, arg});
                    }
                    paramNo++;
                }

                MNT.push_back({macroName, mdtIndex, kpdtIndex, pp, kp});
                kpdtIndex += kp;
            }

            // End of macro
            else if (parts[0] == "MEND") {
                MDT.push_back("MEND");
                mdtIndex = MDT.size() + 1;
                macroName = "";
                inMacro = false;
                paramNo = 1;
            }

            // Macro body
            else {
                string out = "";
                for (auto &tok : parts) {
                    string t = tok;
                    t.erase(remove(t.begin(), t.end(), ','), t.end());
                    int idx = findPNTIndex(t);
                    if (idx != -1)
                        out += "(P," + to_string(idx) + ") ";
                    else
                        out += tok + " ";
                }
                MDT.push_back(out);
            }
        }

        // Outside macro
        else {
            intermediate.push_back(line);
        }
    }
    in.close();

    // ------ Write MNT ------
    {
        ofstream out("MNT.txt");
        out << "Name\tMDT_Index\tKPDT_Index\tPP\tKP\n";
        for (auto &e : MNT)
            out << e.name << "\t" << e.mdtIndex << "\t" << e.kpdtIndex
                << "\t" << e.pp << "\t" << e.kp << "\n";
    }

    // ------ Write MDT ------
    {
        ofstream out("MDT.txt");
        int idx = 1;
        for (auto &s : MDT)
            out << idx++ << "\t" << s << "\n";
    }

    // ------ Write PNT ------
    {
        ofstream out("PNT.txt");
        for (auto &p : PNT)
            out << p.no << "\t" << p.paramName << "\n";
    }

    // ------ Write KPDT ------
    {
        ofstream out("KPDT.txt");
        int idx = 1;
        for (auto &k : KPDT)
            out << idx++ << "\t" << k.paramName << "\t" << k.defaultVal << "\n";
    }

    // ------ Write Intermediate ------
    {
        ofstream out("Intermediate.txt");
        for (auto &s : intermediate)
            out << s << "\n";
    }

    cout << "Pass-1 completed. Check output files!\n";
    return 0;
}
