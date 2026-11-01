// Experiment 2: Priority scheduling (non-preemptive) with Gantt chart
// All processes arrive at time 0. Lower priority number = higher priority.
// Compile: g++ 02_priority_scheduling.cpp -o priority
#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int n;
    cout << "Number of processes: "; cin >> n;
    int id[20], bt[20], pr[20], wt[20], tat[20];

    for (int i = 0; i < n; i++) {
        id[i] = i + 1;
        cout << "P" << id[i] << " burst time and priority: ";
        cin >> bt[i] >> pr[i];
    }

    // sort by priority (swap id and burst time together)
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (pr[j] < pr[i]) {
                swap(pr[i], pr[j]); swap(bt[i], bt[j]); swap(id[i], id[j]);
            }

    wt[0] = 0;
    for (int i = 1; i < n; i++) wt[i] = wt[i - 1] + bt[i - 1];

    float totalWT = 0, totalTAT = 0;
    cout << "\nProcess\tBurst\tPriority\tWaiting\tTurnaround\n";
    for (int i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];
        totalWT += wt[i]; totalTAT += tat[i];
        cout << "P" << id[i] << "\t" << bt[i] << "\t" << pr[i] << "\t\t" << wt[i] << "\t" << tat[i] << "\n";
    }
    cout << fixed << setprecision(2);
    cout << "\nAverage waiting time    = " << totalWT / n << "\n";
    cout << "Average turnaround time = " << totalTAT / n << "\n";

    // Gantt chart
    cout << "\nGantt Chart:\n|";
    for (int i = 0; i < n; i++) cout << " P" << id[i] << " |";
    cout << "\n0";
    for (int i = 0; i < n; i++) cout << setw(5) << tat[i];
    cout << "\n";
    return 0;
}
