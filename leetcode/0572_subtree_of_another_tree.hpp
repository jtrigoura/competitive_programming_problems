#pragma once
#include "nodes.hpp"

inline bool isSameTree(const TreeNode* a, const TreeNode* b)
{
    if (!a || !b)
        return a == b;
    return a->val == b->val && isSameTree(a->left, b->left) && isSameTree(a->right, b->right);
}

inline bool isSubtree(const TreeNode* root, const TreeNode* subRoot)
{
    if (!root)
        return !subRoot;
    return isSameTree(root, subRoot) || isSubtree(root->left, subRoot) || isSubtree(root->right, subRoot);
}
