/*
------------------------------------------
SWEEP LINE ALGORITHM TEMPLATE
------------------------------------------

WHEN TO USE:
-------------
Use when dealing with:
- Intervals
- Overlaps
- Time based events
- Geometry (rectangles, skyline)
- Range activation/deactivation problems

HOW IT WORKS:
-------------
1. Convert input into events
   Each event has:
   - position (x / time)
   - type (+1 start, -1 end)

2. Sort events by position
3. Sweep from left to right
4. Maintain active count / structure
5. Update answer at each step

TIME COMPLEXITY:
----------------
Creating events:   O(N)
Sorting events:    O(N log N)
Sweeping:          O(N)

Total Complexity:  O(N log N)

------------------------------------------
*/

#include <bits/stdc++.h>
using namespace std;

struct Event {
    int pos;     // position (x-coordinate / time)
    int type;    // +1 for start, -1 for end
};

bool compare(Event &a, Event &b) {
    if(a.pos == b.pos)
        return a.type > b.type;  // start before end if same position
    return a.pos < b.pos;
}

int main() {

    // Example: intervals
    vector<pair<int,int>> intervals = {
        {1, 4},
        {2, 6},
        {5, 8}
    };

    vector<Event> events;

    // Step 1: Convert intervals into events
    for(auto &in : intervals) {
        events.push_back({in.first, +1});  // start event
        events.push_back({in.second, -1}); // end event
    }

    // Step 2: Sort events
    sort(events.begin(), events.end(), compare);

    int active = 0;       // current active intervals
    int maxActive = 0;    // maximum overlap

    // Step 3: Sweep
    for(auto &e : events) {
        active += e.type;        // add or remove interval
        maxActive = max(maxActive, active);
    }

    cout << "Maximum overlapping intervals = " << maxActive << endl;

    return 0;
}
