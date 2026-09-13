#include <bits/stdc++.h>
using namespace std;

/*
    State structure:
    ----------------
    Represents one state in the algorithm.

    cost  -> total cost to reach this cell
    r, c  -> current row and column
*/
struct State {
    int cost;   // distance / cost so far
    int r;      // row index
    int c;      // column index

    // Constructor
    State(int _cost, int _r, int _c) {
        cost = _cost;
        r = _r;
        c = _c;
    }
};

/*
    Comparator for priority queue
    ------------------------------
    We want MIN heap (smallest cost first),
    so we return true when a.cost > b.cost.
*/
struct Compare {
    bool operator()(const State &a, const State &b) {
        return a.cost > b.cost;   // min-heap
    }
};

int main() {

    // Priority queue for Dijkstra
    priority_queue<State, vector<State>, Compare> pq;

    // Push starting state
    pq.push(State(0, 0, 0));  // cost=0, row=0, col=0

    while (!pq.empty()) {
        State cur = pq.top();
        pq.pop();

        int cost = cur.cost;
        int r = cur.r;
        int c = cur.c;

        cout << "Cost: " << cost 
             << " Position: (" << r << ", " << c << ")\n";

        // Example move (dummy)
        // pq.push(State(cost + 1, r + 1, c));
    }

    return 0;
}
