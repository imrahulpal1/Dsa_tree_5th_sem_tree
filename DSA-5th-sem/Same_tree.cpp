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

bool isSameTree(TreeNode* p, TreeNode* q) {
    if ((p == NULL && q != NULL) || (p != NULL && q == NULL)) return false;
    if (p == NULL && q == NULL) return true;
    return (p->val == q->val) && isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
}

int main() {
    TreeNode* root1 = buildTree();
    TreeNode* root2 = buildTree();
    if (isSameTree(root1, root2)) cout << "1" << endl;
    else cout << "0" << endl;
    return 0;
}