// Experiment 6: Banker's algorithm (deadlock avoidance - safety check)
#include <iostream>
using namespace std;

int main() {
    int n, m;
    cout << "Number of processes: "; cin >> n;
    cout << "Number of resource types: "; cin >> m;
    int alloc[10][10], mx[10][10], need[10][10], avail[10];

    cout << "Allocation matrix:\n";
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) cin >> alloc[i][j];
    cout << "Max matrix:\n";
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) cin >> mx[i][j];
    cout << "Available resources:\n";
    for (int j = 0; j < m; j++) cin >> avail[j];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = mx[i][j] - alloc[i][j];

    bool finish[10] = {false};
    int safeSeq[10], count = 0;

    while (count < n) {
        bool found = false;
        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                bool ok = true;
                for (int j = 0; j < m; j++)
                    if (need[i][j] > avail[j]) { ok = false; break; }
                if (ok) {
                    for (int j = 0; j < m; j++) avail[j] += alloc[i][j];
                    safeSeq[count++] = i;
                    finish[i] = true;
                    found = true;
                }
            }
        }
        if (!found) break;
    }

    if (count == n) {
        cout << "\nSystem is in SAFE state.\nSafe sequence: ";
        for (int i = 0; i < n; i++) cout << "P" << safeSeq[i] << " ";
        cout << "\n";
    } else {
        cout << "\nSystem is NOT in safe state (deadlock possible).\n";
    }
    return 0;
}
