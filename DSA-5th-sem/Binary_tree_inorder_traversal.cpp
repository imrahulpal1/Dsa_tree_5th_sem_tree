#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Node {
    int val;
    Node* left;
    Node* right;
    Node(int x): val(x), left(NULL), right(NULL) {}
};

Node* buildTree(vector<int>& v) {
    if (v.empty() || v[0] == -1) return NULL;
    Node* root = new Node(v[0]);
    queue<Node*> q; q.push(root);
    int i = 1;
    while (!q.empty() && i < v.size()) {
        Node* cur = q.front(); q.pop();
        if (v[i] != -1) { cur->left = new Node(v[i]); q.push(cur->left); }
        i++;
        if (i < v.size() && v[i] != -1) { cur->right = new Node(v[i]); q.push(cur->right); }
        i++;
    }
    return root;
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->val << " ";
    inorder(root->right);
}

int main() {
    int n; cin >> n;
    vector<int> v(n);
    for (int i = 0; i < n; i++) cin >> v[i];
    Node* root = buildTree(v);
    inorder(root);
}
