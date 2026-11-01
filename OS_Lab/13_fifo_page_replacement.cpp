// Experiment 13: FIFO page replacement
#include <iostream>
using namespace std;

int main() {
    int n, f;
    int pages[50], frame[10];
    cout << "Number of pages in reference string: "; cin >> n;
    cout << "Reference string: ";
    for (int i = 0; i < n; i++) cin >> pages[i];
    cout << "Number of frames: "; cin >> f;

    for (int i = 0; i < f; i++) frame[i] = -1;
    int next = 0, faults = 0;

    for (int i = 0; i < n; i++) {
        bool hit = false;
        for (int j = 0; j < f; j++)
            if (frame[j] == pages[i]) hit = true;

        if (!hit) {
            frame[next] = pages[i];      // replace oldest page
            next = (next + 1) % f;
            faults++;
        }
        cout << "Page " << pages[i] << " : ";
        for (int j = 0; j < f; j++) {
            if (frame[j] == -1) cout << "- ";
            else cout << frame[j] << " ";
        }
        cout << (hit ? " (Hit)" : " (Fault)") << "\n";
    }
    cout << "\nTotal page faults = " << faults << "\n";
    return 0;
}
