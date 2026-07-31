#include <linkedList.h>
#include <stdio.h>
#include <stdlib.h>

static int testsRun = 0;
static int testsPassed = 0;

#define CHECK(cond, msg)                                     \
    do {                                                     \
        testsRun++;                                          \
        if (cond) {                                          \
            testsPassed++;                                   \
            printf("  [PASS] %s\n", msg);                    \
        } else {                                              \
            printf("  [FAIL] %s (line %d)\n", msg, __LINE__); \
        }                                                     \
    } while (0)

int compareInts(void* a, void* b)
{
    int intA = *(int*)a;
    int intB = *(int*)b;
    return (intA > intB) - (intA < intB);
}

static int* newInt(int value)
{
    int* p = (int*)malloc(sizeof(int));
    *p = value;
    return p;
}

static void test_createAndDestroyEmptyList(void)
{
    printf("test_createAndDestroyEmptyList\n");
    LinkedList* list = createLinkedList(compareInts);
    CHECK(list != NULL, "createLinkedList returns non-NULL");
    CHECK(list->head == NULL, "new list head is NULL");
    CHECK(list->tail == NULL, "new list tail is NULL");
    CHECK(list->size == 0, "new list size is 0");
    destroyLinkedList(list);
}

static void test_stackPushPop(void)
{
    printf("test_stackPushPop\n");
    LinkedList* stack = createLinkedList(compareInts);

    stackPush(stack, newInt(1));
    stackPush(stack, newInt(2));
    stackPush(stack, newInt(3));
    CHECK(stack->size == 3, "size is 3 after three pushes");
    CHECK(*(int*)stack->head->data == 3, "head holds most recently pushed value");
    CHECK(*(int*)stack->tail->data == 1, "tail holds first-pushed value");

    int* popped = (int*)stackPop(stack);
    CHECK(*popped == 3, "stack pop returns LIFO order (3)");
    free(popped);
    popped = (int*)stackPop(stack);
    CHECK(*popped == 2, "stack pop returns LIFO order (2)");
    free(popped);
    popped = (int*)stackPop(stack);
    CHECK(*popped == 1, "stack pop returns LIFO order (1)");
    free(popped);

    CHECK(stack->size == 0, "size is 0 after popping all elements");
    CHECK(stack->head == NULL, "head is NULL after popping all elements");
    CHECK(stack->tail == NULL, "tail is NULL after popping all elements");
    CHECK(stackPop(stack) == NULL, "pop on empty stack returns NULL");

    destroyLinkedList(stack);
}

static void test_stackPushThenDestroy(void)
{
    printf("test_stackPushThenDestroy\n");
    LinkedList* stack = createLinkedList(compareInts);
    stackPush(stack, newInt(10));
    stackPush(stack, newInt(20));
    CHECK(stack->size == 2, "size is 2 before destroy");
    destroyLinkedList(stack); // exercises destroyLinkedList freeing remaining node data
    CHECK(1, "destroyLinkedList on a non-empty stack does not crash");
}

static void test_queuePushPop(void)
{
    printf("test_queuePushPop\n");
    LinkedList* queue = createLinkedList(compareInts);

    queuePush(queue, newInt(1));
    queuePush(queue, newInt(2));
    queuePush(queue, newInt(3));
    CHECK(queue->size == 3, "size is 3 after three pushes");
    CHECK(*(int*)queue->head->data == 1, "head holds first-pushed value");
    CHECK(*(int*)queue->tail->data == 3, "tail holds most recently pushed value");

    int* popped = (int*)queuePop(queue);
    CHECK(*popped == 1, "queue pop returns FIFO order (1)");
    free(popped);
    popped = (int*)queuePop(queue);
    CHECK(*popped == 2, "queue pop returns FIFO order (2)");
    free(popped);
    popped = (int*)queuePop(queue);
    CHECK(*popped == 3, "queue pop returns FIFO order (3)");
    free(popped);

    CHECK(queue->size == 0, "size is 0 after popping all elements");
    CHECK(queue->head == NULL, "head is NULL after popping all elements");
    CHECK(queue->tail == NULL, "tail is NULL after popping all elements");
    CHECK(queuePop(queue) == NULL, "pop on empty queue returns NULL");

    destroyLinkedList(queue);
}

static void test_queuePushThenDestroy(void)
{
    printf("test_queuePushThenDestroy\n");
    LinkedList* queue = createLinkedList(compareInts);
    queuePush(queue, newInt(10));
    queuePush(queue, newInt(20));
    CHECK(queue->size == 2, "size is 2 before destroy");
    destroyLinkedList(queue);
    CHECK(1, "destroyLinkedList on a non-empty queue does not crash");
}

