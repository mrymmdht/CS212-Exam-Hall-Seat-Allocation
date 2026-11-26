// ============================================================
// BST.h  -  Member 4
// Binary Search Tree of students, key = student id (unique).
// Duplicate ids are rejected.  Insert / Search / Delete:
// average O(log n), worst case O(n) (unbalanced tree).
// Traversals (inorder / preorder / postorder): O(n).
// ============================================================
#pragma once
#include "Models.h"

struct TreeNode {
    Student data;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* treeRoot = NULL;
int treeCount = 0;

bool bstIsEmpty() { return treeRoot == NULL; }
int bstSize() { return treeCount; }

TreeNode* newTreeNode(Student s) {
    TreeNode* n = new TreeNode;
    n->data = s;
    n->left = n->right = NULL;
    return n;
}

// ---------- Insert (recursive) ----------
TreeNode* insertNode(TreeNode* node, Student s, bool& ok) {
    if (node == NULL) { ok = true; return newTreeNode(s); }
    if (s.id < node->data.id) node->left = insertNode(node->left, s, ok);
    else if (s.id > node->data.id) node->right = insertNode(node->right, s, ok);
    else ok = false;                          // duplicate key
    return node;
}

bool bstInsert(Student s) {
    bool ok = false;
    treeRoot = insertNode(treeRoot, s, ok);
    if (ok) treeCount++;
    return ok;
}

// ---------- Search (iterative) ----------
// returns a pointer to the stored record so it can be updated in place
Student* bstSearch(int id) {
    TreeNode* cur = treeRoot;
    while (cur != NULL) {
        if (id == cur->data.id) return &cur->data;
        if (id < cur->data.id) cur = cur->left;
        else cur = cur->right;
    }
    return NULL;
}

// ---------- Delete ----------
TreeNode* findMin(TreeNode* node) {
    while (node->left != NULL) node = node->left;
    return node;
}

TreeNode* deleteNode(TreeNode* node, int id, bool& ok) {
    if (node == NULL) return NULL;
    if (id < node->data.id) node->left = deleteNode(node->left, id, ok);
    else if (id > node->data.id) node->right = deleteNode(node->right, id, ok);
    else {
        ok = true;
        if (node->left == NULL) {             // 0 children or only right child
            TreeNode* r = node->right;
            delete node;
            return r;
        }
        if (node->right == NULL) {            // only left child
            TreeNode* l = node->left;
            delete node;
            return l;
        }
        TreeNode* succ = findMin(node->right);   // 2 children: use inorder successor
        node->data = succ->data;
        bool dummy = false;
        node->right = deleteNode(node->right, succ->data.id, dummy);
    }
    return node;
}

bool bstDelete(int id) {
    bool ok = false;
    treeRoot = deleteNode(treeRoot, id, ok);
    if (ok) treeCount--;
    return ok;
}

// ---------- Traversals ----------
void inorder(TreeNode* n)   { if (n == NULL) return; inorder(n->left);  printStudent(n->data); inorder(n->right); }
void preorder(TreeNode* n)  { if (n == NULL) return; printStudent(n->data); preorder(n->left);  preorder(n->right); }
void postorder(TreeNode* n) { if (n == NULL) return; postorder(n->left); postorder(n->right); printStudent(n->data); }

void bstInorder()   { if (bstIsEmpty()) cout << "  (no students)" << endl; else inorder(treeRoot); }
void bstPreorder()  { if (bstIsEmpty()) cout << "  (no students)" << endl; else preorder(treeRoot); }
void bstPostorder() { if (bstIsEmpty()) cout << "  (no students)" << endl; else postorder(treeRoot); }

int getHeight(TreeNode* n) {
    if (n == NULL) return 0;
    int l = getHeight(n->left), r = getHeight(n->right);
    return 1 + (l > r ? l : r);
}
int bstHeight() { return getHeight(treeRoot); }
