/*Tololoi Ilinca-Roxana, 321CB*/
#ifndef TREE_H
#define TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUME_MAX_LEN 16
#define MAX_CODING_LEN 1001
#define NR_SAT_MAX 1000

typedef struct SatNode {
    char name[NUME_MAX_LEN];
    int freq;
    struct SatNode* st;
    struct SatNode* dr;
    struct SatNode* parent;
    struct SatNode* multikid;
    
} SatNode;

typedef struct HeapNode {
    SatNode* node;
} HeapNode;

typedef struct MinHeap {
    HeapNode* vect;
    int size;
    int cap;
} MinHeap;

SatNode* buildSatTree(FILE* input);
void printLvlOrder(FILE* output, SatNode* root);
void decodeMessage(FILE* input, FILE* output, SatNode* root);
void encodeSats(FILE* input, FILE* output, SatNode* root);
SatNode* findLCA(SatNode* root, char* names[], int count);
void findLCATask(FILE* input, FILE* output, SatNode* root);
void addMultiwayTree(FILE* input, SatNode* root);
int findDistance(SatNode* node1, SatNode* node2);
void distanceTask(FILE* input, FILE* output, SatNode* root);
void freeTree(SatNode* root);

#endif