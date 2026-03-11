#include <linkedList.h>
#include <stdio.h>

int compareInts(void* a, void* b)
{
    int intA = *(int*)a;
    int intB = *(int*)b;
    return (intA > intB) - (intA < intB); // Returns 1 if a > b, -1 if a < b, 0 if equal
}

void printInt(void* data)
{
    printf("%d \n", *(int*)data);
}

int main()
{
    LinkedList* list = createLinkedList(NULL);
    if (list == NULL) {
        fprintf(stderr, "Failed to create linked list\n");
        return 1;
    }
    list->compare = compareInts; // Set the compare function for integers
    appendToLinkedList(list, &(int) { 5 }, 0);
    appendToLinkedList(list, &(int) { 10 }, 0);
    appendToLinkedList(list, &(int) { 3 }, 0);
    appendToLinkedList(list, &(int) { 8 }, 0);
    printList(list, printInt);
    destroyLinkedList(list);
    return 0;
}