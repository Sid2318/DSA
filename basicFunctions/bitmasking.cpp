#include <bits/stdc++.h>
using namespace std;

/*
---------------------------------------------------
FUNCTION: Decimal to Binary
---------------------------------------------------
Idea:
- Repeatedly divide by 2
- Store remainder (0 or 1)
- Reverse at the end
*/
string decimalToBinary(int n) {
    if (n == 0) return "0";

    string binary = "";
    while (n > 0) {
        binary += char('0' + (n % 2));
        n /= 2;
    }
    reverse(binary.begin(), binary.end());
    return binary;
}

/*
---------------------------------------------------
FUNCTION: Binary to Decimal
---------------------------------------------------
Idea:
- Traverse binary string
- Multiply current answer by 2
- Add current bit
*/
int binaryToDecimal(string bin) {
    int decimal = 0;
    for (char bit : bin) {
        decimal = decimal * 2 + (bit - '0');
    }
    return decimal;
}

bool isPowerOf2(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

int main() {

    /*
    ---------------------------------------------------
    BASIC NUMBER
    ---------------------------------------------------
    */
    int n = 5;  // Decimal: 5 → Binary: 0101

    cout << "Number n = " << n << endl;
    cout << "Binary of n: " << decimalToBinary(n) << "\n\n";

    /*
    ---------------------------------------------------
    1️⃣ CHECK i-th BIT
    ---------------------------------------------------
    */
    cout << "1️⃣ CHECK BIT\n";
    cout << "Is bit 0 ON? " << ((n & (1 << 0)) ? "Yes" : "No") << endl;
    cout << "Is bit 1 ON? " << ((n & (1 << 1)) ? "Yes" : "No") << endl;
    cout << "Is bit 2 ON? " << ((n & (1 << 2)) ? "Yes" : "No") << endl;
    cout << endl;

    /*
    ---------------------------------------------------
    2️⃣ SET BIT
    ---------------------------------------------------
    */
    cout << "2️⃣ SET BIT\n";
    int afterSet = n | (1 << 1);
    cout << "After setting bit 1: " << afterSet
         << " (" << decimalToBinary(afterSet) << ")\n\n";

    /*
    ---------------------------------------------------
    3️⃣ CLEAR BIT
    ---------------------------------------------------
    */
    cout << "3️⃣ CLEAR BIT\n";
    int afterClear = n & ~(1 << 2);
    cout << "After clearing bit 2: " << afterClear
         << " (" << decimalToBinary(afterClear) << ")\n\n";

    /*
    ---------------------------------------------------
    4️⃣ TOGGLE BIT
    ---------------------------------------------------
    */
    cout << "4️⃣ TOGGLE BIT\n";
    int afterToggle = n ^ (1 << 0);
    cout << "After toggling bit 0: " << afterToggle
         << " (" << decimalToBinary(afterToggle) << ")\n\n";

    /*
    ---------------------------------------------------
    5️⃣ COUNT SET BITS
    ---------------------------------------------------
    */
    cout << "5️⃣ COUNT SET BITS\n";
    cout << "Set bits in n: " << __builtin_popcount(n) << endl << endl;

    /*
    ---------------------------------------------------
    6️⃣ EVEN / ODD CHECK
    ---------------------------------------------------
    */
    cout << "6️⃣ EVEN / ODD\n";
    cout << "Is n odd? " << ((n & 1) ? "Yes" : "No") << endl << endl;

    /*
    ---------------------------------------------------
    7️⃣ MULTIPLY & DIVIDE BY 2
    ---------------------------------------------------
    */
    cout << "7️⃣ SHIFT OPERATIONS\n";
    cout << "n * 2 = " << (n << 1) << endl;
    cout << "n / 2 = " << (n >> 1) << endl << endl;

    /*
    ---------------------------------------------------
    8️⃣ BINARY → DECIMAL CONVERSION
    ---------------------------------------------------
    */
    string bin = "1010";
    cout << "Binary string: " << bin << endl;
    cout << "Decimal value: " << binaryToDecimal(bin) << endl;

    /*
    ---------------------------------------------------
    QUICK REVISION CHEAT-SHEET:
    ---------------------------------------------------
    Decimal → Binary:
        keep dividing by 2

    Binary → Decimal:
        ans = ans * 2 + bit

    Check bit:
        n & (1 << i)

    Set bit:
        n | (1 << i)

    Clear bit:
        n & ~(1 << i)

    Toggle bit:
        n ^ (1 << i)

    Count bits:
        __builtin_popcount(n)

    Multiply / Divide:
        << , >>
    ---------------------------------------------------
    */

    return 0;
}
