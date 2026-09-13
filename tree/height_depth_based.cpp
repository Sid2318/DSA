#include <bits/stdc++.h>
using namespace std;

/* ---------------- TREE NODE ---------------- */
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) {
        val = x;
        left = right = NULL;
    }
};

/* --------------------------------------------------
   1️⃣ MAXIMUM DEPTH OF TREE (DFS)
-------------------------------------------------- */
int maxDepth(TreeNode* root) {
    if (root == NULL)
        return 0;

    int left = maxDepth(root->left);
    int right = maxDepth(root->right);

    return 1 + max(left, right);
}

/* --------------------------------------------------
   2️⃣ MINIMUM DEPTH OF TREE
-------------------------------------------------- */
int minDepth(TreeNode* root) {
    if (root == NULL)
        return 0;

    // If one side is NULL, go to the other
    if (!root->left) return 1 + minDepth(root->right);
    if (!root->right) return 1 + minDepth(root->left);

    return 1 + min(minDepth(root->left), minDepth(root->right));
}

/* --------------------------------------------------
   3️⃣ HEIGHT OF TREE (Same as max depth)
-------------------------------------------------- */
int height(TreeNode* root) {
    if (!root) return 0;

    return 1 + max(height(root->left),
                    height(root->right));
}

/* --------------------------------------------------
   4️⃣ DIAMETER OF TREE
-------------------------------------------------- */
int diameter = 0;

int heightForDiameter(TreeNode* root) {
    if (!root) return 0;

    int left = heightForDiameter(root->left);
    int right = heightForDiameter(root->right);

    // Update diameter
    diameter = max(diameter, left + right);

    return 1 + max(left, right);
}

/* --------------------------------------------------
   MAIN FUNCTION (TESTING)
-------------------------------------------------- */
int main() {

    /*
            1
          /   \
         2     3
        / \
       4   5
    */

    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    cout << "Max Depth: " << maxDepth(root) << endl;
    cout << "Min Depth: " << minDepth(root) << endl;
    cout << "Height   : " << height(root) << endl;

    heightForDiameter(root);
    cout << "Diameter : " << diameter << endl;

    return 0;
}
