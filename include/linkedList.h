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

LinkedList* createLinkedList(int (*compare)(void* a, void* b));
void destroyLinkedList(LinkedList* list);
void appendToLinkedList(LinkedList* list, void* data, int mode);
void* get(LinkedList* list, int index);
void removeAt(LinkedList* list, int index);
int getSize(LinkedList* list);
void printList(LinkedList* list, void (*printFunc)(void* data));

#endif // LINKED_LIST_H