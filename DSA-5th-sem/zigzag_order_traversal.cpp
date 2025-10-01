#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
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

vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
    vector<vector<int>> ans;
    if(root == NULL) return ans;
    queue<TreeNode*> q;
    q.push(root);
    int cntr = 0;
    while(!q.empty()) {
        int sz = q.size();
        vector<int> temp;
        while(sz > 0) {
            sz--;
            TreeNode* f = q.front();
            q.pop();
            temp.push_back(f->val);
            if(f->left) q.push(f->left);
            if(f->right) q.push(f->right);
        }
        if(cntr % 2 == 1) {
            reverse(temp.begin(), temp.end());
        }
        ans.push_back(temp);
        cntr++;
    }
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
    vector<vector<int>> result = zigzagLevelOrder(root);
    for(auto &level : result) {
        for(int x : level) {
            cout << x << " ";
        }
        cout << endl;
    }
    return 0;
}