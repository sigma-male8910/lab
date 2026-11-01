// Experiment 8: Threading and Synchronization (mutex)
// Compile: g++ 08_threading_sync.cpp -o threading -pthread
#include <iostream>
#include <thread>
#include <mutex>
using namespace std;

int counter = 0;
mutex mtx;

void increment(int id) {
    for (int i = 0; i < 1000; i++) {
        mtx.lock();      // enter critical section
        counter++;
        mtx.unlock();    // leave critical section
    }
    cout << "Thread " << id << " finished\n";
}

int main() {
    thread t1(increment, 1);
    thread t2(increment, 2);
    thread t3(increment, 3);
    t1.join();
    t2.join();
    t3.join();
    cout << "Final counter value = " << counter << " (expected 3000)\n";
    return 0;
}
