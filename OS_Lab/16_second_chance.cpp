// Experiment 16: Second-chance page replacement
#include <iostream>
using namespace std;

int main() {
    int n, f;
    int pages[50], frame[10], refBit[10];
    cout << "Number of pages in reference string: "; cin >> n;
    cout << "Reference string: ";
    for (int i = 0; i < n; i++) cin >> pages[i];
    cout << "Number of frames: "; cin >> f;

    for (int i = 0; i < f; i++) { frame[i] = -1; refBit[i] = 0; }
    int pointer = 0, faults = 0;

    for (int i = 0; i < n; i++) {
        int pos = -1;
        for (int j = 0; j < f; j++)
            if (frame[j] == pages[i]) pos = j;

        if (pos != -1) {
            refBit[pos] = 1;             // hit: give second chance
        } else {
            // move pointer until a page with refBit 0 is found
            while (frame[pointer] != -1 && refBit[pointer] == 1) {
                refBit[pointer] = 0;
                pointer = (pointer + 1) % f;
            }
            frame[pointer] = pages[i];
            refBit[pointer] = 0;
            pointer = (pointer + 1) % f;
            faults++;
        }
        cout << "Page " << pages[i] << " : ";
        for (int j = 0; j < f; j++) {
            if (frame[j] == -1) cout << "- ";
            else cout << frame[j] << "(" << refBit[j] << ") ";
        }
        cout << (pos != -1 ? " (Hit)" : " (Fault)") << "\n";
    }
    cout << "\nTotal page faults = " << faults << "\n";
    return 0;
}
