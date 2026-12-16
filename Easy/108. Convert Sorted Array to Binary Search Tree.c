#include <stdlib.h>

// struct TreeNode {
//     int val;
//     struct TreeNode *left;
//     struct TreeNode *right;
// };

static struct TreeNode* createBstNode(int val) {
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    node->val = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

static struct TreeNode* buildBst(int* nums, int left, int right) {
    if (left > right) return NULL;

    int mid = left + (right - left) / 2;
    struct TreeNode* root = createBstNode(nums[mid]);
    root->left = buildBst(nums, left, mid - 1);
    root->right = buildBst(nums, mid + 1, right);
    return root;
}

struct TreeNode* sortedArrayToBST(int* nums, int numsSize) {
    if (!nums || numsSize <= 0) return NULL;
    return buildBst(nums, 0, numsSize - 1);
}