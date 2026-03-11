#include <linkedList.h>
#include <stdio.h>
#include <stdlib.h>

LinkedList* createLinkedList(int (*compare)(void* a, void* b))
{
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    if (list == NULL) {
        fprintf(stderr, "Memory allocation failed for LinkedList\n");
        return NULL;
    }
    list->size = 0;
    list->tail = NULL;
    list->head = NULL;
    list->compare = compare;
    return list;
}

void destroyLinkedList(LinkedList* list)
{
    if (list == NULL)
        return;
    Node* current = list->head;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
    free(list);
}

void appendToLinkedList(LinkedList* list, void* data, int mode){
    if (list == NULL) {
        fprintf(stderr, "List is NULL\n");
        return;
    }
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed for Node\n");
        return;
    }
    newNode->data = data;
    newNode->next = NULL;
    newNode->prev = list->tail;

    if (list->tail != NULL) {
        list->tail->next = newNode;
    } else {
        list->head = newNode; // First node in the list
    }
    list->tail = newNode;
    list->size++;
}

 void printList(LinkedList* list, void (*printFunc)(void* data)){
    if (list == NULL || printFunc == NULL) {
        fprintf(stderr, "List or print function is NULL\n");
        return;
    }
    Node* current = list->head;
    while (current != NULL) {
        printFunc(current->data);
        current = current->next;
    }
 }