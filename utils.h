/*Tololoi Ilinca-Roxana, 321CB*/
#ifndef UTILS_H
#define UTILS_H

#include "tree.h"

MinHeap* createMinHeap(int cap);
void swapNodes(HeapNode* a, HeapNode* b);
void minHeapify(MinHeap* minHeap, int idx);
SatNode* extractMin(MinHeap* minHeap);
void insertMinHeap(MinHeap* minHeap, SatNode* node);
SatNode* createSatNode(char* name, int freq);
SatNode* findNode(SatNode* root, char* name);
void findSatPath(SatNode* root, char* name, char* path, int* found, int level);

#endif