
#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;

class Tree {
public:
    struct Node {
        int data;
        Node* left;
        Node* right;

        Node(int value) {
            data = value;
            left = right = nullptr;
        }
    };

    Node* root;

    Tree() {
        root = nullptr;
    }

    // Insert a node (BST)
    Node* insert(Node* root, int value) {
        if (root == nullptr)
            return new Node(value);

        if (value < root->data)
            root->left = insert(root->left, value);
        else if (value > root->data)
            root->right = insert(root->right, value);

        return root;
    }

    void insert(int value) {
        root = insert(root, value);
    }

    // Search for a value
    bool search(Node* root, int value) {
        if (root == nullptr)
            return false;

        if (root->data == value)
            return true;

        if (value < root->data)
            return search(root->left, value);

        return search(root->right, value);
    }

    // Inorder traversal
    void inorder(Node* root) {
        if (root == nullptr)
            return;

        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }

    // Approach 1: Recursive DFS
    int maxDepthDFS(Node* root) {
        if (root == nullptr)
            return 0;

        return 1 + max(maxDepthDFS(root->left),
                       maxDepthDFS(root->right));
    }

    // Approach 2: Iterative BFS
    int maxDepthBFS(Node* root) {
        if (root == nullptr)
            return 0;

        queue<Node*> q;
        q.push(root);
        int depth = 0;

        while (!q.empty()) {
            int size = q.size();

            for (int i = 0; i < size; i++) {
                Node* current = q.front();
                q.pop();

                if (current->left)
                    q.push(current->left);

                if (current->right)
                    q.push(current->right);
            }

            depth++;
        }

        return depth;
    }
};

int main() {
    Tree t;

    t.insert(10);
    t.insert(5);
    t.insert(15);
    t.insert(3);
    t.insert(7);
    t.insert(12);
    t.insert(20);

    cout << "Inorder: ";
    t.inorder(t.root);

    cout << "\nDFS Maximum Depth: "
         << t.maxDepthDFS(t.root);

    cout << "\nBFS Maximum Depth: "
         << t.maxDepthBFS(t.root);

    cout << "\nSearch 7: "
         << (t.search(t.root, 7) ? "Found" : "Not Found");

    return 0;
}
