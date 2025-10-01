#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

TreeNode* buildTree(vector<int> &arr) {
    if(arr.empty() || arr[0] == -1) return NULL;
    TreeNode* root = new TreeNode(arr[0]);
    queue<TreeNode*> q;
    q.push(root);
    int i = 1;
    while(!q.empty() && i < arr.size()) {
        TreeNode* curr = q.front();
        q.pop();
        if(i < arr.size() && arr[i] != -1) {
            curr->left = new TreeNode(arr[i]);
            q.push(curr->left);
        }
        i++;
        if(i < arr.size() && arr[i] != -1) {
            curr->right = new TreeNode(arr[i]);
            q.push(curr->right);
        }
        i++;
    }
    return root;
}

void solve(TreeNode* root, int depth, vector<int>& ans) {
    if(!root) return;
    if(depth == ans.size()) {
        ans.push_back(root->val);
    }
    solve(root->right, depth + 1, ans);
    solve(root->left, depth + 1, ans);
}

vector<int> rightSideView(TreeNode* root) {
    vector<int> ans;
    solve(root, 0, ans);
    return ans;
}

int main() {
    int n;
    cin >> n;
    vector<int> arr(n);
    for(int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    TreeNode* root = buildTree(arr);
    vector<int> result = rightSideView(root);
    for(int x : result) {
        cout << x << " ";
    }
    return 0;
}