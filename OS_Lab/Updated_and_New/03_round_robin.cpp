// Experiment 3: Round Robin scheduling with Gantt chart (all arrive at time 0)
// Compile: g++ 03_round_robin.cpp -o rr
#include <iostream>
#include <iomanip>
using namespace std;

int gp[1000], gs[1000], ge[1000], gm = 0;

void addSeg(int pid, int start, int end) {
    if (gm > 0 && gp[gm - 1] == pid && ge[gm - 1] == start) ge[gm - 1] = end;
    else { gp[gm] = pid; gs[gm] = start; ge[gm] = end; gm++; }
}

int main() {
    int n, q;
    cout << "Number of processes: "; cin >> n;
    int bt[20], rt[20], wt[20], tat[20];

    for (int i = 0; i < n; i++) {
        cout << "Burst time of P" << i + 1 << ": ";
        cin >> bt[i];
        rt[i] = bt[i];
    }
    cout << "Time quantum: "; cin >> q;

    int time = 0, done = 0;
    while (done < n) {
        for (int i = 0; i < n; i++) {
            if (rt[i] > 0) {
                int run = (rt[i] > q) ? q : rt[i];   // run for quantum or until finished
                addSeg(i + 1, time, time + run);
                time += run;
                rt[i] -= run;
                if (rt[i] == 0) {
                    tat[i] = time;
                    wt[i] = tat[i] - bt[i];
                    done++;
                }
            }
        }
    }

    float totalWT = 0, totalTAT = 0;
    cout << "\nProcess\tBurst\tWaiting\tTurnaround\n";
    for (int i = 0; i < n; i++) {
        totalWT += wt[i]; totalTAT += tat[i];
        cout << "P" << i + 1 << "\t" << bt[i] << "\t" << wt[i] << "\t" << tat[i] << "\n";
    }
    cout << fixed << setprecision(2);
    cout << "\nAverage waiting time    = " << totalWT / n << "\n";
    cout << "Average turnaround time = " << totalTAT / n << "\n";

    cout << "\nGantt Chart:\n|";
    for (int i = 0; i < gm; i++) cout << " P" << gp[i] << " |";
    cout << "\n" << gs[0];
    for (int i = 0; i < gm; i++) cout << setw(5) << ge[i];
    cout << "\n";
    return 0;
}
