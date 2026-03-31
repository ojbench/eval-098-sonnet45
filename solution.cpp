#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class BST {
private:
    TreeNode* root;

    // Insert a node into BST
    TreeNode* insert(TreeNode* node, int val) {
        if (node == nullptr) {
            return new TreeNode(val);
        }
        if (val < node->val) {
            node->left = insert(node->left, val);
        } else if (val > node->val) {
            node->right = insert(node->right, val);
        }
        return node;
    }

    // Reverse inorder traversal (right -> root -> left) to get kth largest
    void reverseInorder(TreeNode* node, int& cnt, int& result) {
        if (node == nullptr || cnt == 0) {
            return;
        }

        // Visit right subtree first (larger values)
        reverseInorder(node->right, cnt, result);

        // Visit current node
        cnt--;
        if (cnt == 0) {
            result = node->val;
            return;
        }

        // Visit left subtree (smaller values)
        reverseInorder(node->left, cnt, result);
    }

    void deleteTree(TreeNode* node) {
        if (node == nullptr) return;
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}

    ~BST() {
        deleteTree(root);
    }

    void insertValue(int val) {
        root = insert(root, val);
    }

    int findKthLargest(int k) {
        int cnt = k;
        int result = -1;
        reverseInorder(root, cnt, result);
        return result;
    }
};

int main() {
    BST bst;

    // Read 7 node values
    for (int i = 0; i < 7; i++) {
        int val;
        cin >> val;
        bst.insertValue(val);
    }

    // Read cnt (which kth largest to find)
    int cnt;
    cin >> cnt;

    // Find and output the cnt-th largest value
    int result = bst.findKthLargest(cnt);
    cout << result << endl;

    return 0;
}
