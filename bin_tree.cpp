#include <iostream>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;

    Node(int k) : key(k), left(nullptr), right(nullptr) {}
};

// 1. Insert a key (returns updated root)
Node* insert(Node* root, int key) {
    if (!root) return new Node(key);

    if (key < root->key) {
        root->left = insert(root->left, key);
    } else if (key > root->key) {
        root->right = insert(root->right, key);
    }
    // Equal keys ignored (no duplicates)
    return root;
}

// 2. Search for a key (returns pointer to node or nullptr)
Node* search(Node* root, int key) {
    if (!root || root->key == key)
        return root;

    if (key < root->key)
        return search(root->left, key);
    return search(root->right, key);
}

// 3. Find minimum node (leftmost leaf — used for inorder successor)
Node* minValueNode(Node* node) {
    Node* curr = node;
    while (curr && curr->left)
        curr = curr->left;
    return curr;
}

// 4. Find maximum node (rightmost leaf)
Node* maxValueNode(Node* node) {
    Node* curr = node;
    while (curr && curr->right)
        curr = curr->right;
    return curr;
}

// 5. Delete a node (all 3 cases)
/*
+--------+----------------------+------------------------------------------------------+
| Case   | Children             | Action                                               |
+--------+----------------------+------------------------------------------------------+
| Case 1 | 0 (Leaf node)        | Delete node and return nullptr                       |
| Case 2 | 1 (Left or Right)    | Replace node with its only child and delete old node |
| Case 3 | 2 (Both children)    | Copy inorder successor (min of right subtree) into   |
|        |                      | root->key, then recursively delete that successor    |
+--------+----------------------+------------------------------------------------------+
*/
Node* deleteNode(Node* root, int key) {
    if (!root) return root;

    // Traverse to find the node
    if (key < root->key) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->key) {
        root->right = deleteNode(root->right, key);
    } else {
        // Node found — Case 1 (0 children) & Case 2 (1 child)
        if (!root->left) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Case 3 (2 children): swap with inorder successor
        Node* temp = minValueNode(root->right);
        root->key = temp->key;
        root->right = deleteNode(root->right, temp->key);
    }
    return root;
}

// 6. Traversals
// Inorder (Left -> Root -> Right) => Always prints BST in sorted ascending order
void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

// Preorder (Root -> Left -> Right)
void preorder(Node* root) {
    if (!root) return;
    cout << root->key << " ";
    preorder(root->left);
    preorder(root->right);
}

// Postorder (Left -> Right -> Root)
void postorder(Node* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->key << " ";
}

int main() {
    Node* root = nullptr;

    // Exact tree from Lab 08 Practice Problem
    int vals[] = {5, 3, 7, 2, 4, 6, 8};
    for (int v : vals) {
        root = insert(root, v);
    }

    cout << "Inorder (sorted): ";
    inorder(root);
    cout << "\nPreorder: ";
    preorder(root);
    cout << "\nPostorder: ";
    postorder(root);
    cout << "\n";

    // Search test
    int target = 4;
    cout << "Search " << target << ": " << (search(root, target) ? "Found" : "Not Found") << "\n";

    // Min / Max
    cout << "Min: " << minValueNode(root)->key << ", Max: " << maxValueNode(root)->key << "\n";

    // Delete tests (Case 1: leaf, Case 3: 2 children)
    root = deleteNode(root, 2);
    cout << "After deleting 2 (leaf): ";
    inorder(root);
    cout << "\n";

    root = deleteNode(root, 5);
    cout << "After deleting 5 (root, 2 children): ";
    inorder(root);
    cout << "\n";

    return 0;
}
