#include <bits/stdc++.h>
using namespace std;


/* 
Imabalnce Factor    BF(bal fact)    Shape               Fix 
1 LL                +2              left skewed         right rot
2 RR                -2              right skew          left rot
3 LR                +2              left->right         right_rot(n->left) then left_rot(n)
4 RL                -2              right->left         left_rot(n->right) then left

*/

struct node {
    int key;
    node* left;
    node* right;
    int height;

    node(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

int height(node* n) {
    return (n ? n->height : 0);
}

void update_height(node* n) {
    if (n) n->height = 1 + max(height(n->left), height(n->right));
}

int get_bal_factor(node *n) {
    return n ? height(n->left) - height(n->right) : 0;
}

node* left_rot(node* x) {

    /* 
    x                  y
   / \                / \
  T1  y      -->     x   T3
     / \            / \
    T2  T3         T1  T2

    */
    node* y = x->right;
    node* t2 = y->left;

    // rotate
    y->left = x;
    x->right = t2;

    // update height foir both
    update_height(x); update_height(y);
    return y;

}


node* right_rot(node* y) {
    /*
      y                x
     / \              / \
    x   T3    -->    T1  y
   / \                  / \
  T1  T2               T2  T3

    */

    node*x = y->left;
    node*t2 = x->right;

    x->right = y;
    y->left = t2;

    update_height(y); update_height(x);

    return x;
}

node* insert(node* n, int key) {
    // std bst insertion
    if (!n) return new node(key);

    if (n->key > key) {
        n->right = insert(n->right, key);
    } else if (n->key < key) {
        n->left = insert(n->left, key);
    } else {
        return n;
    }

    // update heightof this node 
    update_height(n);

    // balance factor
    int bf = get_bal_factor(n);


    /*
+------+--------------+--------------------------+----------------------------------------+
| Case | Balance (bf) | Key Condition            | Action / Rotation                      |
+------+--------------+--------------------------+----------------------------------------+
| LL   | bf > 1       | key < node->left->key    | return rightRotate(node);              |
| RR   | bf < -1      | key > node->right->key   | return leftRotate(node);               |
| LR   | bf > 1       | key > node->left->key    | node->left = leftRotate(node->left);   |
|      |              |                          | return rightRotate(node);              |
| RL   | bf < -1      | key < node->right->key   | node->right = rightRotate(node->right);|
|      |              |                          | return leftRotate(node);               |
+------+--------------+--------------------------+----------------------------------------+
*/


    // rebal 

    // LL rot
    if (bf > 1 && key < n->left->key) {
        return right_rot(n);
    } 
    // RR rotate
    if (bf < -1 && key > n->right->key) {
        return left_rot(n);
    }

    // LR (Left child is right heavy)
    if (bf > 1 && key > n->left->key) {
        n->left = left_rot(n->left);
        return right_rot(n);
    } 

    // RL (Right child is left heavy)
    if (bf < -1 && key < n->right->key) {
        n->right  = right_rot(n->right);
        return left_rot(n);
    }
    return n;
}

Node* minValueNode(Node* node) {
    Node* curr = node;
    while (curr && curr->left)
        curr = curr->left;
    return curr;
}

Node* deleteNode(Node* root, int key) {
    // 1. Standard BST delete
    if (!root) return root;

    if (key < root->key) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->key) {
        root->right = deleteNode(root->right, key);
    } else {
        // Node found: 0 or 1 child
        if (!root->left || !root->right) {
            Node* temp = root->left ? root->left : root->right;
            if (!temp) {
                delete root;
                return nullptr;
            } else {
                *root = *temp;
                delete temp;
            }
        } else {
            // Node found: 2 children -> replace with inorder successor
            Node* temp = minValueNode(root->right);
            root->key = temp->key;
            root->right = deleteNode(root->right, temp->key);
        }
    }

    // 2. Update height and get balance factor
    updateHeight(root);
    int bf = getBalanceFactor(root);

    /*
    +------+--------------+----------------------------------------+----------------------------------------+
    | Case | Balance (bf) | Child Balance Condition                | Action / Rotation                      |
    +------+--------------+----------------------------------------+----------------------------------------+
    | LL   | bf > 1       | getBalanceFactor(root->left) >= 0      | return rightRotate(root);              |
    | LR   | bf > 1       | getBalanceFactor(root->left) < 0       | root->left = leftRotate(root->left);   |
    |      |              |                                        | return rightRotate(root);              |
    | RR   | bf < -1      | getBalanceFactor(root->right) <= 0     | return leftRotate(root);               |
    | RL   | bf < -1      | getBalanceFactor(root->right) > 0      | root->right = rightRotate(root->right);|
    |      |              |                                        | return leftRotate(root);               |
    +------+--------------+----------------------------------------+----------------------------------------+
    */

    // 3. Rebalance
    // Left-Left (LL)
    if (bf > 1 && getBalanceFactor(root->left) >= 0)
        return rightRotate(root);

    // Left-Right (LR)
    if (bf > 1 && getBalanceFactor(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Right-Right (RR)
    if (bf < -1 && getBalanceFactor(root->right) <= 0)
        return leftRotate(root);

    // Right-Left (RL)
    if (bf < -1 && getBalanceFactor(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

int main() {
    
    return 0;
}
