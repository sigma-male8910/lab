// Experiment 2: Priority scheduling (non-preemptive, lower number = higher priority)
#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Number of processes: "; cin >> n;
    int pid[20], bt[20], pr[20], wt[20], tat[20];
    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        cout << "P" << pid[i] << " burst time and priority: ";
        cin >> bt[i] >> pr[i];
    }
    // sort by priority
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (pr[j] < pr[i]) {
                swap(pr[i], pr[j]); swap(bt[i], bt[j]); swap(pid[i], pid[j]);
            }
    wt[0] = 0;
    for (int i = 1; i < n; i++) wt[i] = wt[i - 1] + bt[i - 1];
    float tw = 0, tt = 0;
    cout << "\nProcess\tBurst\tPriority\tWaiting\tTurnaround\n";
    for (int i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];
        tw += wt[i]; tt += tat[i];
        cout << "P" << pid[i] << "\t" << bt[i] << "\t" << pr[i] << "\t\t" << wt[i] << "\t" << tat[i] << "\n";
    }
    cout << "Average waiting time: " << tw / n << "\n";
    cout << "Average turnaround time: " << tt / n << "\n";
    return 0;
}
