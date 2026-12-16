#include <stdbool.h>
#include <stdlib.h>

#define MAX_CAP 101

typedef struct {
    int inStack[MAX_CAP];
    int inTop;
    int outStack[MAX_CAP];
    int outTop;
} MyQueue;

MyQueue* myQueueCreate(void) {
    MyQueue* obj = (MyQueue*)malloc(sizeof(MyQueue));
    if (!obj) return NULL;
    obj->inTop = -1;
    obj->outTop = -1;
    return obj;
}

static void moveIfNeeded(MyQueue* obj) {
    if (obj->outTop == -1) {
        while (obj->inTop != -1) {
            obj->outStack[++(obj->outTop)] = obj->inStack[(obj->inTop)--];
        }
    }
}

void myQueuePush(MyQueue* obj, int x) {
    obj->inStack[++(obj->inTop)] = x;
}

int myQueuePop(MyQueue* obj) {
    moveIfNeeded(obj);
    return obj->outStack[(obj->outTop)--];
}

int myQueuePeek(MyQueue* obj) {
    moveIfNeeded(obj);
    return obj->outStack[obj->outTop];
}

bool myQueueEmpty(MyQueue* obj) {
    return obj->inTop == -1 && obj->outTop == -1;
}

void myQueueFree(MyQueue* obj) {
    free(obj);
}