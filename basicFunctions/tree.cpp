#include <bits/stdc++.h>
using namespace std;

/*
-------------------------------------------------
 Tree Node Definition
-------------------------------------------------
*/
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) {
        val = x;
        left = right = NULL;
    }
};

/*
-------------------------------------------------
 Build Tree using Level Order Array
 -1 represents NULL

 Example Tree:
 Input: 1 2 3 4 5 -1 6 -1 -1 7 8
-------------------------------------------------

Time Complexity:  O(N)
Space Complexity: O(N)
*/
TreeNode* buildTreeLevelOrder(vector<int>& nodes) {
    if (nodes.size() == 0 || nodes[0] == -1) return NULL;

    TreeNode* root = new TreeNode(nodes[0]);
    queue<TreeNode*> q;
    q.push(root);

    int i = 1;

    while (!q.empty() && i < nodes.size()) {
        TreeNode* curr = q.front();
        q.pop();

        // Left child
        if (i < nodes.size() && nodes[i] != -1) {
            curr->left = new TreeNode(nodes[i]);
            q.push(curr->left);
        }
        i++;

        // Right child
        if (i < nodes.size() && nodes[i] != -1) {
            curr->right = new TreeNode(nodes[i]);
            q.push(curr->right);
        }
        i++;
    }

    return root;
}

/*
-------------------------------------------------
 Inorder Traversal (Left → Root → Right)

 Time Complexity:  O(N)
 Space Complexity: O(H)
-------------------------------------------------
*/
void inorder(TreeNode* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->val << " ";
    inorder(root->right);
}

/*
-------------------------------------------------
 Preorder Traversal (Root → Left → Right)

 Time Complexity:  O(N)
 Space Complexity: O(H)
-------------------------------------------------
*/
void preorder(TreeNode* root) {
    if (!root) return;
    cout << root->val << " ";
    preorder(root->left);
    preorder(root->right);
}

/*
-------------------------------------------------
 Postorder Traversal (Left → Right → Root)

 Time Complexity:  O(N)
 Space Complexity: O(H)
-------------------------------------------------
*/
void postorder(TreeNode* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->val << " ";
}

/*
-------------------------------------------------
 Level Order Traversal (BFS)

 Time Complexity:  O(N)
 Space Complexity: O(N)
-------------------------------------------------
*/
void levelOrder(TreeNode* root) {
    if (!root) return;

    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        TreeNode* curr = q.front();
        q.pop();

        cout << curr->val << " ";

        if (curr->left) q.push(curr->left);
        if (curr->right) q.push(curr->right);
    }
}

/*
-------------------------------------------------
 Height of Tree

 Time Complexity:  O(N)
 Space Complexity: O(H)
-------------------------------------------------
*/
int height(TreeNode* root) {
    if (!root) return 0;
    return 1 + max(height(root->left), height(root->right));
}

/*
-------------------------------------------------
 Count Total Nodes

 Time Complexity:  O(N)
 Space Complexity: O(H)
-------------------------------------------------
*/
int countNodes(TreeNode* root) {
    if (!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

/*
-------------------------------------------------
 Check if Tree is Balanced

 Time Complexity:  O(N)
 Space Complexity: O(H)
-------------------------------------------------
*/
int checkBalanced(TreeNode* root) {
    if (!root) return 0;

    int lh = checkBalanced(root->left);
    if (lh == -1) return -1;

    int rh = checkBalanced(root->right);
    if (rh == -1) return -1;

    if (abs(lh - rh) > 1) return -1;

    return 1 + max(lh, rh);
}

bool isBalanced(TreeNode* root) {
    return checkBalanced(root) != -1;
}

/*
-------------------------------------------------
 Diameter of Tree

 Time Complexity:  O(N)
 Space Complexity: O(H)
-------------------------------------------------
*/
int diameterAns = 0;

int diameterHeight(TreeNode* root) {
    if (!root) return 0;

    int lh = diameterHeight(root->left);
    int rh = diameterHeight(root->right);

    diameterAns = max(diameterAns, lh + rh);

    return 1 + max(lh, rh);
}

/*
-------------------------------------------------
 Path Sum

 Time Complexity:  O(N)
 Space Complexity: O(H)
-------------------------------------------------
*/
bool hasPathSum(TreeNode* root, int sum) {
    if (!root) return false;

    if (!root->left && !root->right)
        return sum == root->val;

    return hasPathSum(root->left, sum - root->val) ||
           hasPathSum(root->right, sum - root->val);
}

/*
-------------------------------------------------
 MAIN FUNCTION (Ready-made input)
-------------------------------------------------
*/
int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // Ready-made level order input
    vector<int> nodes = {1, 2, 3, 4, 5, -1, 6, -1, -1, 7, 8};

    TreeNode* root = buildTreeLevelOrder(nodes);

    cout << "Inorder Traversal: ";
    inorder(root);

    cout << "\nPreorder Traversal: ";
    preorder(root);

    cout << "\nPostorder Traversal: ";
    postorder(root);

    cout << "\nLevel Order Traversal: ";
    levelOrder(root);

    cout << "\nHeight of Tree: " << height(root);
    cout << "\nTotal Nodes: " << countNodes(root);

    cout << "\nIs Balanced: " << (isBalanced(root) ? "Yes" : "No");

    diameterHeight(root);
    cout << "\nDiameter of Tree: " << diameterAns;

    int targetSum = 10;
    cout << "\nHas Path Sum " << targetSum << ": "
         << (hasPathSum(root, targetSum) ? "Yes" : "No");

    return 0;
}
