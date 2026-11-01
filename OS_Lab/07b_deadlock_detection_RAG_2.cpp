// Experiment 7 (extra method): Deadlock detection using Resource Allocation Graph (RAG)
// Idea: if the graph has a CYCLE, then deadlock exists
// (this works when every resource has only ONE instance)
//
// Edge meaning:
//   P1 R1  -> process P1 is REQUESTING resource R1
//   R1 P2  -> resource R1 is ALLOCATED to process P2
//
// Compile: g++ 07b_deadlock_detection_RAG.cpp -o rag
#include <iostream>
#include <vector>
#include <map>
using namespace std;

map<string, vector<string>> graph;   // node -> list of nodes it points to
map<string, bool> visited;           // node already checked?
map<string, bool> onPath;            // node is on the current DFS path?

// DFS: returns true if a cycle is found
bool dfs(string node) {
    visited[node] = true;
    onPath[node] = true;

    for (string next : graph[node]) {
        if (!visited[next]) {
            if (dfs(next)) return true;
        } else if (onPath[next]) {
            return true;             // we came back to a node on the path = cycle
        }
    }

    onPath[node] = false;            // leaving this node
    return false;
}

int main() {
    int n, e;
    string name;

    cout << "Number of nodes (processes + resources): ";
    cin >> n;
    cout << "Enter node names (e.g. P1 P2 R1 R2):\n";
    for (int i = 0; i < n; i++) {
        cin >> name;
        visited[name] = false;
        onPath[name] = false;
    }

    cout << "Number of edges: ";
    cin >> e;
    cout << "Enter edges (from to):\n";
    for (int i = 0; i < e; i++) {
        string from, to;
        cin >> from >> to;
        graph[from].push_back(to);
    }

    bool cycle = false;
    for (auto &p : visited) {
        if (!p.second) {
            if (dfs(p.first)) { cycle = true; break; }
        }
    }

    if (cycle) cout << "\nCycle found -> Deadlock Detected!\n";
    else       cout << "\nNo cycle -> No Deadlock.\n";
    return 0;
}
