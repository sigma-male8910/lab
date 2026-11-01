// Experiment 8 (extra method): Peterson's algorithm (two threads, critical section)
// flag[i] = 1 means "thread i wants to enter"
// turn    = whose turn it is to wait
//
// Compile: g++ 08b_peterson.cpp -o peterson -pthread
#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
using namespace std;

atomic<int> flag[2];     // atomic so the compiler/CPU does not reorder these reads/writes
atomic<int> turn;
int counter = 0;         // shared data protected by Peterson's algorithm

void enterCS(int me) {
    int other = 1 - me;
    flag[me] = 1;        // I want to enter
    turn = other;        // but I let the other one go first
    while (flag[other] == 1 && turn == other) {
        // busy waiting
    }
}

void leaveCS(int me) {
    flag[me] = 0;        // I am done
}

void work(int me) {
    for (int i = 0; i < 5; i++) {
        enterCS(me);

        // ---- critical section ----
        cout << "Process " << me << " is in critical section, counter = " << counter << "\n";
        counter++;
        this_thread::sleep_for(chrono::milliseconds(100));
        // --------------------------

        leaveCS(me);
        cout << "Process " << me << " is in remainder section\n";
    }
}

int main() {
    flag[0] = 0;
    flag[1] = 0;
    turn = 0;

    thread t0(work, 0);
    thread t1(work, 1);
    t0.join();
    t1.join();

    cout << "Final counter value = " << counter << " (expected 10)\n";
    return 0;
}
