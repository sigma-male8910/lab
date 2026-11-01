// Experiment 15: LFU page replacement
#include <iostream>
using namespace std;

int main() {
    int n, f;
    int pages[50], frame[10], freq[10], arrival[10];
    cout << "Number of pages in reference string: "; cin >> n;
    cout << "Reference string: ";
    for (int i = 0; i < n; i++) cin >> pages[i];
    cout << "Number of frames: "; cin >> f;

    for (int i = 0; i < f; i++) { frame[i] = -1; freq[i] = 0; arrival[i] = 0; }
    int faults = 0;

    for (int i = 0; i < n; i++) {
        int pos = -1;
        for (int j = 0; j < f; j++)
            if (frame[j] == pages[i]) pos = j;

        if (pos != -1) {
            freq[pos]++;                 // hit: increase frequency
        } else {
            int victim = 0;              // empty frame or least frequently used
            for (int j = 0; j < f; j++) {
                if (frame[j] == -1) { victim = j; break; }
                if (freq[j] < freq[victim] ||
                   (freq[j] == freq[victim] && arrival[j] < arrival[victim]))
                    victim = j;          // tie -> older page goes
            }
            frame[victim] = pages[i];
            freq[victim] = 1;
            arrival[victim] = i;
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
