#include <stdbool.h>
#include <stdlib.h>

// struct TreeNode {
//     int val;
//     struct TreeNode *left;
//     struct TreeNode *right;
// };

static void reverseArray(int* arr, int len) {
    int i = 0, j = len - 1;
    while (i < j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
        i++;
        j--;
    }
}

int** zigzagLevelOrder(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    *returnColumnSizes = NULL;
    if (!root) return NULL;

    int cap = 16;
    int** result = (int**)malloc(sizeof(int*) * cap);
    *returnColumnSizes = (int*)malloc(sizeof(int) * cap);

    int qCap = 64, front = 0, rear = 0;
    struct TreeNode** queue = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * qCap);
    queue[rear++] = root;

    bool leftToRight = true;

    while (front < rear) {
        int levelSize = rear - front;

        if (*returnSize == cap) {
            cap *= 2;
            result = (int**)realloc(result, sizeof(int*) * cap);
            *returnColumnSizes = (int*)realloc(*returnColumnSizes, sizeof(int) * cap);
        }

        int* levelVals = (int*)malloc(sizeof(int) * levelSize);
        for (int i = 0; i < levelSize; i++) {
            struct TreeNode* node = queue[front++];
            levelVals[i] = node->val;

            if (node->left || node->right) {
                if (rear + 2 >= qCap) {
                    qCap *= 2;
                    queue = (struct TreeNode**)realloc(queue, sizeof(struct TreeNode*) * qCap);
                }
                if (node->left) queue[rear++] = node->left;
                if (node->right) queue[rear++] = node->right;
            }
        }

        if (!leftToRight) {
            reverseArray(levelVals, levelSize);
        }

        result[*returnSize] = levelVals;
        (*returnColumnSizes)[*returnSize] = levelSize;
        (*returnSize)++;
        leftToRight = !leftToRight;
    }

    free(queue);
    return result;
}