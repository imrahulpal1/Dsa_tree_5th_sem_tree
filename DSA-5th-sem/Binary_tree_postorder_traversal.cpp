#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x): val(x), left(NULL), right(NULL) {}
};

class Solution {
public:
    void postorder(TreeNode* root, vector<int>& ans) {
        if (root == NULL) return;
        postorder(root->left, ans);
        postorder(root->right, ans);
        ans.push_back(root->val);
    }

    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> ans;
        postorder(root, ans);
        return ans;
    }
};

// Function to build tree from level-order input
TreeNode* buildTree(vector<int>& v) {
    if (v.empty() || v[0] == -1) return NULL;
    TreeNode* root = new TreeNode(v[0]);
    queue<TreeNode*> q;
    q.push(root);
    int i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* cur = q.front(); q.pop();

        if (v[i] != -1) {
            cur->left = new TreeNode(v[i]);
            q.push(cur->left);
        }
        i++;

        if (i < v.size() && v[i] != -1) {
            cur->right = new TreeNode(v[i]);
            q.push(cur->right);
        }
        i++;
    }
    return root;
}

int main() {
    int n;
    cout << "Enter number of nodes: ";
    cin >> n;

    vector<int> v(n);
    cout << "Enter nodes in level order (-1 for NULL): ";
    for (int i = 0; i < n; i++) cin >> v[i];

    TreeNode* root = buildTree(v);

    Solution s;
    vector<int> res = s.postorderTraversal(root);

    cout << "Postorder Traversal: ";
    for (int x : res) cout << x << " ";
    cout << endl;

    return 0;
}
