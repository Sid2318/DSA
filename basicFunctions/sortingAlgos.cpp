#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Prints a name and the array
void display(const string& name, const vector<int>& v) {
    cout << name << ": ";
    for (int x : v) cout << x << " ";
    cout << endl;
}

/* ===================== 1. BUBBLE SORT =====================
   Idea : compare neighbours, swap if they are in the wrong order.
          After each round the biggest element "bubbles" to the end.
   Time : O(n^2)   Space: O(1)   Stable: Yes
   Use  : teaching only                                          */
void bubbleSort(vector<int> v) {
    int n = v.size();
    for (int i = 0; i < n - 1; i++) {          // n-1 rounds
        for (int j = 0; j < n - 1 - i; j++) {  // last i elements are already placed
            if (v[j] > v[j + 1])
                swap(v[j], v[j + 1]);          // wrong order -> swap
        }
    }
    display("Bubble   ", v);
}

/* ===================== 2. SELECTION SORT =====================
   Idea : find the smallest element in the unsorted part,
          put it at the front. Repeat.
   Time : O(n^2)   Space: O(1)   Stable: No
   Use  : almost never (only when swaps are costly)              */
void selectionSort(vector<int> v) {
    int n = v.size();
    for (int i = 0; i < n - 1; i++) {
        int smallest = i;                      // assume position i holds the smallest
        for (int j = i + 1; j < n; j++) {
            if (v[j] < v[smallest])
                smallest = j;                  // found a smaller one
        }
        swap(v[i], v[smallest]);               // put it in its place
    }
    display("Selection", v);
}

/* ===================== 3. INSERTION SORT =====================
   Idea : like sorting playing cards in your hand.
          Take the next element and insert it into the sorted part.
   Time : O(n^2), but O(n) if almost sorted   Space: O(1)   Stable: Yes
   Use  : small arrays (< 20) or nearly sorted data               */
