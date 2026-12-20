#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * A linked list node.
 * 
 * - linkedlist_node_t* next: The node this node points to
 * - void* data: The data this node holds
 * - size_t data_size: The size of the data
 */
typedef struct linkedlist_node_s linkedlist_node_t;
struct linkedlist_node_s {
    linkedlist_node_t* next;
    void* data;
    size_t data_size;
};

/**
 * The main body of a linked list containing data on it.
 * 
 * - linkedlist_node_t* head: The head node of the linked list
 * - linkedlist_node_t* tail: The tail node of the linked list
 * - size_t length: The amount of nodes attached to this linked list
 */
typedef struct linkedlist_s linkedlist_t;
struct linkedlist_s {
    linkedlist_node_t* head;
    linkedlist_node_t* tail;
    size_t length;
};

linkedlist_t* linkedlist_init(void);
linkedlist_node_t* linkedlist_append(linkedlist_t* ll, const void* data, const size_t data_size);
linkedlist_node_t* linkedlist_search(const linkedlist_t* ll, const void* data, const size_t data_size);
linkedlist_node_t* linkedlist_insert(linkedlist_t* ll, size_t index, const void* data, const size_t data_size);
int linkedlist_destroy(linkedlist_t* ll);
int linkedlist_remove_index(linkedlist_t* ll, const size_t index);