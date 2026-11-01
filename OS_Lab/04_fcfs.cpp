// Experiment 4: FCFS scheduling (all arrive at time 0)
#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Number of processes: "; cin >> n;
    int bt[20], wt[20], tat[20];
    for (int i = 0; i < n; i++) {
        cout << "Burst time of P" << i + 1 << ": ";
        cin >> bt[i];
    }
    wt[0] = 0;
    for (int i = 1; i < n; i++) wt[i] = wt[i - 1] + bt[i - 1];
    float tw = 0, tt = 0;
    cout << "\nProcess\tBurst\tWaiting\tTurnaround\n";
    for (int i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];
        tw += wt[i]; tt += tat[i];
        cout << "P" << i + 1 << "\t" << bt[i] << "\t" << wt[i] << "\t" << tat[i] << "\n";
    }
    cout << "Average waiting time: " << tw / n << "\n";
    cout << "Average turnaround time: " << tt / n << "\n";
    return 0;
}
