#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class RingElection {
    vector<int> processes;
    int coordinator;

public:
    RingElection(vector<int> p) : processes(p), coordinator(-1) {}

    void elect(int initiator) {
        cout << endl << "[Ring Election] Initiated by Process " << processes[initiator] << endl;
        int n = processes.size();
        vector<int> election;
        int i = initiator;

        do {
            election.push_back(processes[i]);
            i = (i + 1) % n;
        } while (i != initiator);

        cout << "Processes in election: ";
        for (int p : election) cout << p << " ";
        cout << endl;

        coordinator = *max_element(election.begin(), election.end());
        cout << "New Coordinator (Highest ID) is Process " << coordinator << endl;
    }
};

class BullyElection {
    vector<int> processes;
    vector<bool> alive;
    int coordinator;

public:
    BullyElection(vector<int> p, vector<bool> status) 
        : processes(p), alive(status), coordinator(-1) {}

    void elect(int initiator) {
        cout << endl << "[Bully Election] Initiated by Process " << processes[initiator] << endl;
        if (!alive[initiator]) {
            cout << "Process " << processes[initiator] << " is not alive. Cannot start election." << endl;
            return;
        }

        int n = processes.size();
        bool higherResponded = false;

        for (int i = initiator + 1; i < n; i++) {
            cout << "Process " << processes[initiator]
                 << " sends election message to Process " << processes[i];
            if (alive[i]) {
                cout << "(responds)" << endl;
                higherResponded = true;
            } else {
                cout << "(no response, dead)" << endl;
            }
        }

        if (higherResponded) {
            // Find the highest alive process
            for (int i = n - 1; i >= 0; i--) {
                if (alive[i]) {
                    coordinator = processes[i];
                    break;
                }
            }
            cout << "Process " << coordinator << " becomes the new Coordinator" << endl;
        } else {
            coordinator = processes[initiator];
            cout << "No higher process responded. Process " 
                 << coordinator << " becomes the new Coordinator" << endl;
        }
    }
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<int> processes(n);
    cout << "Enter process IDs (unique integers, sorted ascending): ";
    for (int i = 0; i < n; i++) cin >> processes[i];

    vector<bool> alive(n);
    cout << "Enter status of processes (1 = alive, 0 = dead): ";
    for (int i = 0; i < n; i++){
        bool b;
        cin >> b;
        alive[i] = b;
    }

    int choice, initiator;
    do {
        cout << endl << "--- Election Algorithm Simulation ---" << endl;
        cout << "1. Ring Election" << endl;
        cout << "2. Bully Election" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter index of initiator (0 to " << n-1 << "): ";
            cin >> initiator;
            RingElection ring(processes);
            ring.elect(initiator);
        } 
        else if (choice == 2) {
            cout << "Enter index of initiator (0 to " << n-1 << "): ";
            cin >> initiator;
            BullyElection bully(processes, alive);
            bully.elect(initiator);
        }
    } while (choice != 3);

    cout << "Exiting simulation..." << endl;
    return 0;
}