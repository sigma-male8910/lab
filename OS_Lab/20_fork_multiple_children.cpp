// Extra: fork() - parent creates 3 child processes, each child does a different job
//
// Compile: g++ 20_fork_multiple_children.cpp -o fork_multi
#include <iostream>
#include <unistd.h>      // fork(), _exit()
#include <sys/wait.h>    // wait()
using namespace std;

int main() {
    int n = 3;           // number of children

    for (int i = 1; i <= n; i++) {
        pid_t pid = fork();

        if (pid == 0) {
            // this block runs only inside child number i
            if (i == 1) {
                cout << "Child 1: Addition -> " << (5 + 10) << endl;
            }
            else if (i == 2) {
                cout << "Child 2: Print string -> Hello from child 2" << endl;
            }
            else if (i == 3) {
                int sum = 0;
                for (int j = 1; j <= 5; j++) sum += j;
                cout << "Child 3: Sum of 1 to 5 using loop -> " << sum << endl;
            }
            _exit(0);    // IMPORTANT: child must stop here, otherwise it creates more children
        }
        // parent continues the loop and creates the next child
    }

    // parent waits for all children to finish
    for (int i = 0; i < n; i++) wait(NULL);

    cout << "Parent: all child processes completed." << endl;
    return 0;
}
