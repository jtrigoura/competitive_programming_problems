#include "leetcode.h"

static bool isSameTree(const struct TreeNode *a, const struct TreeNode *b) {
    if (!a || !b) return a == b;
    return a->val == b->val && isSameTree(a->left, b->left) && isSameTree(a->right, b->right);
}

bool isSubtree(const struct TreeNode *root, const struct TreeNode *subRoot) {
    if (!root) return !subRoot;
    return isSameTree(root, subRoot) || isSubtree(root->left, subRoot) || isSubtree(root->right, subRoot);
}
