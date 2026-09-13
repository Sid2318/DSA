#include <bits/stdc++.h>
using namespace std;

int main()
{

    // ===============================
    // 1️⃣ BITSET DEMO
    // ===============================
    int num = 13; // 13 = 1101
    bitset<8> b(num);

    cout << "Bitset of 13 (8 bits): " << b << "\n";
    cout << "Count of set bits: " << b.count() << "\n";
    cout << "Is bit 2 set? " << b.test(2) << "\n";

    b.flip(1); // toggle bit 1
    cout << "After flipping bit 1: " << b << "\n\n";

    // ===============================
    // 2️⃣ BUILT-IN FUNCTIONS
    // ===============================
    cout << "Using built-in functions\n";
    cout << "Popcount of 13: " << __builtin_popcount(num) << "\n";
    cout << "Leading zeros of 13: " << __builtin_clz(num) << "\n";
    cout << "Trailing zeros of 13: " << __builtin_ctz(num) << "\n";
    cout << "Parity of 13: " << __builtin_parity(num) << "\n\n";

    // ===============================
    // 3️⃣ BITWISE OPERATORS
    // ===============================
    int a = 5, c = 3; // 5=101, 3=011
    cout << "a & c = " << (a & c) << "\n";
    cout << "a | c = " << (a | c) << "\n";
    cout << "a ^ c = " << (a ^ c) << "\n";
    cout << "a << 1 = " << (a << 1) << "\n";
    cout << "a >> 1 = " << (a >> 1) << "\n\n";

    // ===============================
    // 4️⃣ VECTOR<bool>
    // ===============================
    vector<bool> vb(5);
    vb[1] = 1;
    vb[3] = 1;

    cout << "vector<bool> values: ";
    for (bool x : vb)
        cout << x << " ";
    cout << "\n\n";

    // ===============================
    // 5️⃣ SUBSET GENERATION (BITMASK)
    // ===============================
    vector<int> arr = {1, 2, 3};
    int n = arr.size();

    cout << "All subsets:\n";
    for (int mask = 0; mask < (1 << n); mask++)
    {
        cout << "{ ";
        for (int i = 0; i < n; i++)
        {
            if (mask & (1 << i))
                cout << arr[i] << " ";
        }
        cout << "}\n";
    }

    return 0;
}

// ⏱️ Time & Space Complexity (Bitwise + STL)
// Operation   / Tool	Example	Time Complexity	Space Complexity
// bitset<N> creation	bitset<8> b(num)	O(N)	O(N)
// bitset::count()	b.count()	O(N)	O(1)
// bitset::set / reset / flip	b.flip(i)	O(1)	O(1)
// bitset::test(i)	b.test(i)	O(1)	O(1)
// __builtin_popcount(x)	popcount	O(1)	O(1)
// __builtin_clz(x)	leading zeros	O(1)	O(1)
// __builtin_ctz(x)	trailing zeros	O(1)	O(1)
// __builtin_parity(x)	parity	O(1)	O(1)
// Bitwise AND/OR/XOR	a & b	O(1)	O(1)
// Left / Right shift	a << 1	O(1)	O(1)
// vector<bool> access	vb[i]	O(1)	O(N)
// Insert bitmask	mask = (1 << i)	O(1)	O(1)
// Subset generation	bitmask loop	O(N × 2ᴺ)	O(1)