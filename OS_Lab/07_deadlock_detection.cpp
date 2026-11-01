// Experiment 7: Deadlock detection
#include <iostream>
using namespace std;

int main() {
    int n, m;
    cout << "Number of processes: "; cin >> n;
    cout << "Number of resource types: "; cin >> m;
    int alloc[10][10], req[10][10], avail[10];

    cout << "Allocation matrix:\n";
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) cin >> alloc[i][j];
    cout << "Request matrix:\n";
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) cin >> req[i][j];
    cout << "Available resources:\n";
    for (int j = 0; j < m; j++) cin >> avail[j];

    bool finish[10] = {false};
    // a process holding nothing can be treated as finished
    for (int i = 0; i < n; i++) {
        bool zero = true;
        for (int j = 0; j < m; j++) if (alloc[i][j] != 0) zero = false;
        if (zero) finish[i] = true;
    }

    bool progress = true;
    while (progress) {
        progress = false;
        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                bool ok = true;
                for (int j = 0; j < m; j++)
                    if (req[i][j] > avail[j]) { ok = false; break; }
                if (ok) {
                    for (int j = 0; j < m; j++) avail[j] += alloc[i][j];
                    finish[i] = true;
                    progress = true;
                }
            }
        }
    }

    bool deadlock = false;
    for (int i = 0; i < n; i++) {
        if (!finish[i]) {
            if (!deadlock) cout << "\nDeadlock detected. Deadlocked processes: ";
            cout << "P" << i << " ";
            deadlock = true;
        }
    }
    if (!deadlock) cout << "\nNo deadlock detected.";
    cout << "\n";
    return 0;
}
