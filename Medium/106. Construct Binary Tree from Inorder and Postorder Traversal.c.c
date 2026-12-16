#include <stdlib.h>

// struct TreeNode {
//     int val;
//     struct TreeNode *left;
//     struct TreeNode *right;
// };

#define VAL_OFFSET 3000
#define MAP_SIZE 6001

static struct TreeNode* newNode(int val) {
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    node->val = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

static struct TreeNode* buildFromPost(
    int* postorder,
    int* postIdx,
    int left,
    int right,
    const int* inorderMap
) {
    if (left > right) return NULL;

    int rootVal = postorder[*postIdx];
    (*postIdx)--;

    struct TreeNode* root = newNode(rootVal);
    int mid = inorderMap[rootVal + VAL_OFFSET];

    // Right subtree first because postorder reads from the end: [..., right, left, root]
    root->right = buildFromPost(postorder, postIdx, mid + 1, right, inorderMap);
    root->left = buildFromPost(postorder, postIdx, left, mid - 1, inorderMap);
    return root;
}

struct TreeNode* buildTree(int* inorder, int inorderSize, int* postorder, int postorderSize) {
    if (!inorder || !postorder || inorderSize <= 0 || postorderSize <= 0) return NULL;

    int inorderMap[MAP_SIZE];
    for (int i = 0; i < inorderSize; i++) {
        inorderMap[inorder[i] + VAL_OFFSET] = i;
    }

    int postIdx = postorderSize - 1;
    return buildFromPost(postorder, &postIdx, 0, inorderSize - 1, inorderMap);
}