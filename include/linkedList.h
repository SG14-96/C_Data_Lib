#ifndef LINKED_LIST_H
#define LINKED_LIST_H

typedef struct Node {
    void* data;
    struct Node* next;
    struct Node* prev;
} Node;

typedef struct LinkedList {
    Node* head;
    Node* tail;
    int size;
    int (*compare)(void* a, void* b); // Function pointer for comparing data
} LinkedList;

typedef enum {
    ASCENDING,
    DESCENDING
} SortOrder;

LinkedList* createLinkedList(int (*compare)(void* a, void* b));
void destroyLinkedList(LinkedList* list);
void stackPush(LinkedList* list, void* data);
void* stackPop(LinkedList* list);
void queuePush(LinkedList* list, void* data);
void* queuePop(LinkedList* list);
void insertSorted(LinkedList* list, void* data);
int removeFromLinkedList(LinkedList* list, void* data);
void printList(LinkedList* list, void (*printFunc)(void* data));

#endif // LINKED_LIST_H