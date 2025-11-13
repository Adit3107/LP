#include <bits/stdc++.h>
using namespace std;

class Memory {
    int *blocks;
    int *process;
    int *flag;
    int bsize;
    int psize;

public:
    Memory() {
        bsize = 0;
        psize = 0;
    }
    void input();
    void printResult(int allocation[]);
    void firstfit();
    void bestfit();
    void worstfit();
    void nextfit();
};

void Memory::input() {
    cout << "Enter the number of memory blocks: ";
    cin >> bsize;
    cout << "Enter the number of processes: ";
    cin >> psize;

    blocks = new int[bsize];
    
    process = new int[psize];
    flag = new int[bsize];

    cout << "Enter block sizes:\n";
    for (int i = 0; i < bsize; i++)
        cin >> blocks[i];

    cout << "Enter process sizes:\n";
    for (int i = 0; i < psize; i++)
        cin >> process[i];
}

void Memory::printResult(int allocation[])
{
    cout << "\n--- Allocation Result ---\n";
    for (int i = 0; i < psize; i++) {

        cout << "Process " << i+1 
             << " (Size = " << process[i] << "): ";

        if (allocation[i] != -1)
            cout << "Allocated to Block " << allocation[i]+1 
                 << " (Block Size = " << blocks[allocation[i]] << ")";
        else
            cout << "Not Allocated";

        cout << endl;
    }
}


void Memory::firstfit() {

    for (int i = 0; i < bsize; i++) flag[i] = 0;

    int allocation[psize];
    for (int i = 0; i < psize; i++) {
        allocation[i] = -1;
        for (int j = 0; j < bsize; j++) {
            if (process[i] <= blocks[j] && flag[j] == 0) {
                allocation[i] = j;
                flag[j] = 1;
                break;
            }
        }
    }

    cout << "\n\t===== FIRST FIT =====\n";
    printResult(allocation);
}

void Memory::bestfit() {

    for (int i = 0; i < bsize; i++) flag[i] = 0;

    int allocation[psize];

    for (int i = 0; i < psize; i++) {
        allocation[i] = -1;
        int min_waste = INT_MAX; // track minimum waste
        int pos = -1; // position of best fit block for current process 

        for (int j = 0; j < bsize; j++) {
            if (!flag[j] && blocks[j] >= process[i]) {
                int waste = blocks[j] - process[i];
                if (waste < min_waste) {
                    min_waste = waste;
                    pos = j;
                }
            }
        }
        if (pos != -1) {
            allocation[i] = pos;
            flag[pos] = 1;
        }
    }

    cout << "\n\t===== BEST FIT =====\n";
    printResult(allocation);
}

void Memory::worstfit() {

    for (int i = 0; i < bsize; i++) flag[i] = 0;

    int allocation[psize];

    for (int i = 0; i < psize; i++) {
        allocation[i] = -1;
        int max_waste = INT_MIN, pos = -1;

        for (int j = 0; j < bsize; j++) {
            if (!flag[j] && blocks[j] >= process[i]) {
                int waste = blocks[j] - process[i];
                if (waste > max_waste) {
                    max_waste = waste;
                    pos = j;
                }
            }
        }
        if (pos != -1) {
            allocation[i] = pos;
            flag[pos] = 1;
        }
    }

    cout << "\n\t===== WORST FIT =====\n";
    printResult(allocation);
}

void Memory::nextfit() {

    for (int i = 0; i < bsize; i++) flag[i] = 0;

    int allocation[psize];
    for (int i = 0; i < psize; i++) allocation[i] = -1;

    int lastIndex = 0;

    for (int i = 0; i < psize; i++) {

        int count = 0, j = lastIndex;

        while (count < bsize) {
            if (!flag[j] && blocks[j] >= process[i]) {
                allocation[i] = j;
                flag[j] = 1;
                lastIndex = (j + 1) % bsize;
                break;
            }
            j = (j + 1) % bsize;
            count++;
        }
    }

    cout << "\n\t===== NEXT FIT =====\n";
    printResult(allocation);
}

int main() {

    Memory m;
    m.input();

    while (true) {

        cout << "\n------ MEMORY ALLOCATION MENU ------\n";
        cout << "1. First Fit\n";
        cout << "2. Best Fit\n";
        cout << "3. Worst Fit\n";
        cout << "4. Next Fit\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";

        int ch;
        cin >> ch;

        switch (ch) {
            case 1: m.firstfit(); break;
            case 2: m.bestfit();  break;
            case 3: m.worstfit(); break;
            case 4: m.nextfit();  break;
            case 5: exit(0);
            default: cout << "Invalid choice!\n";
        }
    }

    return 0;
}


// Blocks = {100, 500, 200, 300, 600, 400}
// Processes = {212, 417, 112, 426, 320}
