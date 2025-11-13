#include <bits/stdc++.h>
using namespace std;

queue<int> buffer;
const int BUFFER_SIZE = 5;

mutex m;
sem_t emptyslots;
sem_t fullslots;

void producer(int item){
    sem_wait(emptyslots);

    m.lock();
    buffer.push(item);
    cout<<"Produced:" << item<<endl;
    m.unlock();

    sem_post(fullslots);
}

void consumer(){
    sem_wait(fullslots);

    m.lock();
    int item = buffer.front();
    buffer.pop();
    cout<<"Consumed :"<<item<<endl;
    m.unlock();

    sem_pos(emptyslots);
}


int main(){
    return 0;
}