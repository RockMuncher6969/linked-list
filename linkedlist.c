#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "linkedlist.h"

/**
 * @brief Initializes a linked list.
 * @return linkedlist_t*, or NULL on failure
 */
linkedlist_t* linkedlist_init(void) {
    linkedlist_t* ll = malloc(sizeof(linkedlist_t));
    if (ll == NULL) {
        fprintf(stderr, "Could not allocate memory for linked list!\n");
        return NULL;
    }

    ll->head = NULL;
    ll->tail = NULL;
    ll->length = 0;

    return ll;
}

/**
 * @brief Appends a new node with data into a linked list.
 * @param ll The linked list to insert into
 * @param data The data to be assigned to the node
 * @param data_size The size of the data being assigned
 * @return linkedlist_node_t*, or NULL on failure
 */
linkedlist_node_t* linkedlist_append(linkedlist_t* ll, const void* data, const size_t data_size) {
    if (ll == NULL) {
        fprintf(stderr, "Passed uninitialized linked list!\n");
        return NULL;
    }

    if (data == NULL) {
        fprintf(stderr, "Cannot insert NULL data!\n");
        return NULL;
    }

    if (data_size == 0) {
        fprintf(stderr, "Cannot insert a node with a data size of 0!\n");
        return NULL;
    }

    linkedlist_node_t* node = malloc(sizeof(linkedlist_node_t));
    if (node == NULL) {
        fprintf(stderr, "Could not allocate memory for linked list node!\n");
        return NULL;
    }
    node->next = NULL;

    node->data = malloc(data_size);
    node->data_size = data_size;
    if (node->data == NULL) {
        fprintf(stderr, "Could not allocate memory for linked list node data!\n");
        free(node);
        return NULL;
    }

    memcpy(node->data, data, data_size);

    if (ll->head == NULL) {
        ll->head = node;
    } else {
        ll->tail->next = node;
    }
    ll->tail = node;

    ll->length++;

    return node;
}

/**
 * @brief Frees all memory allocated to a linked list, including its nodes and their data.
 * @param ll The linked list to destroy
 * @return int: 1 on failure, 0 on success
 */
int linkedlist_destroy(linkedlist_t* ll) {
    if (ll == NULL) {
        fprintf(stderr, "Passed uninitialized linked list!\n");
        return 1;
    }

    if (ll->head == NULL) {
        free(ll);
        return 0;
    }

    linkedlist_node_t* curr = ll->head;
    while (curr != NULL) {
        linkedlist_node_t* next = curr->next;
        free(curr->data);
        free(curr);
        curr = next;
    }

    free(ll);
    return 0;
}

/**
 * @brief Searches a linked list and returns a node with matching data.
 * @param ll The linked list to search
 * @param data The data to find
 * @param data_size The size of the data in bytes
 * @return linkedlist_node_t*, or NULL if node could not be found
 */
linkedlist_node_t* linkedlist_search(const linkedlist_t* ll, const void* data, const size_t data_size) {
    if (ll == NULL) {
        fprintf(stderr, "Passed uninitialized linked list!\n");
        return NULL;
    }

    linkedlist_node_t* node = ll->head;

    while(node != NULL) {
        if (node->data_size == data_size && memcmp(node->data, data, data_size) == 0) {
            return node;
        }

        node = node->next;
    }

    return NULL;
}

/**
 * @brief Searches a linked list by index and removes the node at that index.
 * @param ll The linked list to search
 * @param index The index of the node to remove
 * @return int: 1 on failure, 0 on success
 */
int linkedlist_remove_index(linkedlist_t* ll, const size_t index) {
    if (ll == NULL) {
        fprintf(stderr, "Passed uninitialized linked list!\n");
        return 1;
    }

    if (index >= ll->length) {
        fprintf(stderr, "Index passed is greater than length of the linked list!\n");
        return 1;
    }

    linkedlist_node_t* curr = ll->head;
    linkedlist_node_t* prev = ll->head;
    for (size_t i = 0; i < index; i++) {
        prev = curr;
        curr = curr->next;
    }

    if (ll->tail == curr) { ll->tail = prev; }

    if (prev == curr) {
        ll->head = ll->head->next;
        if (ll->head == NULL) { ll->tail = NULL; }
    } else {
        prev->next = curr->next;
    }

    free(curr->data);
    free(curr);
    ll->length--;

    return 0;
}

/**
 * @brief Inserts a node into the linked list at the given index.
 * @param ll The linked list to insert into
 * @param index The index to insert the new node into
 * @param data The data to insert into the node
 * @param data_size The size of the data in bytes
 * @return linkedlist_node_t*, or NULL on failure
 */
linkedlist_node_t* linkedlist_insert(linkedlist_t* ll, const size_t index, const void* data, const size_t data_size) {
    if (ll == NULL) {
        fprintf(stderr, "Passed uninitialized linked list!\n");
        return NULL;
    }

    if (index > ll->length) {
        fprintf(stderr, "Index passed is greater than the length of the linked list!\n");
        return NULL;
    }

    if (data_size == 0) {
        fprintf(stderr, "Cannot insert a node with a data size of 0!\n");
        return NULL;
    }

    if (data == NULL) {
        fprintf(stderr, "Cannot insert NULL data!\n");
        return NULL;
    }

    linkedlist_node_t* node = malloc(sizeof(linkedlist_node_t));
    if (node == NULL) {
        fprintf(stderr, "Could not allocate memory for linked list node!\n");
        return NULL;
    }
    node->data = malloc(data_size);
    if (node->data == NULL) {
        fprintf(stderr, "Could not allocate memory for linked list node data!\n");
        free(node);
        return NULL;
    }
    node->data_size = data_size;
    memcpy(node->data, data, data_size);

    linkedlist_node_t* curr = ll->head;
    linkedlist_node_t* prev = ll->head;
    for (size_t i = 0; i < index; i++) {
        prev = curr;
        curr = curr->next;
    }

    if (index == 0) {
        node->next = ll->head;
        ll->head = node;
    } else {
        prev->next = node;
        node->next = curr;
    }

    if (node->next == NULL) { ll->tail = node; }

    ll->length++;
    return node;
}