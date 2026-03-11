/*Tololoi Ilinca-Roxana, 321CB*/
#include "tree.h"
#include "utils.h"

MinHeap* createMinHeap(int cap) {
    MinHeap* minHeap = (MinHeap*)malloc(sizeof(MinHeap));
    minHeap->size = 0;
    minHeap->cap = cap;
    minHeap->vect = (HeapNode*)malloc(cap * sizeof(HeapNode));
    return minHeap;
}

void swapNodes(HeapNode* a, HeapNode* b) {
    HeapNode temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(MinHeap* minHeap, int idx) {
    int smallest = idx;
    int st = 2 * idx + 1;
    int dr = 2 * idx + 2;

    if (st < minHeap->size) {
        if (minHeap->vect[st].node->freq < minHeap->vect[smallest].node->freq ||
            (minHeap->vect[st].node->freq == minHeap->vect[smallest].node->freq &&
             strcmp(minHeap->vect[st].node->name, minHeap->vect[smallest].node->name) < 0)) {
            smallest = st;
        }
    }

    if (dr < minHeap->size) {
        if (minHeap->vect[dr].node->freq < minHeap->vect[smallest].node->freq ||
            (minHeap->vect[dr].node->freq == minHeap->vect[smallest].node->freq &&
             strcmp(minHeap->vect[dr].node->name, minHeap->vect[smallest].node->name) < 0)) {
            smallest = dr;
        }
    }

    if (smallest != idx) {
        swapNodes(&minHeap->vect[idx], &minHeap->vect[smallest]);
        minHeapify(minHeap, smallest);
    }
}

SatNode* extractMin(MinHeap* minHeap) {
    if (minHeap->size == 0)
        return NULL;

    HeapNode node = minHeap->vect[0];
    minHeap->vect[0] = minHeap->vect[minHeap->size - 1];
    minHeap->size--;
    minHeapify(minHeap, 0);

    return node.node;
}

void insertMinHeap(MinHeap* minHeap, SatNode* node) {
    if (minHeap->size == minHeap->cap)
        return;

    minHeap->size++;
    int i = minHeap->size - 1;
    minHeap->vect[i].node = node;

    while (i != 0 && 
          (minHeap->vect[(i - 1) / 2].node->freq > minHeap->vect[i].node->freq ||
           (minHeap->vect[(i - 1) / 2].node->freq == minHeap->vect[i].node->freq &&
            strcmp(minHeap->vect[(i - 1) / 2].node->name, minHeap->vect[i].node->name) > 0))) {
        swapNodes(&minHeap->vect[i], &minHeap->vect[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

SatNode* buildSatTree(FILE* input) {
    int n;
    fscanf(input, "%d", &n);

    MinHeap* minHeap = createMinHeap(n);

    for (int i = 0; i < n; i++) {
        int freq;
        char name[NUME_MAX_LEN];
        fscanf(input, "%d %s", &freq, name);

        SatNode* newNode = createSatNode(name, freq);
        insertMinHeap(minHeap, newNode);
    }

    while (minHeap->size > 1) {
        SatNode* st = extractMin(minHeap);
        SatNode* dr = extractMin(minHeap);

        char stNames[NUME_MAX_LEN * 10] = {0};
        char drNames[NUME_MAX_LEN * 10] = {0};
        
        if (st->st == NULL && st->dr == NULL) {
            strcpy(stNames, st->name);
        } else {
            strcpy(stNames, st->name);
        }
        
        if (dr->st == NULL && dr->dr == NULL) {
            strcpy(drNames, dr->name);
        } else {
            strcpy(drNames, dr->name);
        }

        char newName[NUME_MAX_LEN * 20];
        snprintf(newName, sizeof(newName), "%s%s", stNames, drNames);
        
        int newFreq = st->freq + dr->freq;
        SatNode* parent = createSatNode(newName, newFreq);
        
        if (st->freq < dr->freq || 
            (st->freq == dr->freq && strcmp(stNames, drNames) < 0)) {
            parent->st = st;
            parent->dr = dr;
        } else {
            parent->st = dr;
            parent->dr = st;
        }
        
        st->parent = parent;
        dr->parent = parent;
        insertMinHeap(minHeap, parent);
    }

    SatNode* root = extractMin(minHeap);
    free(minHeap->vect);
    free(minHeap);
    return root;
}

void printLvlOrder(FILE* output, SatNode* root) {
    if (!root) return;

    SatNode* queue[NR_SAT_MAX];
    int front = 0, rear = 0;
    queue[rear++] = root;

    int currentLvlCnt = 1;
    int nextLvlCnt = 0;
    int firstInLvl = 1;

    while (front < rear) {
        SatNode* node = queue[front++];
        currentLvlCnt--;

        if (!firstInLvl) {
            fprintf(output, " ");
        }
        fprintf(output, "%d-%s", node->freq, node->name);
        firstInLvl = 0;

        if (node->st) {
            queue[rear++] = node->st;
            nextLvlCnt++;
        }
        if (node->dr) {
            queue[rear++] = node->dr;
            nextLvlCnt++;
        }

        if (currentLvlCnt == 0) {
            fprintf(output, "\n");
            currentLvlCnt = nextLvlCnt;
            nextLvlCnt = 0;
            firstInLvl = 1;
        }
    }
}

void decodeMessage(FILE* input, FILE* output, SatNode* root) {
    int n;
    fscanf(input, "%d", &n);
    fgetc(input);

    for (int i = 0; i < n; i++) {
        char coding[MAX_CODING_LEN];
        fgets(coding, MAX_CODING_LEN, input);
        coding[strcspn(coding, "\n")] = '\0';

        SatNode* current = root;
        int firstSat = 1;

        for (int j = 0; coding[j] != '\0'; j++) {
            if (coding[j] == '0') {
                if (!current->st) 
                    break;
                current = current->st;
            } else if (coding[j] == '1') {
                if (!current->dr) break;
                current = current->dr;
            }

            if (!current->st && !current->dr) {
                if (!firstSat) {
                    fprintf(output, " ");
                }
                fprintf(output, "%s", current->name);
                firstSat = 0;
                current = root;
            }
        }
        fprintf(output, "\n");
    }
}

void findSatPath(SatNode* root, char* name, char* path, int* found, int level) {
    if (!root || *found) return;

    if (strcmp(root->name, name) == 0) {
        path[level] = '\0';
        *found = 1;
        return;
    }

    if (root->st) {
        path[level] = '0';
        findSatPath(root->st, name, path, found, level + 1);
        if (*found) return;
    }

    if (root->dr) {
        path[level] = '1';
        findSatPath(root->dr, name, path, found, level + 1);
        if (*found) return;
    }
}

void encodeSats(FILE* input, FILE* output, SatNode* root) {
    int n;
    fscanf(input, "%d", &n);

    char path[MAX_CODING_LEN];
    int found;

    for (int i = 0; i < n; i++) {
        char name[NUME_MAX_LEN];
        fscanf(input, "%s", name);

        found = 0;
        findSatPath(root, name, path, &found, 0);

        if (found) {
            fprintf(output, "%s", path);
        }
    }
    fprintf(output, "\n");
}

SatNode* findLCA(SatNode* root, char* names[], int count) {
    if (!root || count == 0) return NULL;

    for (int i = 0; i < count; i++) {
        if (strcmp(root->name, names[i]) == 0) {
            return root;
        }
    }

    SatNode* st = NULL;
    SatNode* dr = NULL;

    if (root->st) {
        st = findLCA(root->st, names, count);
    }
    if (root->dr) {
        dr = findLCA(root->dr, names, count);
    }

    if (st && dr) {
        return root;
    }

    return st ? st : dr;
}

void findLCATask(FILE* input, FILE* output, SatNode* root) {
    int n;
    fscanf(input, "%d", &n);

    char* names[NR_SAT_MAX];
    for (int i = 0; i < n; i++) {
        names[i] = (char*)malloc(NUME_MAX_LEN * sizeof(char));
        fscanf(input, "%s", names[i]);
    }

    SatNode* lca = findLCA(root, names, n);
    if (lca) {
        fprintf(output, "%s\n", lca->name);
    }

    for (int i = 0; i < n; i++) {
        free(names[i]);
    }
}

SatNode* findNode(SatNode* root, char* name) {
    if (!root) return NULL;
    if (strcmp(root->name, name) == 0) return root;

    SatNode* st = findNode(root->st, name);
    if (st) return st;

    SatNode* dr = findNode(root->dr, name);
    if (dr) return dr;

    if (root->multikid) {
        return findNode(root->multikid, name);
    }

    return NULL;
}

int findDistance(SatNode* node1, SatNode* node2) {
    if (!node1 || !node2) return -1;

    SatNode* path1[1000];
    SatNode* path2[1000];
    int len1 = 0, len2 = 0;

    SatNode* temp = node1;
    while (temp) {
        path1[len1++] = temp;
        temp = temp->parent;
    }

    temp = node2;
    while (temp) {
        path2[len2++] = temp;
        temp = temp->parent;
    }

    int i = len1 - 1;
    int j = len2 - 1;
    while (i >= 0 && j >= 0 && path1[i] == path2[j]) {
        i--;
        j--;
    }
    return (i + 1) + (j + 1);
}

void addMultiwayTree(FILE* input, SatNode* root) {
    int n;
    fscanf(input, "%d", &n);

    for (int i = 0; i < n; i++) {
        char parentName[NUME_MAX_LEN];
        char childRootName[NUME_MAX_LEN];
        int childRootFreq;

        fscanf(input, "%s", parentName);
        fscanf(input, "%d %s", &childRootFreq, childRootName);

        SatNode* parent = findNode(root, parentName);
        if (parent) {
            SatNode* childRoot = createSatNode(childRootName, childRootFreq);
            parent->multikid = childRoot;
            childRoot->parent = parent;

            int parentCnt;
            fscanf(input, "%d", &parentCnt);

            for (int j = 0; j < parentCnt; j++) {
                char currentParentName[NUME_MAX_LEN];
                fscanf(input, "%s", currentParentName);

                SatNode* currentParent = findNode(childRoot, currentParentName);
                if (!currentParent) {
                    if (strcmp(childRootName, currentParentName) == 0) {
                        currentParent = childRoot;
                    } else {
                        continue;
                    }
                }

                int childCnt;
                fscanf(input, "%d", &childCnt);

                for (int k = 0; k < childCnt; k++) {
                    int childFreq;
                    char childName[NUME_MAX_LEN];
                    fscanf(input, "%d %s", &childFreq, childName);

                    SatNode* child = createSatNode(childName, childFreq);
                    if (currentParent->st == NULL) {
                        currentParent->st = child;
                    } else {
                        SatNode* lastChild = currentParent->st;
                        while (lastChild->dr) {
                            lastChild = lastChild->dr;
                        }
                        lastChild->dr = child;
                    }
                    child->parent = currentParent;
                }
            }
        }
    }
}

void distanceTask(FILE* input, FILE* output, SatNode* root) {
    char node1Name[NUME_MAX_LEN], node2Name[NUME_MAX_LEN];
    fscanf(input, "%s %s", node1Name, node2Name);

    SatNode* node1 = findNode(root, node1Name);
    SatNode* node2 = findNode(root, node2Name);

    if (node1 && node2) {
        int distance = findDistance(node1, node2);
        fprintf(output, "%d\n", distance);
    } else {
        fprintf(output, "-1\n");
    }
}
SatNode* createSatNode(char* name, int freq) {
    SatNode* node = (SatNode*)malloc(sizeof(SatNode));
    strncpy(node->name, name, NUME_MAX_LEN);
    node->freq = freq;
    node->st = node->dr = node->parent = node->multikid = NULL;
    return node;
}

void freeTree(SatNode* root) {
    if (!root) return;
    freeTree(root->st);
    freeTree(root->dr);
    freeTree(root->multikid);
    free(root);
}

SatNode* findSat(SatNode* root, char* name) {
    if (!root) return NULL;
    if (strcmp(root->name, name) == 0) return root;

    SatNode* st = findSat(root->st, name);
    if (st) return st;

    SatNode* dr = findSat(root->dr, name);
    if (dr) return dr;

    return NULL;
}