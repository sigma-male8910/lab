// Experiment 3: Round Robin scheduling (all arrive at time 0)
#include <iostream>
using namespace std;

int main() {
    int n, q;
    cout << "Number of processes: "; cin >> n;
    int bt[20], rem[20], wt[20], tat[20];
    for (int i = 0; i < n; i++) {
        cout << "Burst time of P" << i + 1 << ": ";
        cin >> bt[i];
        rem[i] = bt[i];
    }
    cout << "Time quantum: "; cin >> q;

    int time = 0, done = 0;
    while (done < n) {
        for (int i = 0; i < n; i++) {
            if (rem[i] > 0) {
                if (rem[i] > q) {
                    time += q;
                    rem[i] -= q;
                } else {
                    time += rem[i];
                    rem[i] = 0;
                    tat[i] = time;
                    wt[i] = tat[i] - bt[i];
                    done++;
                }
            }
        }
    }
    float tw = 0, tt = 0;
    cout << "\nProcess\tBurst\tWaiting\tTurnaround\n";
    for (int i = 0; i < n; i++) {
        tw += wt[i]; tt += tat[i];
        cout << "P" << i + 1 << "\t" << bt[i] << "\t" << wt[i] << "\t" << tat[i] << "\n";
    }
    cout << "Average waiting time: " << tw / n << "\n";
    cout << "Average turnaround time: " << tt / n << "\n";
    return 0;
}
