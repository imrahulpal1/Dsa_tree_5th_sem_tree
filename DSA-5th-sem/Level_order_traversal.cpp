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

// same solve function jaisa tu ne bheja
vector<vector<int>> solve(vector<vector<int>>& ans, TreeNode* root) {
    if(root == NULL) {
        return ans;
    }
    queue<TreeNode*> q;
    q.push(root);
    while(!q.empty()) {
        int n = q.size();
        vector<int> v;
        while(n--) {
            TreeNode *f = q.front();
            v.push_back(f->val);
            q.pop();

            if(f->left) q.push(f->left);
            if(f->right) q.push(f->right);
        }
        ans.push_back(v);
    }
    return ans;
}

vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> ans;
    solve(ans, root);
    return ans;
}

// build tree from level order input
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

int main() {
    int n;
    cout << "Enter number of nodes (including -1 for NULL): ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter nodes in level order (-1 for NULL): ";
    for(int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    TreeNode* root = buildTree(arr);

    vector<vector<int>> result = levelOrder(root);

    cout << "Level Order Traversal:" << endl;
    for(auto &level : result) {
        for(int x : level) {
            cout << x << " ";
        }
        cout << endl;
    }

    return 0;
}