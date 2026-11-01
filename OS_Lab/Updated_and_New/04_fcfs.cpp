// Experiment 4: FCFS scheduling with Gantt chart (all arrive at time 0)
// Compile: g++ 04_fcfs.cpp -o fcfs
#include <iostream>
#include <iomanip>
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

    float totalWT = 0, totalTAT = 0;
    cout << "\nProcess\tBurst\tWaiting\tTurnaround\n";
    for (int i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];
        totalWT += wt[i]; totalTAT += tat[i];
        cout << "P" << i + 1 << "\t" << bt[i] << "\t" << wt[i] << "\t" << tat[i] << "\n";
    }
    cout << fixed << setprecision(2);
    cout << "\nAverage waiting time    = " << totalWT / n << "\n";
    cout << "Average turnaround time = " << totalTAT / n << "\n";

    cout << "\nGantt Chart:\n|";
    for (int i = 0; i < n; i++) cout << " P" << i + 1 << " |";
    cout << "\n0";
    for (int i = 0; i < n; i++) cout << setw(5) << tat[i];
    cout << "\n";
    return 0;
}
