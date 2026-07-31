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
        if (temp->data != NULL) {
            free(temp->data); // Free the data if it was dynamically allocated
        }
        free(temp);
    }
    free(list);
}

void stackPush(LinkedList* list, void* data)
{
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
    newNode->next = list->head;
    newNode->prev = NULL;

    if (list->head != NULL) {
        list->head->prev = newNode;
    } else {
        list->tail = newNode; // If the list was empty, new node is also the tail
    }
    list->head = newNode;
    list->size++;
}

void * stackPop(LinkedList* list){
    if (list == NULL || list->head == NULL) {
        fprintf(stderr, "List is NULL or empty\n");
        return NULL;
    }
    Node* temp = list->head;
    void* data = temp->data;

    list->head = list->head->next;
    if (list->head != NULL) {
        list->head->prev = NULL;
    } else {
        list->tail = NULL; // List is now empty
    }
    free(temp);
    list->size--;
    return data;
}

void queuePush(LinkedList* list, void* data)
{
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
        list->head = newNode; // If the list was empty, new node is also the head
    }
    list->tail = newNode;
    list->size++;
}

void * queuePop(LinkedList* list){
    if (list == NULL || list->head == NULL) {
        fprintf(stderr, "List is NULL or empty\n");
        return NULL;
    }
    Node* temp = list->head;
    void* data = temp->data;

    list->head = list->head->next;
    if (list->head != NULL) {
        list->head->prev = NULL;
    } else {
        list->tail = NULL; // List is now empty
    }
    free(temp);
    list->size--;
    return data;
}

void insertSorted(LinkedList* list, void* data)
{
    // check if list is NULL
    if (list == NULL) {
        fprintf(stderr, "List is NULL\n");
        return;
    }
    // initialize new node
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed for Node\n");
        return;
    }
    newNode->data = data;
    newNode->next = NULL;
    newNode->prev = NULL;

    if (list->head == NULL) {
        // List is empty, new node becomes head and tail
        list->head = newNode;
        list->tail = newNode;
    } else {
        // insert new node in sorted order
        Node* current = list->head;
        while (current != NULL && list->compare(current->data, data) < 0) {
            current = current->next;
        }
        newNode->next = current;
        if (current != NULL) {
            newNode->prev = current->prev;
            if (current->prev != NULL) {
                current->prev->next = newNode;
            } else {
                list->head = newNode;
            }
            current->prev = newNode;
        } else {
            // Inserting at the end of the list
            newNode->prev = list->tail;
            list->tail->next = newNode;
            list->tail = newNode;
        }
    }
    list->size++;
}

int removeFromLinkedList(LinkedList* list, void* data)
{
    if (list == NULL) {
        fprintf(stderr, "List is NULL\n");
        return -1;
    }
    Node* current = list->head;
    while (current != NULL) {
        if (list->compare(current->data, data) == 0) {
            // Node found, remove it
            if (current->prev != NULL) {
                current->prev->next = current->next;
            } else {
                list->head = current->next; // Removing head
            }
            if (current->next != NULL) {
                current->next->prev = current->prev;
            } else {
                list->tail = current->prev; // Removing tail
            }
            free(current);
            list->size--;
            return 0; // Success
        }
        current = current->next;
    }
    return -1; // Not found
}

void printList(LinkedList* list, void (*printFunc)(void* data))
{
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