static void test_insertSorted(void)
{
    printf("test_insertSorted\n");
    LinkedList* list = createLinkedList(compareInts);

    insertSorted(list, newInt(5));
    insertSorted(list, newInt(10));
    insertSorted(list, newInt(3));
    insertSorted(list, newInt(8));
    insertSorted(list, newInt(1));

    CHECK(list->size == 5, "size is 5 after five inserts");

    int expected[] = { 1, 3, 5, 8, 10 };
    Node* current = list->head;
    int allMatch = 1;
    for (int i = 0; i < 5; i++) {
        if (current == NULL || *(int*)current->data != expected[i]) {
            allMatch = 0;
            break;
        }
        current = current->next;
    }
    CHECK(allMatch, "elements are in ascending sorted order");
    CHECK(current == NULL, "list terminates after the last element");

    CHECK(*(int*)list->head->data == 1, "head holds smallest value");
    CHECK(*(int*)list->tail->data == 10, "tail holds largest value");

    // walk backwards through prev pointers to check double-link integrity
    Node* back = list->tail;
    int reverseMatch = 1;
    for (int i = 4; i >= 0; i--) {
        if (back == NULL || *(int*)back->data != expected[i]) {
            reverseMatch = 0;
            break;
        }
        back = back->prev;
    }
    CHECK(reverseMatch, "prev pointers correctly link elements in reverse order");
    CHECK(back == NULL, "prev chain terminates before the first element");

    destroyLinkedList(list);
}

static void test_insertSortedDuplicates(void)
{
    printf("test_insertSortedDuplicates\n");
    LinkedList* list = createLinkedList(compareInts);
    insertSorted(list, newInt(5));
    insertSorted(list, newInt(5));
    insertSorted(list, newInt(5));
    CHECK(list->size == 3, "size is 3 after inserting three equal values");

    Node* current = list->head;
    int allFive = 1;
    while (current != NULL) {
        if (*(int*)current->data != 5)
            allFive = 0;
        current = current->next;
    }
    CHECK(allFive, "all elements remain 5 after inserting duplicates");

    destroyLinkedList(list);
}

static void test_removeFromLinkedList(void)
{
    printf("test_removeFromLinkedList\n");
    LinkedList* list = createLinkedList(compareInts);
    insertSorted(list, newInt(1));
    insertSorted(list, newInt(2));
    insertSorted(list, newInt(3));

    int target = 2;
    int result = removeFromLinkedList(list, &target);
    CHECK(result == 0, "removing an existing value returns 0");
    CHECK(list->size == 2, "size is 2 after removal");

    Node* current = list->head;
    int found = 0;
    while (current != NULL) {
        if (*(int*)current->data == 2)
            found = 1;
        current = current->next;
    }
    CHECK(!found, "removed value is no longer present in the list");

    int missing = 99;
    result = removeFromLinkedList(list, &missing);
    CHECK(result == -1, "removing a non-existent value returns -1");
    CHECK(list->size == 2, "size unchanged after a failed removal");

    destroyLinkedList(list);
}

static void test_removeHeadAndTail(void)
{
    printf("test_removeHeadAndTail\n");
    LinkedList* list = createLinkedList(compareInts);
    insertSorted(list, newInt(1));
    insertSorted(list, newInt(2));
    insertSorted(list, newInt(3));

    int headVal = 1;
    removeFromLinkedList(list, &headVal);
    CHECK(*(int*)list->head->data == 2, "removing the head updates list->head");
    CHECK(list->head->prev == NULL, "new head has no prev pointer");

    int tailVal = 3;
    removeFromLinkedList(list, &tailVal);
    CHECK(*(int*)list->tail->data == 2, "removing the tail updates list->tail");
    CHECK(list->tail->next == NULL, "new tail has no next pointer");
    CHECK(list->head == list->tail, "single remaining element is both head and tail");

    destroyLinkedList(list);
}

static void test_nullSafety(void)
{
    printf("test_nullSafety\n");
    int dummy = 42;

    stackPush(NULL, &dummy);
    CHECK(1, "stackPush on a NULL list does not crash");
    CHECK(stackPop(NULL) == NULL, "stackPop on a NULL list returns NULL");

    queuePush(NULL, &dummy);
    CHECK(1, "queuePush on a NULL list does not crash");
    CHECK(queuePop(NULL) == NULL, "queuePop on a NULL list returns NULL");

    LinkedList* emptyList = createLinkedList(compareInts);
    CHECK(stackPop(emptyList) == NULL, "stackPop on an empty list returns NULL");
    CHECK(queuePop(emptyList) == NULL, "queuePop on an empty list returns NULL");
    destroyLinkedList(emptyList);

    destroyLinkedList(NULL);
    CHECK(1, "destroyLinkedList on a NULL list does not crash");

    printList(NULL, NULL);
    CHECK(1, "printList on a NULL list does not crash");
}

int main(void)
{
    test_createAndDestroyEmptyList();
    test_stackPushPop();
    test_stackPushThenDestroy();
    test_queuePushPop();
    test_queuePushThenDestroy();
    test_insertSorted();
    test_insertSortedDuplicates();
    test_removeFromLinkedList();
    test_removeHeadAndTail();
    test_nullSafety();

    printf("\n%d/%d tests passed\n", testsPassed, testsRun);
    return testsPassed == testsRun ? 0 : 1;
}
