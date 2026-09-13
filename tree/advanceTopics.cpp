#include <bits/stdc++.h>
using namespace std;

/*
===========================
        TREE STRUCTURE
===========================

        1
       / \
      2   3
     / \   \
    4   5   6
         \
          7
*/

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

/*---------------------------------------------------
  1️⃣ DIAMETER OF TREE
---------------------------------------------------*/
int diameter = 0;

int height(TreeNode* root) {
    if(!root) return 0;

    int lh = height(root->left);
    int rh = height(root->right);

    diameter = max(diameter, lh + rh);
    return 1 + max(lh, rh);
}

/*---------------------------------------------------
  2️⃣ MAX WIDTH OF TREE (LEVEL ORDER)
---------------------------------------------------*/
int maxWidth(TreeNode* root) {
    if(!root) return 0;

    queue<TreeNode*> q;
    q.push(root);
    int ans = 0;

    while(!q.empty()) {
        int sz = q.size();
        ans = max(ans, sz);

        while(sz--) {
            auto node = q.front(); q.pop();
            if(node->left) q.push(node->left);
            if(node->right) q.push(node->right);
        }
    }
    return ans;
}

/*---------------------------------------------------
  3️⃣ DISTANCE BETWEEN TWO NODES
---------------------------------------------------*/
TreeNode* LCA(TreeNode* root, int a, int b) {
    if(!root || root->val == a || root->val == b)
        return root;

    auto l = LCA(root->left, a, b);
    auto r = LCA(root->right, a, b);

    if(l && r) return root;
    return l ? l : r;
}

int findDist(TreeNode* root, int val, int dist) {
    if(!root) return -1;
    if(root->val == val) return dist;

    int l = findDist(root->left, val, dist+1);
    if(l != -1) return l;

    return findDist(root->right, val, dist+1);
}

int distanceBetweenNodes(TreeNode* root, int a, int b) {
    TreeNode* lca = LCA(root, a, b);
    return findDist(lca, a, 0) + findDist(lca, b, 0);
}

/*---------------------------------------------------
  4️⃣ SERIALIZE & DESERIALIZE
---------------------------------------------------*/
void serialize(TreeNode* root, vector<int>& arr) {
    if(!root) {
        arr.push_back(-1);
        return;
    }
    arr.push_back(root->val);
    serialize(root->left, arr);
    serialize(root->right, arr);
}

TreeNode* deserialize(vector<int>& arr, int& i) {
    if(arr[i] == -1) {
        i++;
        return NULL;
    }
    TreeNode* node = new TreeNode(arr[i++]);
    node->left = deserialize(arr, i);
    node->right = deserialize(arr, i);
    return node;
}

/*---------------------------------------------------
  5️⃣ FLATTEN BINARY TREE
---------------------------------------------------*/
void flatten(TreeNode* root) {
    if(!root) return;

    flatten(root->left);
    flatten(root->right);

    TreeNode* temp = root->right;
    root->right = root->left;
    root->left = NULL;

    TreeNode* curr = root;
    while(curr->right)
        curr = curr->right;

    curr->right = temp;
}

/*---------------------------------------------------
  6️⃣ BINARY TREE TO DLL
---------------------------------------------------*/
TreeNode* prevNode = NULL;
TreeNode* headDLL = NULL;

void convertToDLL(TreeNode* root) {
    if(!root) return;

    convertToDLL(root->left);

    if(!prevNode)
        headDLL = root;
    else {
        root->left = prevNode;
        prevNode->right = root;
    }

    prevNode = root;
    convertToDLL(root->right);
}

/*---------------------------------------------------
  7️⃣ BURNING TREE (TIME TO BURN)
---------------------------------------------------*/
int burnTree(TreeNode* root, int target, int& time) {
    if(!root) return 0;

    if(root->val == target) return 1;

    int l = burnTree(root->left, target, time);
    int r = burnTree(root->right, target, time);

    if(l) {
        time = max(time, l);
        return l + 1;
    }
    if(r) {
        time = max(time, r);
        return r + 1;
    }
    return 0;
}

/*---------------------------------------------------
  8️⃣ BST → MIN HEAP
---------------------------------------------------*/
void inorder(TreeNode* root, vector<int>& v) {
    if(!root) return;
    inorder(root->left, v);
    v.push_back(root->val);
    inorder(root->right, v);
}

void preorderFill(TreeNode* root, vector<int>& v, int& idx) {
    if(!root) return;
    root->val = v[idx++];
    preorderFill(root->left, v, idx);
    preorderFill(root->right, v, idx);
}

/*---------------------------------------------------
  9️⃣ KTH LARGEST IN BST
---------------------------------------------------*/
int kthLargest(TreeNode* root, int& k) {
    if(!root) return -1;

    int right = kthLargest(root->right, k);
    if(right != -1) return right;

    k--;
    if(k == 0) return root->val;

    return kthLargest(root->left, k);
}

/*---------------------------------------------------
  🔟 MAIN DRIVER
---------------------------------------------------*/
int main() {
    // Build Tree
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    root->right->right = new TreeNode(6);

    // Diameter
    height(root);
    cout << "Diameter: " << diameter << endl;

    // Width
    cout << "Max Width: " << maxWidth(root) << endl;

    // Distance
    cout << "Distance(4,6): " 
         << distanceBetweenNodes(root,4,6) << endl;

    // Serialize
    vector<int> arr;
    serialize(root, arr);

    // Deserialize
    int idx = 0;
    TreeNode* newRoot = deserialize(arr, idx);

    // Flatten
    flatten(newRoot);

    // Burn Tree
    int time = 0;
    burnTree(root, 5, time);
    cout << "Burn Time: " << time << endl;

    return 0;
}
