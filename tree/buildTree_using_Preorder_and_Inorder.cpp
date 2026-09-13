#include <bits/stdc++.h>
using namespace std;

/**
 * Definition for a binary tree node.
 */
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;

    TreeNode(int x) {
        val = x;
        left = NULL;
        right = NULL;
    }
};

class Solution {
public:
    int pre = 0;

    TreeNode* build(int left, int right,
                    vector<int>& preorder,
                    unordered_map<int,int>& mpp) {

        if (left > right || pre >= preorder.size())
            return NULL;

        // Create root from preorder
        TreeNode* root = new TreeNode(preorder[pre++]);

        // Find root position in inorder
        int mid = mpp[root->val];

        // Build left and right subtrees
        root->left  = build(left, mid - 1, preorder, mpp);
        root->right = build(mid + 1, right, preorder, mpp);

        return root;
    }

    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        unordered_map<int,int> mpp;

        for (int i = 0; i < inorder.size(); i++)
            mpp[inorder[i]] = i;

        return build(0, inorder.size() - 1, preorder, mpp);
    }
};

// Helper function: Print inorder traversal
void printInorder(TreeNode* root) {
    if (!root) return;
    printInorder(root->left);
    cout << root->val << " ";
    printInorder(root->right);
}

int main() {
    // Example input
    vector<int> preorder = {3, 9, 20, 15, 7};
    vector<int> inorder  = {9, 3, 15, 20, 7};

    Solution obj;
    TreeNode* root = obj.buildTree(preorder, inorder);

    cout << "Inorder traversal of constructed tree:\n";
    printInorder(root);

    return 0;
}
