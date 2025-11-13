#include <bits/stdc++.h>
using namespace std;

// ------------ DATA STRUCTURES ------------
struct MNTEntry {
    string name;
    int mdtIndex, kpdtIndex, pp, kp;
};

struct KPDTEntry {
    string paramName, defaultVal;
};

// ------------ GLOBAL TABLES ------------
vector<MNTEntry> MNT;
vector<string> MDT;
vector<KPDTEntry> KPDT;
vector<string> expanded;

// ------------ HELPERS ------------
MNTEntry* findMNT(const string &name) { // returns pointer to MNTEntry
    for (auto &e : MNT)
        if (e.name == name) return &e;
    return NULL;
}

// Finds parameter position using KPDT or positional index
int findParamPos(const MNTEntry &macro, const string &pname) {
    int index = macro.pp + 1;

    // keyword parameters
    for (int i = 0; i < macro.kp; i++) {
        auto &k = KPDT[macro.kpdtIndex - 1 + i];
        if (k.paramName == pname)
            return index + i;
    }

    // positional param name must be like "&1" → 1
    if (pname.size() > 2 && pname[0] == '&') {
        try {
            return stoi(pname.substr(2));
        } catch (...) {}
    }
    return -1;
}

// ------------ LOAD TABLES FROM PASS1 TEXT FILES ------------

void loadMNT() { // loads MNT from MNT.txt meaning = load Macro Name Table and store in MNT vector
    ifstream in("MNT.txt");
    string line;
    getline(in, line);  // skip header

    while (getline(in, line)) {
        if (line == "") continue;

        stringstream ss(line); // split line into tokens space separated
        MNTEntry e; // temporary MNT entry holder 
        ss >> e.name >> e.mdtIndex >> e.kpdtIndex >> e.pp >> e.kp;
        MNT.push_back(e);
    }
}

void loadMDT() {
    ifstream in("MDT.txt");
    string line;
    while (getline(in, line)) {
        if (line == "") continue;

        // split at first tab
        int pos = line.find('\t'); // find first tab position
        MDT.push_back(line.substr(pos + 1)); // store from after tab to end of line
    }
}

void loadKPDT() {
    ifstream in("KPDT.txt");
    string line;

    while (getline(in, line)) {
        if (line == "") continue;
        stringstream ss(line);
        int idx;
        KPDTEntry e;
        ss >> idx >> e.paramName >> e.defaultVal;
        KPDT.push_back(e);
    }
}

// ------------ MAIN PASS-2 LOGIC ------------
int main() {
    loadMNT();
    loadMDT();
    loadKPDT();

    ifstream in("Intermediate.txt");
    if (!in) {
        cout << "Intermediate.txt missing\n";
        return 0;
    }

    string line;
    int macroCallNo = 1;

    while (getline(in, line)) {
        if (line == "") continue;

        stringstream ss(line);
        vector<string> parts;
        string tok;
        while (ss >> tok) parts.push_back(tok);

        if (parts.empty()) continue;

        string macroName = parts[0];
        MNTEntry* macro = findMNT(macroName);

        // ---------- MACRO CALL ----------
        if (macro != NULL) {
            vector<string> argsPassed;
            for (int i = 1; i < (int)parts.size(); i++)
                argsPassed.push_back(parts[i]);

            int totalParams = macro->pp + macro->kp;
            vector<string> APT(totalParams + 1, ""); 
            vector<string> paramNames(totalParams + 1, ""); // for ALA output

            int idx = 1;

            // positional parameters
            for (auto &a : argsPassed) {
                string x = a;
                x.erase(remove(x.begin(), x.end(), ','), x.end());
                if (x.find('=') == string::npos) {
                    if (idx <= totalParams) {
                        APT[idx] = x;
                        paramNames[idx] = "Positional_" + to_string(idx);
                        idx++;
                    }
                }
            }

            // keyword parameters
            for (auto &a : argsPassed) {
                if (a.find('=') != string::npos) {
                    string arg = a;
                    arg.erase(remove(arg.begin(), arg.end(), ','), arg.end());
                    int eq = arg.find('=');
                    string pname = "&" + arg.substr(0, eq);
                    string val   = arg.substr(eq + 1);

                    int pos = findParamPos(*macro, pname);
                    if (pos != -1) {
                        APT[pos] = val;
                        paramNames[pos] = pname;
                    }
                }
            }

            // default keyword values
            for (int i = 0; i < macro->kp; i++) {
                auto &k = KPDT[macro->kpdtIndex - 1 + i];
                int pos = findParamPos(*macro, k.paramName);
                if (pos != -1 && APT[pos] == "")
                    APT[pos] = k.defaultVal;
            }

            // ---- Write ALA ----
            {
                string fname = "ALA_" + macro->name + "_" + to_string(macroCallNo) + ".txt";
                ofstream out(fname);
                out << "Index\tParameter\tActual Value\n";
                for (int i = 1; i <= totalParams; i++) {
                    if (APT[i] != "")
                        out << i << "\t" << paramNames[i] << "\t" << APT[i] << "\n";
                }
            }

            macroCallNo++;

            // ---- Expand MDT ----
            int mdtPtr = macro->mdtIndex - 1;

            while (MDT[mdtPtr] != "MEND") {
                string inst = MDT[mdtPtr];

                for (int i = 1; i <= totalParams; i++) {
                    string p = "(P," + to_string(i) + ")";
                    if (!APT[i].empty()) {
                        size_t pos;
                        while ((pos = inst.find(p)) != string::npos) {
                            inst.replace(pos, p.size(), APT[i]);
                        }
                    }
                }
                expanded.push_back(inst);
                mdtPtr++;
            }
        }

        // ---------- NOT A MACRO CALL ----------
        else {
            expanded.push_back(line);
        }
    }
    in.close();

    // ---------- OUTPUT FINAL EXPANDED CODE ----------
    {
        ofstream out("ExpandedCode.txt");
        for (auto &s : expanded)
            out << s << "\n";
    }

    cout << "Pass-2 completed. Check ExpandedCode.txt + ALA_xxx.txt files\n";
    return 0;
}

// ALA = Argument List Array reason: stores actual parameters for each macro call like 1,2,3 or name=value
// MDT = Macro Definition Table reason: stores macro definitions with parameters replaced by (P,index)
// MNT = Macro Name Table reason: stores macro names with pointers to MDT and KPDT
// KPDT = Keyword Parameter Default Table reason: stores keyword parameters with their default values
// APT = Argument Parameter Table reason: temporary table during macro expansion to map parameters to actual values
// PNT = Parameter Name Table reason: stores parameter names during macro definition
// update 1 and update 2 for ala reason : to write ALA files for each macro call 