void insertionSort(vector<int> v) {
    int n = v.size();
    for (int i = 1; i < n; i++) {
        int key = v[i];                        // the card we want to insert
        int j = i - 1;
        while (j >= 0 && v[j] > key) {         // shift bigger elements right
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = key;                        // drop the card in the gap
    }
    display("Insertion", v);
}

/* ===================== 4. MERGE SORT =====================
   Idea : split the array in half, sort each half,
          then merge the two sorted halves.
   Time : O(n log n) always   Space: O(n)   Stable: Yes
   Use  : need stability, linked lists, huge data (external sort) */
void merge(vector<int>& v, int l, int mid, int r) {
    vector<int> temp;                          // extra space for merging
    int i = l;                                 // pointer in left half
    int j = mid + 1;                           // pointer in right half

    while (i <= mid && j <= r) {               // take the smaller front element
        if (v[i] <= v[j]) temp.push_back(v[i++]);   // <= keeps it stable
        else              temp.push_back(v[j++]);
    }
    while (i <= mid) temp.push_back(v[i++]);   // leftover of left half
    while (j <= r)   temp.push_back(v[j++]);   // leftover of right half

    for (int k = 0; k < (int)temp.size(); k++) // copy back
        v[l + k] = temp[k];
}
void mergeSortHelper(vector<int>& v, int l, int r) {
    if (l >= r) return;                        // 1 element = already sorted
    int mid = (l + r) / 2;
    mergeSortHelper(v, l, mid);                // sort left half
    mergeSortHelper(v, mid + 1, r);            // sort right half
    merge(v, l, mid, r);                       // combine
}
void mergeSort(vector<int> v) {
    mergeSortHelper(v, 0, v.size() - 1);
    display("Merge    ", v);
}

/* ===================== 5. QUICK SORT =====================
   Idea : pick a pivot. Move smaller elements to its left and
          bigger ones to its right. Then sort both sides.
   Time : avg O(n log n), worst O(n^2)   Space: O(log n)   Stable: No
   Use  : general purpose, fastest in practice                    */
int partition(vector<int>& v, int l, int r) {
    int pivot = v[r];                          // choose last element as pivot
    int i = l;                                 // i = where the next small element goes
    for (int j = l; j < r; j++) {
        if (v[j] < pivot) {
            swap(v[i], v[j]);                  // move small element to the left side
            i++;
        }
    }
    swap(v[i], v[r]);                          // put pivot in its final place
    return i;
}
void quickSortHelper(vector<int>& v, int l, int r) {
    if (l >= r) return;
    int p = partition(v, l, r);                // pivot is now at index p
    quickSortHelper(v, l, p - 1);              // sort left of pivot
    quickSortHelper(v, p + 1, r);              // sort right of pivot
}
void quickSort(vector<int> v) {
    quickSortHelper(v, 0, v.size() - 1);
    display("Quick    ", v);
}

/* ===================== 6. HEAP SORT =====================
   Idea : build a max-heap (biggest on top). Swap the top with
          the last element, shrink the heap, fix it. Repeat.
   Time : O(n log n) always   Space: O(1)   Stable: No
   Use  : need guaranteed O(n log n) with no extra memory         */
void heapify(vector<int>& v, int n, int i) {   // push v[i] down to its right place
    int largest = i;
    int left  = 2 * i + 1;
    int right = 2 * i + 2;
    if (left  < n && v[left]  > v[largest]) largest = left;
    if (right < n && v[right] > v[largest]) largest = right;
    if (largest != i) {                        // a child is bigger -> swap and continue
        swap(v[i], v[largest]);
        heapify(v, n, largest);
    }
}
void heapSort(vector<int> v) {
    int n = v.size();
    for (int i = n / 2 - 1; i >= 0; i--)       // step 1: build max-heap
        heapify(v, n, i);
    for (int i = n - 1; i > 0; i--) {          // step 2: extract max one by one
        swap(v[0], v[i]);                      // biggest goes to the end
        heapify(v, i, 0);                      // fix heap (size is now i)
    }
    display("Heap     ", v);
}

/* ===================== 7. COUNTING SORT =====================
   Idea : count how many times each number appears,
          then rebuild the array from the counts.
   Time : O(n + k)  (k = max - min + 1)   Space: O(n + k)   Stable: Yes
   Use  : integers in a SMALL range (ages, marks, letters)        */
void countingSort(vector<int> v) {
    int n = v.size();
    int minVal = *min_element(v.begin(), v.end());
    int maxVal = *max_element(v.begin(), v.end());
    int range = maxVal - minVal + 1;           // +1 because both ends are included

    vector<int> count(range, 0);
    for (int x : v)
        count[x - minVal]++;                   // count each number

    for (int i = 1; i < range; i++)
        count[i] += count[i - 1];              // prefix sum = last position of each number

    vector<int> ans(n);
    for (int i = n - 1; i >= 0; i--) {         // go right to left to stay stable
        count[v[i] - minVal]--;                // take one position
        ans[count[v[i] - minVal]] = v[i];      // place the value there
    }
    display("Counting ", ans);
}

/* ===================== 8. RADIX SORT =====================
   Idea : sort by last digit, then tens digit, then hundreds...
          Each digit pass uses a stable counting sort.
   Time : O(d * (n + 10))  (d = number of digits)   Space: O(n)   Stable: Yes
   Use  : big integers with few digits (IDs, phone numbers)
   Note : this version works for non-negative numbers only        */
void countByDigit(vector<int>& v, int exp) {  // exp = 1, 10, 100, ...
    int n = v.size();
    vector<int> count(10, 0), out(n);

    for (int x : v)
        count[(x / exp) % 10]++;               // count each digit 0..9
    for (int i = 1; i < 10; i++)
        count[i] += count[i - 1];              // prefix sum
    for (int i = n - 1; i >= 0; i--) {         // right to left = stable
        int digit = (v[i] / exp) % 10;
        count[digit]--;
        out[count[digit]] = v[i];
    }
    v = out;
}
void radixSort(vector<int> v) {
    int maxVal = *max_element(v.begin(), v.end());
    for (int exp = 1; maxVal / exp > 0; exp *= 10)   // one pass per digit
        countByDigit(v, exp);
    display("Radix    ", v);
}

/* ===================== MAIN ===================== */
int main() {
    vector<int> v = {2, 4, 5, 7, 2, 2, 3, 4, 1, 5};
    display("Input    ", v);

    bubbleSort(v);
    selectionSort(v);
    insertionSort(v);
    mergeSort(v);
    quickSort(v);
    heapSort(v);
    countingSort(v);
    radixSort(v);

    sort(v.begin(), v.end());                  // C++ built-in (introsort)
    display("std::sort", v);

    return 0;
}


// ┌─────────────┬──────────────────┬────────┬────────┬─────────────────────────────────────────────────────────────┐
// │    Sort     │       Time       │ Space  │ Stable │                          Use when                           │
// ├─────────────┼──────────────────┼────────┼────────┼─────────────────────────────────────────────────────────────┤
// │ Quick sort  │ avg O(n log n),  │ O(log  │ No     │ General-purpose, in-memory, fastest in practice (std::sort  │
// │             │ worst O(n²)      │ n)     │        │ is introsort, which avoids the worst case)                  │
// ├─────────────┼──────────────────┼────────┼────────┼─────────────────────────────────────────────────────────────┤
// │ Merge sort  │ O(n log n)       │ O(n)   │ Yes    │ You need stability, linked lists, or external sorting (data │
// │             │ always           │        │        │  too big for RAM) (std::stable_sort)                        │
// ├─────────────┼──────────────────┼────────┼────────┼─────────────────────────────────────────────────────────────┤
// │ Heap sort   │ O(n log n)       │ O(1)   │ No     │ You need guaranteed O(n log n) with no extra memory         │
// │             │ always           │        │        │                                                             │
// ├─────────────┼──────────────────┼────────┼────────┼─────────────────────────────────────────────────────────────┤
// │ Insertion   │ O(n²), O(n) if   │ O(1)   │ Yes    │ Tiny arrays (<~20) or nearly sorted data                    │
// │ sort        │ nearly sorted    │        │        │                                                             │
// ├─────────────┼──────────────────┼────────┼────────┼─────────────────────────────────────────────────────────────┤
// │ Selection   │ O(n²)            │ O(1)   │ No     │ Almost never, except when swaps are very costly             │
// │ sort        │                  │        │        │                                                             │
// ├─────────────┼──────────────────┼────────┼────────┼─────────────────────────────────────────────────────────────┤
// │ Bubble sort │ O(n²)            │ O(1)   │ Yes    │ Teaching only                                               │
// └─────────────┴──────────────────┴────────┴────────┴─────────────────────────────────────────────────────────────┘

// Quick decision guide

// 1. Small n (< ~20)? Use insertion sort.
// 2. Integers in a small range (k ≈ n)? Use counting sort.
// 3. Integers with a big range but few digits? Use radix sort.
// 4. Need stability or a linked list? Use merge sort.
// 5. Need O(1) space with a guaranteed bound? Use heap sort.
// 6. Anything else, such as interviews or competitive programming? Use std::sort.