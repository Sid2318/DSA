#include <bits/stdc++.h>
using namespace std;

// use this when we have to specify some place already visited
// so instead of using visited array use bitmask dp

int main()
{
    // ================================
    // 🔢 INPUT (hardcoded for learning)
    // ================================
    int N = 3;

    vector<vector<int>> cost = {
        {9, 2, 7}, // person 0
        {6, 4, 3}, // person 1
        {5, 8, 1}  // person 2
    };

    // ================================
    // 📦 DP ARRAY
    // ================================
    int MAX_MASK = 1 << N;
    vector<int> dp(MAX_MASK, INT_MAX);

    // ================================
    // 🟢 BASE CASE
    // ================================
    dp[0] = 0; // no jobs assigned → cost 0

    cout << "Starting DP...\n\n";

    // ================================
    // 🔁 MAIN DP LOOP
    // ================================
    for (int mask = 0; mask < MAX_MASK; mask++)
    {

        if (dp[mask] == INT_MAX)
            continue;

        int person = __builtin_popcount(mask);

        cout << "Current mask: "
             << bitset<4>(mask)
             << " | dp = " << dp[mask]
             << " | assigning person " << person << "\n";

        // try assigning a free job
        for (int job = 0; job < N; job++)
        {

            // if job is NOT taken
            if ((mask & (1 << job)) == 0)
            {

                int newMask = mask | (1 << job);
                int newCost = dp[mask] + cost[person][job];

                cout << "   -> Try job " << job
                     << " | newMask: " << bitset<4>(newMask)
                     << " | cost = " << newCost << "\n";

                if (newCost < dp[newMask])
                {
                    dp[newMask] = newCost;
                    cout << "      Updated dp["
                         << bitset<4>(newMask)
                         << "] = " << newCost << "\n";
                }
            }
        }

        cout << "\n";
    }

    // ================================
    // 🎯 FINAL ANSWER
    // ================================
    int fullMask = (1 << N) - 1;
    cout << "Minimum total cost = " << dp[fullMask] << "\n";

    return 0;
}

// (mask & (1<<i)) == 0   // i is NOT used
// mask | (1<<i)         // add i
// mask ^ (1<<i)         // toggle i



// 1️⃣ When should you use Bitmask DP?

// Use bitmask DP ONLY when these signals show up 👇
// ✅ Signal 1: N is small
// Usually:
// N ≤ 20   (sometimes ≤ 15)

// ✅ Signal 2: You care about “which elements are chosen”
// Look for phrases like:
//     “each element used at most once”
//     “select a subset”
//     “visited / unvisited”
//     “assigned / unassigned”
//     “remaining elements”
// These scream:
//     “Track a SET → use a bitmask”

// ✅ Signal 3: Order does NOT matter, only the set
// Example:
// Assigning jobs
// Visiting cities (TSP)
// Matching pairs
// You don’t care how you reached the state—only what’s used so far.

// ✅ Signal 4: You transition by adding ONE element
// Typical sentence in your head:
// “From the current set, try adding one unused element”
// That’s the core bitmask DP move.

// 🔥 Common problems that use it
// Traveling Salesman (TSP)
// Assignment problem
// Hamiltonian paths
// Matching / pairing
// Subset-based optimizations
