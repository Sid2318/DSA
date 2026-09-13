#include <bits/stdc++.h>
using namespace std;

/* ---------- Tree Node ---------- */
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) {
        val = x;
        left = right = NULL;
    }
};

/* ---------- 1. CHECK BALANCED TREE ---------- */
int height(TreeNode* root) {
    if(!root) return 0;

    int lh = height(root->left);
    int rh = height(root->right);

    if(lh == -1 || rh == -1) return -1;
    if(abs(lh - rh) > 1) return -1;

    return 1 + max(lh, rh);
}

bool isBalanced(TreeNode* root) {
    return height(root) != -1;
}

/* ---------- 2. CHECK SYMMETRIC TREE ---------- */
bool isMirror(TreeNode* a, TreeNode* b) {
    if(!a && !b) return true;
    if(!a || !b) return false;

    return (a->val == b->val) &&
           isMirror(a->left, b->right) &&
           isMirror(a->right, b->left);
}

bool isSymmetric(TreeNode* root) {
    if(!root) return true;
    return isMirror(root->left, root->right);
}

/* ---------- 3. CHECK IDENTICAL TREES ---------- */
bool isIdentical(TreeNode* a, TreeNode* b) {
    if(!a && !b) return true;
    if(!a || !b) return false;

    return (a->val == b->val) &&
           isIdentical(a->left, b->left) &&
           isIdentical(a->right, b->right);
}

/* ---------- 4. CHECK MIRROR TREE ---------- */
bool areMirror(TreeNode* a, TreeNode* b) {
    if(!a && !b) return true;
    if(!a || !b) return false;

    return (a->val == b->val) &&
           areMirror(a->left, b->right) &&
           areMirror(a->right, b->left);
}

/* ---------- 5. CHECK COMPLETE BINARY TREE ---------- */
bool isComplete(TreeNode* root) {
    if(!root) return true;

    queue<TreeNode*> q;
    q.push(root);

    bool nullFound = false;

    while(!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();

        if(!cur) {
            nullFound = true;
        } else {
            if(nullFound) return false;
            q.push(cur->left);
            q.push(cur->right);
        }
    }
    return true;
}

/* ---------- 6. CHECK FULL BINARY TREE ---------- */
bool isFull(TreeNode* root) {
    if(!root) return true;

    if(!root->left && !root->right)
        return true;

    if(root->left && root->right)
        return isFull(root->left) && isFull(root->right);

    return false;
}

/* ---------- MAIN ---------- */
int main() {

    /*
            1
          /   \
         2     2
        / \   / \
       3   4 4   3
    */

    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(2);
    root->left->left = new TreeNode(3);
    root->left->right = new TreeNode(4);
    root->right->left = new TreeNode(4);
    root->right->right = new TreeNode(3);

    cout << "Balanced Tree: " << (isBalanced(root) ? "Yes" : "No") << endl;
    cout << "Symmetric Tree: " << (isSymmetric(root) ? "Yes" : "No") << endl;
    cout << "Complete Tree: " << (isComplete(root) ? "Yes" : "No") << endl;
    cout << "Full Tree: " << (isFull(root) ? "Yes" : "No") << endl;

    // Identical check (same tree)
    cout << "Identical Tree: " 
         << (isIdentical(root, root) ? "Yes" : "No") << endl;

    return 0;
}
