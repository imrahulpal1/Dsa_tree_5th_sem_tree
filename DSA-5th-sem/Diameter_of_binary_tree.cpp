// Diameter of binary tree


#include <iostream>
#include <queue>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

TreeNode* buildTree() {
    int val;
    cin >> val;
    if (val == -1) return NULL;

    TreeNode* root = new TreeNode(val);
    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        TreeNode* node = q.front();
        q.pop();

        cin >> val;
        if (val != -1) {
            node->left = new TreeNode(val);
            q.push(node->left);
        }

        cin >> val;
        if (val != -1) {
            node->right = new TreeNode(val);
            q.push(node->right);
        }
    }
    return root;
}

int diameter(TreeNode* root, int &ans) {
    if (!root) return 0;
    int left = diameter(root->left, ans);
    int right = diameter(root->right, ans);
    ans = max(ans, left + right);
    return max(left, right) + 1;
}

int diameterOfBinaryTree(TreeNode* root) {
    int ans = 0;
    diameter(root, ans);
    return ans;
}

int main() {
    TreeNode* root = buildTree();
    cout << diameterOfBinaryTree(root) << endl;
    return 0;
}