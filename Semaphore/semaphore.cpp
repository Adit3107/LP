#include <bits/stdc++.h>

using namespace std;

class Semaphore {
private:
    mutex mtx; // mutex to protect access to count
    condition_variable cv; // condition variable to block/wake threads
    int count; // semaphore count
public:
    Semaphore(int count_ = 0) : count(count_) {} // constructor

    void notify() {
        unique_lock<mutex> lock(mtx); // lock mutex
        count++; // increment count, this count is the number of available resources
        cv.notify_one(); // notify one waiting thread, if any
    }

    void wait() {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, [this] { return count > 0; });
        count--;
    }

};

const int BUFFER_SIZE = 10;

queue<int> buffer;
Semaphore emptySlots(BUFFER_SIZE); // purpose: track empty slots in buffer
Semaphore fullSlots(0); // purpose: track filled slots in buffer
mutex mtx;
vector<int> items;

void producerConcurrent() { // produce items one by one
    for (int item : items) {
        emptySlots.wait(); //wait for an empty slot
        {
            lock_guard<mutex> lock(mtx); //lock to protect buffer access
            buffer.push(item); //add item to buffer
            cout << "Produced: " << item << endl;  //safely add item to buffer
        }
        fullSlots.notify(); //signal that an item is produced
        this_thread::sleep_for(chrono::milliseconds(100));  //simulate production time
    }
}

void consumerConcurrent() {
    int consumed = 0; // track number of consumed items
    int total = items.size(); // total items to consume

    while (consumed < total) {
        fullSlots.wait(); // wait for a filled slot
        int item;
        {
            lock_guard<mutex> lock(mtx);
            item = buffer.front();
            buffer.pop();
        }
        emptySlots.notify();
        cout << "Consumed: " << item << endl;
        consumed++;
        this_thread::sleep_for(chrono::milliseconds(150)); 
    }
}

void producerBatch() {
    for (int item : items) {
        buffer.push(item);
        cout << "Produced: " << item << endl;
    }
}

void consumerBatch() {
    while (!buffer.empty()) {
        int item;
        {
            lock_guard<mutex> lock(mtx);
            item = buffer.front();
            buffer.pop();
        }
        cout << "Consumed: " << item << endl;
        this_thread::sleep_for(chrono::milliseconds(150));
    }
}

int main() {
    // srand(time(nullptr));
    int n;
    cout << "Enter number of items to produce: ";
    cin >> n;

    cout << "Generating " << n << " random items: ";
    for (int i = 0; i < n; i++) {
        int val = rand() % 100;
        items.push_back(val);
        cout << val << " ";
    }
    cout << "\n";

    cout << "Choose mode:\n"
         << "1. Concurrent \n" 
         << "2. Batch\n"
         << "Enter choice: ";
    int mode;
    cin >> mode;

    switch (mode) {
        case 1: {
            thread prod(producerConcurrent);
            thread cons(consumerConcurrent);

            prod.join();
            cons.join();

            cout << "Concurrent done" << endl;
            break;
        }
        case 2:
            producerBatch();
            consumerBatch();

            cout << "Batch Done" << endl;
            break;

        default:
            cout << "Invalid mode selected." << endl;
    }

    return 0;
}



/*
Semaphores control the “when” (timing)
Mutex controls the “who” (ownership)
*/