/*
Eli Cuala Assignment 2 Lec A2 Lab D06
ccid: cuala
Student ID: 1898248
Instructor: Henry Tang
*/

#include "assg.h"
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
        int x, y, w, h;
    } WallInfo;

int main(void) {

    int startx, starty, endx, endy;
    MinHeap heap;
    ClosedList closedlist;
    char input[256];
    WallInfo * walls = malloc(sizeof(WallInfo) * 20);
    int wallsCapacity = 20;
    int wallSize = 0;

    scanf("(%d, %d)", &startx, &starty);
    scanf(" (%d, %d)", &endx, &endy);

    while (fgets(input, 256, stdin) != 0) {
        if (strncmp(input, "done", 4) == 0) {
            break;
        }
        int x, y, w, h;
        if (sscanf(input, "(%d, %d), %d, %d", &x, &y, &w, &h) == 4) {
        if (wallSize == wallsCapacity) {
            wallsCapacity = wallsCapacity * 2;
            walls = realloc(walls, sizeof(WallInfo) * wallsCapacity);
        }
        walls[wallSize].x = x;
        walls[wallSize].y = y;
        walls[wallSize].w = w;
        walls[wallSize].h = h;
        wallSize++;
        }
    }

    heap_init(&heap);
    closed_list_init(&closedlist);

    printf("Start:\n");
    printf("End:\n");
    printf("Walls:\n");

    heap_free(&heap);
    closed_list_free(&closedlist);
    free(walls);

    return 0;

}

Node * create_node(int x, int y, int g, int h, Node *parent) {

    Node * newNode = malloc(sizeof(Node));
    
    if (newNode != NULL) {
        (*newNode).x = x;
        (*newNode).y = y;
        (*newNode).g = g;
        (*newNode).h = h;
        (*newNode).parent = parent;
        (*newNode).f = g + h;
    
    }

    return newNode;
    
}

void heap_init(MinHeap * heap) {

    (*heap).data = malloc(sizeof(Node *) * 16);
    (*heap).capacity = 16;
    (*heap).size = 0;

}

bool heap_is_empty(const MinHeap *heap) {

    return (*heap).size == 0;

}

bool node_compare (Node * node1, Node * node2) {  //checks if node1 is higher in heap than node2 using tie breaker rules

    if ((*node1).f < (*node2).f) {
        return true;
    } else if ((*node1).f > (*node2).f) {
        return false;
    } else {
        if ((*node1).h < (*node2).h) {
            return true;
        } else if ((*node1).h > (*node2).h) {
            return false;
        } else {
            if ((*node1).x < (*node2).x) {
                return true;
            } else if ((*node1).x > (*node2).x) {
                return false;
            } else {
                if ((*node1).y < (*node2).y) {
                    return true;
                } else if ((*node1).y > (*node2).y) {
                    return false;
                }
            }
        }
    }

    return false;

}

void heap_insert(MinHeap * heap, Node * node) {

    if ((*heap).size == (*heap).capacity) {
        (*heap).capacity = (*heap).capacity * 2;
        (*heap).data = realloc((*heap).data, sizeof(Node *) * (*heap).capacity);
    }

    (*heap).data[(*heap).size++] = node;
    heapify_up(heap, (*heap).size - 1);

}

void heapify_up (MinHeap * heap, int index) {

    while (index > 0) {
        int parent_index = (index - 1) / 2;
        Node * node = (*heap).data[index];
        Node * parent = (*heap).data[parent_index];
        if (node_compare(node, parent)) {
            Node * temp = (*heap).data[index];
            (*heap).data[index] = (*heap).data[parent_index];
            (*heap).data[parent_index] = temp;
            index = parent_index;
        } else {
            break;
        }
    }

}

void heapify_down (MinHeap * heap, int index) {

    while (index < (*heap).size) {
        int leftChildIndex = 2 * index + 1;
        int rightChildIndex = 2 * index + 2;
        int best = index;
        if (leftChildIndex < (*heap).size && node_compare((*heap).data[leftChildIndex], (*heap).data[best])) {  //checks for existense then sees if child is prioritized in minHeap
            best = leftChildIndex;
        }
        if (rightChildIndex < (*heap).size && node_compare((*heap).data[rightChildIndex], (*heap).data[best])) {
            best = rightChildIndex;
        } 
        if (best == index) {
            break;  //indexes didnt swap so min heap properties held after comparison
        } else {  //min heap properties didnt hold, so we must switch node with best
            Node * temp = (*heap).data[index];
            (*heap).data[index] = (*heap).data[best];
            (*heap).data[best] = temp;
            index = best;
        }
    }

}

Node * heap_extract_min(MinHeap * heap) {

    if ((*heap).size == 0) {
        return NULL;
    } else {
        Node * min = (*heap).data[0];
        (*heap).data[0] = (*heap).data[(*heap).size-- - 1];
        if ((*heap).size == 0) {
            return min;
        } else {
            heapify_down(heap, 0);
            return min;
        }
    }

}

void closed_list_init(ClosedList *list) {

    (*list).data = malloc(sizeof(Node *) * 16);
    (*list).capacity = 16;
    (*list).size = 0;

}

void closed_list_add(ClosedList * list, Node * node) {

    if (!((*list).size == (*list).capacity)) {
        (*list).data[(*list).size++] = node;
    }

}

bool closed_list_contains(const ClosedList * list, int x, int y) {

    for (int i = 0; i < (*list).size; i++) {
        if ((*(*list).data[i]).x == x && (*(*list).data[i]).y == y) {
            return true;
        }
    }

    return false;

}

int heap_find(const MinHeap * heap, int x, int y) {

    for (int i = 0; i < (*heap).size; i++) {
        if ((*(*heap).data[i]).x == x && (*(*heap).data[i]).y == y) {
            return i;
        }
    }

    return -1;

}

void heap_free(MinHeap *heap) {

    for (int i = 0; i < (*heap).size; i++) {
        free((*heap).data[i]);
    }

    free((*heap).data);

}

void closed_list_free(ClosedList *list) {

    for (int i = 0; i < (*list).size; i++) {
        free((*list).data[i]);
    }

    free((*list).data);

}

void heap_decrease_key(MinHeap *heap, int index, int new_g, int new_h) {

    (*(*heap).data[index]).g = new_g;
    (*(*heap).data[index]).h = new_h;
    (*(*heap).data[index]).f = new_g + new_h;
    heapify_up(heap, index);

}