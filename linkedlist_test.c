#include <stdio.h>
#include <assert.h>
#include "linkedlist.h"

int main(void) {
    linkedlist_t* ll = linkedlist_init();
    assert(ll->head == NULL);
    assert(ll->tail == NULL);
    assert(ll->length == 0);
    printf("Linked list init tests passed!\n");

    linkedlist_append(ll, &(int){21}, sizeof(int));
    linkedlist_append(ll, &(int){69}, sizeof(int));
    assert(*(int*)ll->head->data == 21);
    assert(*(int*)ll->tail->data == 69);
    assert(ll->length == 2);
    printf("Linked list append tests passed!\n");

    linkedlist_remove_index(ll, 1);
    linkedlist_remove_index(ll, 0);
    assert(ll->head == NULL);
    assert(ll->tail == NULL);
    assert(ll->length == 0);
    printf("Linked list remove tests passed!\n");

    linkedlist_append(ll, "Hello", strlen("Hello") + 1);
    linkedlist_insert(ll, ll->length, &(int){21}, sizeof(int));
    assert(strncmp(ll->head->data, "Hello", strlen("Hello")) == 0);
    assert(*(int*)ll->tail->data == 21);
    assert(ll->length == 2);

    linkedlist_remove_index(ll, ll->length-1);
    assert(strncmp(ll->head->data, "Hello", strlen("Hello")) == 0);
    assert(ll->length == 1);

    linkedlist_append(ll, &(int){69}, sizeof(int));
    linkedlist_insert(ll, 1, &(int){33}, sizeof(int));
    assert(strncmp(ll->head->data, "Hello", strlen("Hello")) == 0);
    assert(*(int*)ll->head->next->data == 33);
    assert(*(int*)ll->tail->data == 69);
    assert(ll->length == 3);

    linkedlist_destroy(ll);
    ll = linkedlist_init();
    linkedlist_insert(ll, 0, &(int){69}, sizeof(int));
    assert(*(int*)ll->head->data == 69);
    assert(*(int*)ll->tail->data == 69);
    assert(ll->length == 1);
    printf("Linked list insert tests passed!\n");

    linkedlist_destroy(ll);
    ll = NULL;
}