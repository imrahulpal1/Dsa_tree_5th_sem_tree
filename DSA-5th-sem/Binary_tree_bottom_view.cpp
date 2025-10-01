

#include <iostream>
#include <vector>
#include <queue>
#include <map>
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

vector<int> bottomView(TreeNode* root) {
    vector<int> ans;
    if(!root) return ans;
    map<int,int> mp;
    queue<pair<TreeNode*, int>> q;
    q.push({root, 0});
    while(!q.empty()) {
        auto it = q.front(); q.pop();
        TreeNode* node = it.first;
        int hd = it.second;
        mp[hd] = node->val; 
        if(node->left) q.push({node->left, hd - 1});
        if(node->right) q.push({node->right, hd + 1});
    }
    for(auto &p : mp) ans.push_back(p.second);
    return ans;
}

int main() {
    int n;
    cin >> n;
    vector<int> arr(n);
    for(int i = 0; i < n; i++) cin >> arr[i];
    TreeNode* root = buildTree(arr);
    vector<int> result = bottomView(root);
    for(int x : result) cout << x << " ";
    return 0;
}