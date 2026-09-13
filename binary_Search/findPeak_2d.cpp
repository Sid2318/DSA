#include <bits/stdc++.h>
using namespace std;

// ---------- Single Peak Version ----------
class SolutionSingle {
public:
    vector<int> findPeakGrid(vector<vector<int>>& mat) {
        int n = mat.size();
        int m = mat[0].size();

        int low = 0;
        int high = m - 1;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            // find row index with maximum element in column mid
            int maxRow = 0;
            for (int i = 1; i < n; i++) {
                if (mat[i][mid] > mat[maxRow][mid]) {
                    maxRow = i;
                }
            }

            int left = (mid - 1 >= 0) ? mat[maxRow][mid - 1] : -1;
            int right = (mid + 1 < m) ? mat[maxRow][mid + 1] : -1;

            if (mat[maxRow][mid] > left && mat[maxRow][mid] > right) {
                return {maxRow, mid};
            } else if (mat[maxRow][mid] < left) {
                high = mid - 1; // go left
            } else {
                low = mid + 1; // go right
            }
        }
        return {-1, -1};
    }
};

// ---------- Multiple Peaks Version ----------
class SolutionMulti {
public:
    vector<int> findPeakGrid(vector<vector<int>>& mat) {
        int row = mat.size();
        int col = mat[0].size();

        // Pad on all sides with -1
        vector<vector<int>> m(row + 2, vector<int>(col + 2, -1));
        for (int r = 1; r <= row; r++) {
            for (int c = 1; c <= col; c++) {
                m[r][c] = mat[r - 1][c - 1];
            }
        }

        int s = 0;
        int e = row * col - 1;

        int midr, midc, mid;
        while (s <= e) {
            mid = s + (e - s) / 2;
            midr = mid / col + 1;  // shift by +1 because of padding
            midc = mid % col + 1;

            if (m[midr][midc] > m[midr + 1][midc] &&
                m[midr][midc] > m[midr - 1][midc] &&
                m[midr][midc] > m[midr][midc + 1] &&
                m[midr][midc] > m[midr][midc - 1]) {
                return {midr - 1, midc - 1}; // shift back to original indices
            }

            if (m[midr][midc] < m[midr + 1][midc] ||
                m[midr][midc] < m[midr][midc + 1]) {
                s = mid + 1;
            } else {
                e = mid - 1;
            }
        }

        return {-1, -1}; // shouldn't reach here
    }
};

// ---------- Main Function ----------
int main() {
    // Example matrix
    vector<vector<int>> mat = {
        {15, 8, 10, 10},
        {14, 13, 12, 11},
        {15, 9, 11, 21},
        {16, 17, 19, 20}
    };

    cout << "Matrix:" << endl;
    for (auto &row : mat) {
        for (auto &val : row) cout << val << " ";
        cout << endl;
    }

    // Test single peak finder
    SolutionSingle s1;
    vector<int> peak1 = s1.findPeakGrid(mat);
    cout << "\nSingle Peak Found at: (" << peak1[0] << ", " << peak1[1] << ")"
         << " = " << mat[peak1[0]][peak1[1]] << endl;

    // Test multiple peaks finder
    SolutionMulti s2;
    vector<int> peak2 = s2.findPeakGrid(mat);
    cout << "Multi Peak Found at: (" << peak2[0] << ", " << peak2[1] << ")"
         << " = " << mat[peak2[0]][peak2[1]] << endl;

    return 0;
}
