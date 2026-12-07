/*
Eli Cuala Assignment 2 Lec A2 Lab D06
ccid: cuala
Student ID: 1898248
Instructor: Henry Tang
CMPUT 201 Student Submission License Version 2.0

Copyright 2026 Eli Cuala

Unauthorized redistribution is forbidden under all circumstances. Use of this software without explicit authorization from the author and the CMPUT 201 Instructor is prohibited.

This software was produced as a solution for an assignment or lab in the course CMPUT 201 - Practical Programming Methodology at the University of Alberta, Canada. This solution is confidential and remains confidential after it is submitted for grading. The course staff has the right to run plagiarism-detection tools on any code developed under this license, even beyond the duration of the course.

Copying any part of this solution without including this copyright notice is illegal.

If any portion of this software is included in a solution submitted for grading at an educational institution, the submitter will be subject to the plagiarism sanctions at that institution.

This software cannot be publicly posted under any circumstances, whether by the original student or by a third party. If this software is found in any public website or public repository, the person finding it is kindly requested to immediately report, including the URL or other repository locating information, to the following email addresses:

      hktang@ualberta.ca
*/

#include "assg.h"
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
        int x, y, w, h;
    } WallInfo;

bool is_wall(const char * grid, int swX, int swY, int mapWidth, int mapHeight, int checkedX, int checkedY);
void print_path(Node * n);

int main(void) {

    int startx, starty, endx, endy, minx, miny, maxx, maxy;
    MinHeap heap;
    ClosedList closedlist;
    char input[256];
    WallInfo * walls = malloc(sizeof(WallInfo) * 20);
    int wallsCapacity = 20;
    int wallSize = 0;

    scanf("(%d, %d)", &startx, &starty);
    scanf(" (%d, %d)", &endx, &endy);

    minx = (startx < endx) ? startx : endx;
    miny = (starty < endy) ? starty : endy;
    maxx = (startx > endx) ? startx : endx;
    maxy = (starty > endy) ? starty : endy;

    printf("Start:\n(%d, %d)\n", startx, starty);
    printf("End:\n(%d, %d)\n", endx, endy);
    printf("Walls:\n");

    while (fgets(input, 256, stdin) != 0) {
        if (strncmp(input, "done", 4) == 0) {
            break;
        }
        int x, y, w, h;
        if (sscanf(input, "(%d, %d), %d, %d", &x, &y, &w, &h) == 4) {
            minx = (x < minx) ? x : minx;
            miny = (y < miny) ? y : miny;
            maxx = ((x + w - 1) > maxx) ? x + w - 1 : maxx;
            maxy = ((y + h - 1) > maxy) ? y + h - 1 : maxy;
            if (wallSize == wallsCapacity) {
            wallsCapacity = wallsCapacity * 2;
            walls = realloc(walls, sizeof(WallInfo) * wallsCapacity);
            }
            walls[wallSize].x = x;
            walls[wallSize].y = y;
            walls[wallSize].w = w;
            walls[wallSize].h = h;
            wallSize++;
            printf("(%d, %d), %d, %d\n", x, y, w, h);
        }
    }

    int mapWidth, mapHeight;

    mapWidth = maxx - minx + 1;
    mapHeight = maxy - miny + 1;

    char * map = calloc((mapWidth * mapHeight), sizeof(char));

    for (int i = 0; i < wallSize; i++) {
        for (int j = walls[i].y; j < walls[i].y + walls[i].h; j++) {
            for (int k = walls[i].x; k < walls[i].x + walls[i].w; k++) {
                int flatIndex = (j - miny) * mapWidth + (k - minx);
                map[flatIndex] = 1;
            }
        }
    }

    printf("done\n");
    printf("SW Corner:\n(%d, %d), %d, %d\n", minx, miny, mapWidth, mapHeight);
    printf("Start Search:\n");

    heap_init(&heap);
    closed_list_init(&closedlist);

    int starth = abs(startx - endx) + abs(starty - endy);
    Node * startNode = create_node(startx, starty, 0, starth, NULL);
    heap_insert(&heap, startNode);
    bool found = false;
    int x_change [4] = {-1, 1, 0, 0};
    int  y_change [4] = {0, 0, 1, -1};

    while (!heap_is_empty(&heap)) {
        Node * current = heap_extract_min(&heap);
        closed_list_add(&closedlist, current);
        printf("(%d, %d)\n", current->x, current->y);
        if (current->x == endx && current->y == endy) {
            printf("G\n");
            printf("Path:\n");
            print_path(current);
            found = true;
            break;
        }
        printf("P\n");
        for (int i = 0; i < 4; i++) {
            int new_x, new_y, new_g, new_h;
            new_x = current->x + x_change[i];
            new_y = current->y + y_change[i];
            if (is_wall(map, minx, miny, mapWidth, mapHeight, new_x, new_y)) {
                continue;
            }
            if (closed_list_contains(&closedlist, new_x, new_y)) {
                continue;
            }
            new_g = current->g + 1;
            new_h = abs(new_x - endx) + abs(new_y - endy);
            int node_position = heap_find(&heap, new_x, new_y);
            if (node_position == -1) {
                Node * new_node = create_node(new_x, new_y, new_g, new_h, current);
                heap_insert(&heap, new_node);
            } else {
                if (heap.data[node_position]->g > new_g) {
                    Node * existing = heap.data[node_position];
                    existing->parent = current;     
                    heap_decrease_key(&heap, node_position, new_g, new_h);
                }
            }
        }
    }

    if (!found) {
        printf("F\n");
    }

    heap_free(&heap);
    closed_list_free(&closedlist);
    free(walls);
    free(map);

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

    if ((*list).size == (*list).capacity) {
        list->capacity = list->capacity * 2;
        list->data = realloc(list->data, sizeof(Node *) * list->capacity);
    } 
    
    list->data[list->size++] = node;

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

bool is_wall(const char * grid, int swX, int swY, int mapWidth, int mapHeight, int checkedX, int checkedY) {

    int neX, neY;

    neX = swX + mapWidth - 1;
    neY = swY + mapHeight - 1;

    if (checkedX > neX || checkedX < swX || checkedY > neY || checkedY < swY) {
        return true; 
    } else {
        int flatIndexChecked = (checkedY - swY) * mapWidth + (checkedX - swX);
        return grid[flatIndexChecked] == 1;
    }

}

void print_path(Node * n) {

    if (n->parent == NULL) {
        printf("(%d, %d)", n->x, n->y);
    } else {
        print_path(n->parent);
        printf(" (%d, %d)", n->x, n->y);
    }

}