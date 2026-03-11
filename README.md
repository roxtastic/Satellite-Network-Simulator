# Satellite-Network-Simulator
I built a hierarchical satellite communication tree using a MinHeap and binary tree, supporting BFS traversal, path encoding/decoding, Lowest Common Ancestor queries, and distance computation between nodes.

The program supports advanced operations such as:

* Binary tree construction from satellite frequencies
* Breadth-First Search (BFS) traversal
* Binary path decoding
* Reverse path encoding
* Lowest Common Ancestor queries
* Distance computation between satellites

---

# Project Overview

The satellite network is modeled as a **binary tree**, where:

* **Leaf nodes** represent original satellites.
* **Internal nodes** represent merged satellite groups.
* Nodes closer to the **root** have higher data reporting frequencies.

Each new internal satellite node is created by combining two satellites with the **lowest frequencies**.

This construction continues until **all satellites are merged into a single tree**.

---

# Network Construction Algorithm

The satellite hierarchy is built using a **MinHeap**.

Steps:

1. Insert all satellites into a **MinHeap** based on their frequency.
2. Extract the **two satellites with the smallest frequencies**.
3. Create a **new parent satellite**:

   * frequency = sum of both satellites
   * name = concatenation of the left and right satellite names
4. Insert the new parent node back into the heap.
5. Repeat until only **one node remains**.

The final node becomes the **root of the satellite network tree**.

---

# Data Structures

## Satellite Node

Represents a node in the satellite network tree.

```c
typedef struct SatNode {
    char *name;
    int frequency;
    struct SatNode *left;
    struct SatNode *right;
    struct SatNode *parent;
    struct SatNode *multiRoot;
} SatNode;
```

Fields:

* `name` – satellite identifier
* `frequency` – reporting frequency
* `left` – left child
* `right` – right child
* `parent` – pointer to parent node
* `multiRoot` – root reference for the multi-way tree used in requirement 5

---

## HeapNode

Node used inside the MinHeap.

```c
typedef struct HeapNode {
    SatNode *satellite;
} HeapNode;
```

---

## MinHeap

Binary heap used for selecting satellites with minimum frequency.

```c
typedef struct MinHeap {
    HeapNode *array;
    int size;
    int capacity;
} MinHeap;
```

Properties:

* implemented using an **array representation**
* maintains the **MinHeap property**
* parent node frequency ≤ child node frequency

Definitions:

* **capacity** – maximum allocated space
* **size** – number of elements currently stored

---

# Project Structure

```
satellite-network/
│
├── main.c        # Handles input and requirements
├── tree.c        # Binary tree implementation
├── tree.h        # Tree structure definitions
├── utils.h       # MinHeap utilities
└── README.md
```

---

# Implemented Requirements

## Binary Tree Construction and BFS Traversal

Input:

A list of satellites with:

* name
* reporting frequency

Output:

The constructed satellite tree printed using **Breadth-First Search (BFS)**.

BFS traversal explores the tree **level by level**.

Example traversal order:

```
Root
├── Level 1 nodes
├── Level 2 nodes
└── ...
```

---

# Binary Path Decoding

Input:

A binary code sequence.

Rules:

* `0` → move to **left child**
* `1` → move to **right child**

Starting from the **root**, the program traverses the tree according to the code and returns the **leaf node reached**.

Example:

```
Binary code: 010
Traversal:
root → left → right → left
```

---

# Reverse Path Encoding

Input:

A satellite name.

Process:

1. Find the corresponding **leaf node**.
2. Traverse upward using the **parent pointer**.
3. Build the **binary path from leaf to root**.

Output:

Binary path describing the satellite's position in the hierarchy.

---

# Lowest Common Ancestor (LCA)

Input:

Multiple satellites with reported problems.

Goal:

Find their **Lowest Common Ancestor (LCA)**.

Definition:

The LCA is the **closest shared ancestor** of the given nodes in the tree.

In this system, it represents the **closest shared communication node**.

---

# Distance Between Satellites

Each node of the binary tree can be treated as the root of a **multi-way tree**.

The program computes the **distance between two satellites**, defined as:

```
distance = number of edges between the nodes
```

Since all edges have constant length, the distance corresponds to the **number of traversed connections**.

---

# Implemented Algorithms

The project demonstrates several fundamental algorithms:

### Tree Construction

MinHeap-based hierarchical merging.

### BFS Traversal

Level-order exploration of the tree.

### Tree Navigation

Binary path decoding and encoding.

### Lowest Common Ancestor

Efficient ancestor comparison.

### Graph Distance Computation

Edge-based path length calculation.

---

# Compilation

Compile using:

```bash
gcc main.c tree.c -o satellite_network
```

Run the program:

```bash
./satellite_network
```

---

# Key Concepts Demonstrated

This project demonstrates important computer science concepts including:

* Binary trees
* MinHeap implementation
* Hierarchical clustering
* Breadth-first search (BFS)
* Lowest Common Ancestor algorithms
* Pointer-based data structures
* Dynamic memory management in C

---

# Learning Objectives

Through this project I practiced:

* implementing complex tree structures in C
* building priority queues using MinHeap
* designing algorithms for hierarchical systems
* efficient tree traversal techniques
* managing dynamic memory and pointers

---

# Possible Future Improvements

Potential extensions include:

* graphical visualization of the satellite tree
* interactive CLI commands
* faster LCA algorithms (binary lifting)
* persistent storage for satellite data
* improved error handling and validation

---
