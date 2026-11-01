// Experiment 14: LRU page replacement
#include <iostream>
using namespace std;

int main() {
    int n, f;
    int pages[50], frame[10], lastUsed[10];
    cout << "Number of pages in reference string: "; cin >> n;
    cout << "Reference string: ";
    for (int i = 0; i < n; i++) cin >> pages[i];
    cout << "Number of frames: "; cin >> f;

    for (int i = 0; i < f; i++) { frame[i] = -1; lastUsed[i] = -1; }
    int faults = 0;

    for (int i = 0; i < n; i++) {
        int pos = -1;
        for (int j = 0; j < f; j++)
            if (frame[j] == pages[i]) pos = j;

        if (pos != -1) {
            lastUsed[pos] = i;           // hit: update time
        } else {
            int victim = 0;              // find empty or least recently used
            for (int j = 0; j < f; j++) {
                if (frame[j] == -1) { victim = j; break; }
                if (lastUsed[j] < lastUsed[victim]) victim = j;
            }
            frame[victim] = pages[i];
            lastUsed[victim] = i;
            faults++;
        }
        cout << "Page " << pages[i] << " : ";
        for (int j = 0; j < f; j++) {
            if (frame[j] == -1) cout << "- ";
            else cout << frame[j] << " ";
        }
        cout << (pos != -1 ? " (Hit)" : " (Fault)") << "\n";
    }
    cout << "\nTotal page faults = " << faults << "\n";
    return 0;
}
