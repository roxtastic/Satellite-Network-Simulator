/*Tololoi Ilinca-Roxana, 321CB*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"
#include "utils.h"

int main(int argc, char* argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s [-c1|-c2|-c3|-c4|-c5] input_file output_file\n", argv[0]);
        return 1;
    }

    FILE* input = fopen(argv[2], "r");
    FILE* output = fopen(argv[3], "w");
    if (!input || !output) {
        fprintf(stderr, "Error opening files\n");
        return 1;
    }

    SatNode* root = NULL;

    if (strcmp(argv[1], "-c1") == 0) {
        root = buildSatTree(input);
        printLvlOrder(output, root);
    } 
    else if (strcmp(argv[1], "-c2") == 0) {
        root = buildSatTree(input);
        decodeMessage(input, output, root);
    }
    else if (strcmp(argv[1], "-c3") == 0) {
        root = buildSatTree(input);
        encodeSats(input, output, root);
    }
    else if (strcmp(argv[1], "-c4") == 0) {
        root = buildSatTree(input);
        findLCATask(input, output, root);
    }
    else if (strcmp(argv[1], "-c5") == 0) {
        root = buildSatTree(input);
        addMultiwayTree(input, root);
        distanceTask(input, output, root);
    }
    else {
        fprintf(stderr, "Comanda invalida\n");
    }

    freeTree(root);
    fclose(input);
    fclose(output);
    return 0;
}