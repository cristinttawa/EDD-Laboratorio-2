#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "list.h"

typedef struct Node Node;

struct Node {
    void * data; //puntero al dato
    Node * next; //puntero al siguiente nodo
    Node * prev; //puntero al nodo previo
};

struct List {
    Node * head; //puntero al primer elemento
    Node * tail; //puntero al ultimo elemento
    Node * current; //puntero para poder recorrer la lista
};

typedef List List;

Node * createNode(void * data) {
    Node * new = (Node *)malloc(sizeof(Node));
    assert(new != NULL);
    new->data = data;
    new->prev = NULL;
    new->next = NULL;
    return new;
}

List * createList() {
    List * list = (List *) malloc(sizeof(List));

    if (list == NULL) return NULL;

    list->head = NULL;
    list->tail = NULL;
    list->current = NULL;
    return list;
}

void * firstList(List * list) {
    if (list == NULL || list->head == NULL) return NULL;
    list->current = list->head;
    return list->current->data;
}

void * nextList(List * list) {
    if (list == NULL || list->current == NULL) return NULL;
    if (list->current->next == NULL) return NULL;
    list->current = list->current->next;
    return list->current->data;
}

void * lastList(List * list) {
    if (list == NULL || list->tail == NULL) return NULL;
    list->current = list->tail;
    return list->current->data;
}

void * prevList(List * list) {
    if (list == NULL || list->current == NULL) return NULL;

    if (list->current->prev == NULL) return NULL;

    list->current = list->current->prev;

    return list->current->data;
}

void pushFront(List * list, void * data) {
    if (list == NULL) return;

    Node *new = createNode(data);

    if(list->head == NULL) {
        list->head = new;
        list->tail = new;
        return;
    }

    new->next = list->head;
    list->head->prev = new;
    list->head = new;
}

void pushBack(List * list, void * data) {
    list->current = list->tail;
    pushCurrent(list,data);
}

void pushCurrent(List * list, void * data) {
    if (list == NULL) return;

    Node *new = createNode(data);

    if (list->head == NULL || list->current == NULL) {
        list->head = new;
        list->tail = new;
        return;
    }

    if (list->current == list->tail) {
        list->tail->next = new;
        new->prev = list->tail;
        list->tail = new;
        return;
    }

    Node *next = list->current->next;
    new->next = next;
    new->prev = list->current;

    list->current->next = new;
    next->prev = new;
}

void * popFront(List * list) {
    list->current = list->head;
    return popCurrent(list);
}

void * popBack(List * list) {
    list->current = list->tail;
    return popCurrent(list);
}

void * popCurrent(List * list) {
    if (list->current == NULL) return NULL; 

    Node* nodeToDelete = list->current; 
    void* data = nodeToDelete->data;  

    if (nodeToDelete->prev != NULL) { 
        nodeToDelete->prev->next = nodeToDelete->next;
    } else {
        list->head = nodeToDelete->next;
    }

    if (nodeToDelete->next != NULL) {
        nodeToDelete->next->prev = nodeToDelete->prev;
        list->current = nodeToDelete->next; 
    } else { 
        list->tail = nodeToDelete->prev; 
        list->current = NULL; 
    }

    return data;
    return NULL;
}

void cleanList(List * list) {
    while (list->head != NULL) {
        popFront(list);
    }
}