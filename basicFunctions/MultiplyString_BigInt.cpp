#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    string multiply(string num1, string num2) {
        if(num1 == "0" || num2 == "0"){
            return "0";
        }

        vector<int> result(num1.size() + num2.size(), 0);
        for(int i = num2.size() - 1 ; i >= 0; i--) {
            for(int j = num1.size() - 1; j >= 0; j--) {
                int n1 = (num1[j] - '0');
                int n2 = (num2[i] - '0');

                int mul = n1 * n2;

                int carry = i + j;
                int curr = i + j + 1;

                int sum = mul + result[curr];

                result[curr] = sum % 10;
                result[carry] += sum / 10;
            }
        }

        string s = "";
        for(int i : result){
           if(!(s.empty() && i == 0)){
             s += to_string(i);
           }
        }

        return s;
    }
};

int main() {
    Solution sol;

    string num1, num2;
    cout << "Enter first large number: ";
    cin >> num1;

    cout << "Enter second large number: ";
    cin >> num2;

    string result = sol.multiply(num1, num2);
    cout << "Product: " << result << endl;

    return 0;
}
