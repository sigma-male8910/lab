// Extra: fork() system call - create one child process
// fork() makes a copy of the running process.
//   - in the CHILD  : fork() returns 0
//   - in the PARENT : fork() returns the child's PID
//   - on failure    : fork() returns a negative number
//
// Compile: g++ 19_fork_demo.cpp -o fork_demo
#include <iostream>
#include <unistd.h>      // fork(), getpid(), getppid(), _exit()
#include <sys/wait.h>    // wait()
using namespace std;

int main() {
    cout << "Before fork() -> Parent PID: " << getpid() << endl;

    pid_t pid = fork();

    if (pid < 0) {
        cout << "Fork failed!" << endl;
        return 1;
    }
    else if (pid == 0) {
        // only the CHILD runs this block
        cout << "\nChild Process:" << endl;
        cout << "  Child PID  : " << getpid() << endl;
        cout << "  Parent PID : " << getppid() << endl;
        cout << "  Child process terminating." << endl;
        _exit(0);        // child ends here
    }
    else {
        // only the PARENT runs this block
        wait(NULL);      // wait until the child finishes
        cout << "\nParent Process:" << endl;
        cout << "  Parent PID       : " << getpid() << endl;
        cout << "  Created Child PID: " << pid << endl;
        cout << "  Child finished. Parent process terminating." << endl;
    }
    return 0;
}
