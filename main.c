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
    LinkedList* list = createLinkedList(compareInts);
    if (list == NULL) {
        fprintf(stderr, "Failed to create linked list\n");
        return 1;
    }

    insertSorted(list, &(int) { 5 });
    insertSorted(list, &(int) { 10 });
    insertSorted(list, &(int) { 3 });
    insertSorted(list, &(int) { 8 });
    insertSorted(list, &(int) { 45 });
    insertSorted(list, &(int) { 2 });
    printList(list, printInt);
    destroyLinkedList(list);
    return 0;
}