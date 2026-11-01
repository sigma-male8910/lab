// Experiment 10: Fixed partition - Best Fit
#include <iostream>
using namespace std;

int main() {
    int nb, np;
    int block[20], proc[20], alloc[20];
    cout << "Number of blocks: "; cin >> nb;
    cout << "Block sizes: ";
    for (int i = 0; i < nb; i++) cin >> block[i];
    cout << "Number of processes: "; cin >> np;
    cout << "Process sizes: ";
    for (int i = 0; i < np; i++) { cin >> proc[i]; alloc[i] = -1; }

    for (int i = 0; i < np; i++) {
        int best = -1;
        for (int j = 0; j < nb; j++) {
            if (block[j] >= proc[i]) {
                if (best == -1 || block[j] < block[best]) best = j;  // smallest block that fits
            }
        }
        if (best != -1) {
            alloc[i] = best;
            block[best] -= proc[i];
        }
    }
    cout << "\nProcess\tSize\tBlock\n";
    for (int i = 0; i < np; i++) {
        cout << i + 1 << "\t" << proc[i] << "\t";
        if (alloc[i] != -1) cout << alloc[i] + 1 << "\n";
        else cout << "Not allocated\n";
    }
    return 0;
}
