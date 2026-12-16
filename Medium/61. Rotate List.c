/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode* rotateRight(struct ListNode* head, int k) {
    if (!head || !head->next || k == 0) {
        return head;
    }

    // 1. Compute length and find the current tail
    int len = 1;
    struct ListNode* tail = head;
    while (tail->next) {
        tail = tail->next;
        len++;
    }

    // 2. Reduce k to avoid redundant full rotations
    k %= len;
    if (k == 0) {
        return head;
    }

    // 3. Form a ring and advance to the new tail
    tail->next = head;
    int stepsToNewTail = len - k;
    struct ListNode* newTail = tail;
    while (stepsToNewTail--) {
        newTail = newTail->next;
    }

    // 4. Break the ring and return the new head
    struct ListNode* newHead = newTail->next;
    newTail->next = NULL;

    return newHead;
}