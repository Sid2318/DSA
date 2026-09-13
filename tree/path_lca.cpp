#include <bits/stdc++.h>
using namespace std;

/* ---------------- TREE NODE ---------------- */
struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) {
        val = x;
        left = right = NULL;
    }
};

/*
        SAMPLE TREE USED

                10
               /  \
              5    20
             / \     \
            3   7     30

Root → Leaf paths:
10-5-3
10-5-7
10-20-30
*/

/* ============================================================
   1️⃣ ROOT TO LEAF PATH (Print all paths)
============================================================ */

void printPaths(TreeNode* root, vector<int>& path) {
    if (!root) return;

    path.push_back(root->val);

    // Leaf node
    if (!root->left && !root->right) {
        for (int x : path) cout << x << " ";
        cout << endl;
    }

    printPaths(root->left, path);
    printPaths(root->right, path);

    path.pop_back(); // backtrack
}

/* ============================================================
   2️⃣ PATH SUM EXISTS
============================================================ */

bool hasPathSum(TreeNode* root, int sum) {
    if (!root) return false;

    if (!root->left && !root->right)
        return sum == root->val;

    return hasPathSum(root->left, sum - root->val) ||
           hasPathSum(root->right, sum - root->val);
}

/* ============================================================
   3️⃣ MAXIMUM PATH SUM (Important)
============================================================ */

int maxPath = INT_MIN;

int maxPathSumUtil(TreeNode* root) {
    if (!root) return 0;

    int left = max(0, maxPathSumUtil(root->left));
    int right = max(0, maxPathSumUtil(root->right));

    maxPath = max(maxPath, root->val + left + right);

    return root->val + max(left, right);
}

int maxPathSum(TreeNode* root) {
    maxPath = INT_MIN;
    maxPathSumUtil(root);
    return maxPath;
}

/* ============================================================
   4️⃣ LOWEST COMMON ANCESTOR (Binary Tree)
============================================================ */

TreeNode* LCA(TreeNode* root, int p, int q) {
    if (!root || root->val == p || root->val == q)
        return root;

    TreeNode* left = LCA(root->left, p, q);
    TreeNode* right = LCA(root->right, p, q);

    if (left && right) return root;
    return left ? left : right;
}

/* ============================================================
   5️⃣ LOWEST COMMON ANCESTOR (BST)
============================================================ */

TreeNode* LCA_BST(TreeNode* root, int p, int q) {
    if (!root) return NULL;

    if (p < root->val && q < root->val)
        return LCA_BST(root->left, p, q);
    else if (p > root->val && q > root->val)
        return LCA_BST(root->right, p, q);
    else
        return root;
}

/* ============================================================
   MAIN FUNCTION
============================================================ */

int main() {

    /* Construct Tree */
    TreeNode* root = new TreeNode(10);
    root->left = new TreeNode(5);
    root->right = new TreeNode(20);
    root->left->left = new TreeNode(3);
    root->left->right = new TreeNode(7);
    root->right->right = new TreeNode(30);

    cout << "🔹 Root to Leaf Paths:\n";
    vector<int> path;
    printPaths(root, path);

    cout << "\n🔹 Path Sum Exists (Sum = 18): ";
    cout << (hasPathSum(root, 18) ? "YES" : "NO");

    cout << "\n\n🔹 Maximum Path Sum: ";
    cout << maxPathSum(root);

    cout << "\n\n🔹 LCA of 3 and 7: ";
    cout << LCA(root, 3, 7)->val;

    cout << "\n🔹 LCA in BST of 3 and 30: ";
    cout << LCA_BST(root, 3, 30)->val;

    return 0;
}
