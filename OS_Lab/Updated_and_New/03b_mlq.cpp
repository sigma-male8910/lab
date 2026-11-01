// Extra: Multilevel Queue (MLQ) scheduling with Gantt chart (all arrive at time 0)
// Queue 1 (high priority): Round Robin, quantum = 2
// Queue 2 (low priority) : FCFS
// Queue 2 runs only after ALL Queue 1 processes are finished.
// Compile: g++ 03b_mlq.cpp -o mlq
#include <iostream>
#include <iomanip>
using namespace std;

int gp[1000], gs[1000], ge[1000], gm = 0;

void addSeg(int pid, int start, int end) {
    if (gm > 0 && gp[gm - 1] == pid && ge[gm - 1] == start) ge[gm - 1] = end;
    else { gp[gm] = pid; gs[gm] = start; ge[gm] = end; gm++; }
}

int main() {
    int n, quantum = 2;
    cout << "Number of processes: "; cin >> n;
    int bt[20], rt[20], qn[20], wt[20], tat[20];

    for (int i = 0; i < n; i++) {
        cout << "P" << i + 1 << " burst time and queue (1 or 2): ";
        cin >> bt[i] >> qn[i];
        rt[i] = bt[i];
    }

    int time = 0;

    // Queue 1: Round Robin
    int left = 0;
    for (int i = 0; i < n; i++) if (qn[i] == 1) left++;
    while (left > 0) {
        for (int i = 0; i < n; i++) {
            if (qn[i] == 1 && rt[i] > 0) {
                int run = (rt[i] > quantum) ? quantum : rt[i];
                addSeg(i + 1, time, time + run);
                time += run;
                rt[i] -= run;
                if (rt[i] == 0) { tat[i] = time; wt[i] = tat[i] - bt[i]; left--; }
            }
        }
    }

    // Queue 2: FCFS (starts after Queue 1 is empty)
    for (int i = 0; i < n; i++) {
        if (qn[i] == 2) {
            addSeg(i + 1, time, time + bt[i]);
            time += bt[i];
            rt[i] = 0;
            tat[i] = time;
            wt[i] = tat[i] - bt[i];
        }
    }

    float totalWT = 0, totalTAT = 0;
    cout << "\nProcess\tQueue\tBurst\tWaiting\tTurnaround\n";
    for (int i = 0; i < n; i++) {
        totalWT += wt[i]; totalTAT += tat[i];
        cout << "P" << i + 1 << "\t" << qn[i] << "\t" << bt[i] << "\t" << wt[i] << "\t" << tat[i] << "\n";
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
