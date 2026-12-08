#ifndef LINKEDLIST_H_
#define LINKEDLIST_H_

#include <stdio.h>
#include <string.h>
#include "node.h"


/*******************************************************************************
 * Name        : lab3.c
 * Author      : Kyle Henderson and Nicholas Cali
 * Date        : 06/04/2021
 * Description : Working with sorting double linked lists
 * Pledge : I pledge my honor that I have abided by the Stevens Honor System.
******************************************************************************/

typedef struct linked_list {
    node *head;
    node *tail;
    size_t num_nodes;
} linked_list;

linked_list* create_linked_list() {
    return (linked_list *)calloc(1, sizeof(linked_list));
}

/**
 * Inserts a non-NULL node into a non-NULL linked list.
 * The node is inserted so that the data in the linked list is in
 * non-decreasing order.
 * A node with a value already in the list is inserted AFTER the node(s)
 * already in the list.
 */
void insert_in_order(linked_list *list, node *n,
                     int (*cmp)(const void*, const void*)) {
    // Find the first node that is strictly greater than n. Stopping only at
    // "greater" (not "greater or equal") puts n AFTER any equal values.
    // (The old version pushed n to the front and bubbled it along, which
    // misplaced duplicates and never updated num_nodes.)
    node *current = list->head;
    while (current != NULL && cmp(current->data, n->data) <= 0) {
        current = current->next;
    }
    if (current == NULL) {
        // Goes at the end (this also covers the empty list)
        n->prev = list->tail;
        n->next = NULL;
        if (list->tail != NULL) {
            list->tail->next = n;
        } else {
            list->head = n;
        }
        list->tail = n;
    } else {
        // Goes right before current
        n->next = current;
        n->prev = current->prev;
        if (current->prev != NULL) {
            current->prev->next = n;
        } else {
            list->head = n;
        }
        current->prev = n;
    }
    list->num_nodes++;
}

void print_list(linked_list *list, void (*print_function)(void*)) {
    putchar('[');
    node *cur = list->head;
    if (cur != NULL) {
        print_function(cur->data);
        cur = cur->next;
    }
    for ( ; cur != NULL; cur = cur->next) {
        printf(", ");
        print_function(cur->data);
    }
    printf("]\n{length: %lu, head->data: ", list->num_nodes);
    list->head != NULL ? print_function(list->head->data) :
                         (void)printf("NULL");
    printf(", tail->data: ");
    list->tail != NULL ? print_function(list->tail->data) :
                         (void)printf("NULL");
    printf("}\n\n");
}

/**
 * Frees a list starting from the tail.
 * This will check if your previous pointers have been set up correctly.
 */
void free_list(linked_list *list, void (*free_data)(void *)) {
    while (list->tail != NULL) {
        node *prev = list->tail->prev;
        free_node(list->tail, free_data);
        list->tail = prev;
    }
}

#endif
