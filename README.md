# Movie Data Manager System

This **Movie Data Manager System** is a high-performance C++ application designed to manage, search, and analyze movie metadata efficiently. By utilizing advanced data structures like **AVL Trees**, **Hash Tables**, and **Graphs**, it provides $O(\log n)$ search times and complex relationship mapping between movies.

---

## Features

* **Fast Searching:** Search movies by title using a balanced **AVL Tree** for guaranteed $O(\log n)$ performance.
* **Multi-Criteria Lookups:** Instant access to movies by **Actor**, **Genre**, or **Director** via custom **Hash Tables** utilizing the `djb2` hashing algorithm.
* **Recommendation Engine:** Suggests up to 50 movies based on shared actors, genres, or directors using **Breadth-First Search (BFS)** traversal on a graph.
* **Shortest Path Discovery:** Finds the "degrees of separation" between any two movies by identifying common links using BFS.
* **Data Management:** Support for updating movie ratings and deleting entries while maintaining tree balance.
* **Defensive CSV Loading:** Parses quoted fields and escaped double quotes, checks required columns, and skips rows with malformed numeric values instead of indexing past a fixed-width field array.

---

## Technical Architecture

The system is built on a custom implementation of several fundamental data structures to maximize efficiency.

### Core Data Structures

| Structure | Purpose | Efficiency |
| --- | --- | --- |
| **AVL Tree** | Stores all movie nodes indexed by title. | $O(\log n)$ Search/Insert |
| **Hash Tables** | Three separate tables for Actors, Genres, and Directors. | $O(1)$ Average Lookup |
| **Graph** | Represents movies as nodes and shared attributes as edges. | BFS Traversal |
| **Linked Lists** | Used for collision handling (chaining) and storing attributes. | Dynamic Memory |

---

## Logic & Algorithms

### 1. Balanced Search (AVL)

To prevent the search tree from becoming a linked list, the system performs **LL, RR, LR, and RL rotations** whenever the balancing factor ($height_{left} - height_{right}$) exceeds 1 or falls below -1.

### 2. Hashing (djb2)

The system uses the `djb2` algorithm for string hashing to minimize collisions:


$$hash = ((hash \ll 5) + hash) + character$$

### 3. Graph Traversals (BFS)

The recommendation system treats the dataset as a graph. It performs a **Breadth-First Search**, exploring neighbor movies that share the same Actor, Genre, or Director nodes.

---

## Getting Started

### Prerequisites

* A C++ compiler (GCC, Clang, or MSVC).
* A `movie.csv` file in the root directory.

### Compilation

```bash
g++ i240050_i240059_main.cpp -o MovieManager

```

### Running the Application

```bash
./MovieManager

```

---

## Usage Guide

1. **Load Data:** The system automatically loads the dataset on startup.
2. **Navigate Menu:** Use the numbered options to search for specific movies or browse categories.
3. **Get Recommendations:** Enter a movie title to see a list of similar films connected by the cast or style.
4. **Find Path:** Enter two movies to see how they are linked through the cinematic web.

---

## Contributors

* **Huzaifa Mudassar**
* **i24-0059**
