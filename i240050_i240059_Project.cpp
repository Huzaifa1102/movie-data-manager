#include <iostream>
#include <iomanip> //library for formatting of cout statement
#include <fstream> //for file handling
#include <string>  //for string manipulation
using namespace std;

class MovieList; // these classes are defined here because sometimes code compilation gives error when things are declared after they are called
class MovieNode;
class ActorNode;
class GenreNode;
class DirectorNode;

#ifndef BOLD             // for bold text in menu
#define RESET "\033[0m"  // to reset to default color of terminal
#define RED "\033[1;31m" // all colors for a vibrant menu
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define BLUE "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN "\033[1;36m"
#define WHITE "\033[1;37m"
#define BOLD "\033[1m"
#define BG_BLUE "\033[44;1;37m"
#endif

class MovieNode // each movie is a node
{
public:
    string title;      // name
    ActorNode *actors; // head of the linked list of all actors in this movie
    GenreNode *genres; // head of the linked list of all genres this movie belongs to
    string director;   // director for this movie
    float rating;      // IMDb rating of the movie
    int relyear;       // release year of the movie
    int height;        // height of this node in the tree (for balancing)
    MovieNode *left;   // left/right children in AVL
    MovieNode *right;
    MovieNode *nextMovie; // pointer for next movie in a list
    bool visited;         // if this node is visited in the BFS traversal
    MovieNode *parent;    // in shortest path this node points to the previous movie

    MovieNode(string title, ActorNode *actors, GenreNode *genres, string director, float rating, int relyear)
    { // parameterised constructor
        this->title = title;
        this->actors = actors;
        this->genres = genres;
        this->director = director;
        this->rating = rating;
        this->relyear = relyear;
        this->height = 0; // zero for leaf nodes
        left = nullptr;
        right = nullptr;
        nextMovie = nullptr;
        this->visited = false;
        this->parent = nullptr;
    }

    void displayMovie()
    { // displays a movie, called in other classes
        cout << CYAN << " [O] " << RESET << BOLD << title << RESET
             << YELLOW << "  |  (*) " << rating
             << GREEN << "  |  [Y] " << relyear << RESET << endl;
    }

    void updateRating(float rating)
    { // option for user to update the rating of any movie
        this->rating = rating;
        cout << GREEN << " [V] Rating updated to " << this->rating << endl
             << RESET;
    }
};

class QueueNode // each node in a queue
{
public:
    MovieNode *data;           // pointer to a movie
    QueueNode *next;           // next in queue
    QueueNode(MovieNode *data) // constructor
    {
        this->data = data;
        next = nullptr;
    }
};

class Queue // A queue
{
public:
    QueueNode *front; // head of the queue (dequeue)
    QueueNode *rear;  // tail of the queue (enqueue)
    Queue()
    { // constructor
        front = rear = nullptr;
    }

    ~Queue() // destructor loops through the queue and deletes every node
    {
        while (front)
        {
            QueueNode *temp = front;
            front = front->next;
            delete temp;
        }
    }

    void enqueue(MovieNode *NN) // insert at end
    {
        QueueNode *temp = new QueueNode(NN); // a new node
        if (rear == nullptr)                 // if empty then both pointer point to new node
        {
            front = rear = temp;
            return;
        }
        rear->next = temp; // else adds to rear
        rear = temp;
    }

    MovieNode *dequeue() // delete at head
    {
        if (front == nullptr) // if queue empty
            return nullptr;
        QueueNode *temp = front;
        MovieNode *data = temp->data; // saves data of the movie
        front = front->next;          // front goes ahead
        if (front == nullptr)         // if there was only one node
            rear = nullptr;
        delete temp;
        return data; // return the node dequeued
    }

    bool isEmpty() // is queue empty
    {
        return front == nullptr;
    }
};

struct MovieListNode // movie linked list node
{
    MovieNode *movie;            // node
    MovieListNode *next;         // next
    MovieListNode(MovieNode *NN) // constructor
    {
        movie = NN;
        next = nullptr;
    }
};

class MovieList // list of movies
{
public:
    MovieListNode *head; // head of linked list

    MovieList() // constructor
    {
        head = nullptr;
    }

    ~MovieList() // destroys all nodes
    {
        MovieListNode *current = head;
        while (current)
        {
            MovieListNode *temp = current;
            current = current->next;
            delete temp;
        }
    }

    void insertMovie(MovieNode *movie) // adds movie to head
    {
        if (!movie) // if no movie
            return;
        MovieListNode *NN = new MovieListNode(movie);
        NN->next = head;
        head = NN;
    }
};

class ActorNode // each actor in a movie is a node
{
public:
    string name;           // name of actor
    MovieList *movies;     // all movies containing that actor
    ActorNode *next;       // next actor in hash table
    ActorNode(string name) // constructor
    {
        this->name = name;
        movies = new MovieList();
        next = nullptr;
    }
    ~ActorNode() // destructor
    {
        delete movies;
    }
};

class GenreNode // each genre a movie is in
{
public:
    string genre;           // the genre of the movie
    MovieList *movies;      // all movies in that genre
    GenreNode *next;        // next genre in hash table
    GenreNode(string genre) // constructor
    {
        this->genre = genre;
        movies = new MovieList();
        next = nullptr;
    }
    ~GenreNode() // destructor
    {
        delete movies;
    }
};

class DirectorNode // each director in the hash table
{
public:
    string name;              // name of director
    MovieList *movies;        // all movies this director directed
    DirectorNode *next;       // next in chaining
    DirectorNode(string name) // constructor
    {
        this->name = name;
        movies = new MovieList();
        next = nullptr;
    }
    ~DirectorNode() // destructor
    {
        delete movies;
    }
};

class HashTableActor // searching for a actor
{
public:
    int size = 2003;   // size of the array, 2003 is a prime number
    ActorNode **table; // array of pointers for chaining

    HashTableActor() // constructor
    {
        table = new ActorNode *[size]; // allocates the actor array
        for (int i = 0; i < size; i++)
        {
            table[i] = nullptr; // sets to null
        }
    }

    ~HashTableActor() // destructor
    {
        for (int i = 0; i < size; i++) // loops through each bucket
        {
            ActorNode *current = table[i];
            while (current) // deletes each linked list
            {
                ActorNode *temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table; // deletes the table
    }

    void searchAndPrint(string name) // searches the actor in the hash table and prints it
    {
        int index = hashFunction(name); // index in the table
        ActorNode *temp = table[index];
        bool found = false;
        while (temp != nullptr)
        {
            if (temp->name == name) // until name matches
            {
                cout << GREEN << "\n (^_^) Movies featuring " << WHITE << name << RESET << ":\n";
                MovieListNode *mList = temp->movies->head; // each movie that actor has been in
                while (mList)                              // all movies
                {
                    cout << "  >> " << mList->movie->title << " (" << mList->movie->relyear << ")\n";
                    mList = mList->next;
                }
                found = true;
                break; // break after that actor
            }
            temp = temp->next;
        }
        if (!found) // actor does not exist in database
            cout << RED << " [X] Actor not found in database.\n"
                 << RESET;
    }

    int hashFunction(string name) // djb2 algorithm
    {
        unsigned long hash = 5381;
        for (char c : name)
        {
            hash = ((hash << 5) + hash) + c; // loops through the character, multiplies hash by 33
        }
        return hash % size; // final number modulo table size
    }

    void insertActor(string name, MovieNode *movie)
    {
        if (name.size() == 0 || movie == nullptr) // name invalid or movie does not exist
            return;
        int index = hashFunction(name); // index to be inserted at

        ActorNode *temp = table[index]; // that index in the hash table
        while (temp != nullptr)
        {
            if (temp->name == name)
            {
                temp->movies->insertMovie(movie); // loops through it and inserts if the actor exists
                return;
            }
            temp = temp->next;
        }

        ActorNode *nn = new ActorNode(name); // actor does not exist at that index
        nn->movies->insertMovie(movie);
        nn->next = table[index]; // insert at head for efficiency
        table[index] = nn;
    }
};

class HashTableGenre
{
public:
    int size = 1000;   // less than actors as genres are limited
    GenreNode **table; // array of ptrs for chaining

    HashTableGenre() // constructor
    {
        table = new GenreNode *[size];
        for (int i = 0; i < size; i++) // populating table with nullptr
        {
            table[i] = nullptr;
        }
    }

    ~HashTableGenre() // destructor to deallocate memory
    {
        for (int i = 0; i < size; i++)
        {
            GenreNode *current = table[i]; // that index
            while (current)                // delete the whole linked list at the index
            {
                GenreNode *temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
    }

    void searchAndPrint(string genre) // search for a genre
    {
        int index = hashFunction(genre); // get index
        GenreNode *temp = table[index];
        bool found = false;
        while (temp != nullptr)
        {
            if (temp->genre == genre) // if genre found
            {
                cout << MAGENTA << "\n <+> Movies in Genre '" << WHITE << genre << RESET << "':\n";
                MovieListNode *mList = temp->movies->head; // head to all movies in that genre
                while (mList)
                {
                    cout << "  >> " << mList->movie->title << "\n";
                    mList = mList->next;
                }
                found = true;
                break; // break loop
            }
            temp = temp->next;
        }
        if (!found) // genre not found
            cout << RED << " [X] Genre not found.\n"
                 << RESET;
    }

    int hashFunction(string genre) // same djb2 algo
    {
        unsigned long hash = 5381;
        for (char c : genre)
        {
            hash = ((hash << 5) + hash) + c; // multiplying by 33
        }
        return hash % size;
    }

    void insertGenre(string genre, MovieNode *movie)
    {
        if (genre.size() == 0 || movie == nullptr) // movies does not exist or invalid name
            return;
        int index = hashFunction(genre);

        GenreNode *temp = table[index];
        while (temp != nullptr)
        {
            if (temp->genre == genre) // if movie exists then directly insert
            {
                temp->movies->insertMovie(movie);
                return;
            }
            temp = temp->next;
        }

        GenreNode *nn = new GenreNode(genre); // new genre node
        nn->movies->insertMovie(movie);       // insert at head
        nn->next = table[index];
        table[index] = nn;
    }
};

class HashTableDirector // director hash table for O(1) lookup
{
public:
    int size = 2003;      // prime number
    DirectorNode **table; // array of pointers for chaining in case of different directors at same index in the table

    HashTableDirector() // constructor to populate the array and initialize to null
    {
        table = new DirectorNode *[size];
        for (int i = 0; i < size; i++)
        {
            table[i] = nullptr;
        }
    }

    ~HashTableDirector() // destructor to free allocated memory
    {
        for (int i = 0; i < size; i++)
        {
            DirectorNode *current = table[i]; // delete the linked list at that index too
            while (current)
            {
                DirectorNode *temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
    }

    int hashFunction(string name) // djb2 algorithm function
    {
        unsigned long hash = 5381;           // magic number chosen by Bernstein, it is a arbitrary prime number
        for (char c : name)                  // processes the string character by character
        {                                    // multiplies each character by 33 to convert into numbers
            hash = ((hash << 5) + hash) + c; // hash value evolves by feeding it more numbers
        }
        return hash % size; // causes huge numbers to wrap in between the array size
    }

    void insertDirector(string name, MovieNode *movie) // insert director in hash table
    {
        if (name.size() == 0 || movie == nullptr) // invalid name or movie
            return;
        int index = hashFunction(name); // index

        DirectorNode *temp = table[index];
        while (temp != nullptr)
        {
            if (temp->name == name)
            {
                temp->movies->insertMovie(movie); // if director exists insert movie
                return;
            }
            temp = temp->next;
        }

        DirectorNode *nn = new DirectorNode(name); // new director
        nn->movies->insertMovie(movie);            // insert at head
        nn->next = table[index];
        table[index] = nn;
    }

    void searchAndPrint(string name) // searches for a director and prints all movies he/she directed
    {
        int index = hashFunction(name);
        DirectorNode *temp = table[index]; // goes to that index
        bool found = false;
        while (temp != nullptr)
        {
            if (temp->name == name)
            {
                cout << BLUE << "\n [^-^] Movies Directed by " << WHITE << name << RESET << ":\n";
                MovieListNode *mList = temp->movies->head; // head of movies by that director
                while (mList)                              // loops through the whole movie list of that director
                {
                    cout << "  >> " << mList->movie->title << " (" << mList->movie->relyear << ")\n";
                    mList = mList->next;
                }
                found = true;
                break;
            }
            temp = temp->next;
        }
        if (!found) // director does not exist in database
            cout << RED << " [X] Director not found.\n"
                 << RESET;
    }
};

class AVL
{
public:
    MovieNode *root; // root of the tree
    AVL()
    {
        root = nullptr; // constructor
    }

    void destroyTree(MovieNode *node) // helper function called recursively to destroy all nodes
    {
        if (node)
        {
            destroyTree(node->left);
            destroyTree(node->right);
            ActorNode *currentActor = node->actors;
            while (currentActor) // delete the actors linked list associated with the node
            {
                ActorNode *temp = currentActor;
                currentActor = currentActor->next;
                delete temp;
            }
            GenreNode *currentGenre = node->genres; // delete the genre linked list associated with the node
            while (currentGenre)
            {
                GenreNode *temp = currentGenre;
                currentGenre = currentGenre->next;
                delete temp;
            }
            delete node;
        }
    }

    ~AVL() // destructor
    {
        destroyTree(root);
    }

    int getheight(MovieNode *N) // returns height of a particular node
    {
        if (!N)
            return -1; // nullptr
        return N->height;
    }
    int calculateBalancingFactor(MovieNode *N) // determines if node is balanced or not
    {
        if (!N)
            return 0;                                    // nullptr
        return getheight(N->left) - getheight(N->right); // height of left subtree - right subtree
    } // positive: left heavy, negative: right heavy
    MovieNode *insert(MovieNode *root, MovieNode *NN) // root, new node to insert
    {
        if (!root) // empty tree
        {
            root = NN;
            return root;
        }
        else if (NN->title > root->title) // if greater, traverse to the right
            root->right = insert(root->right, NN);
        else if (NN->title < root->title) // if less traverse to the right
            root->left = insert(root->left, NN);
        else
            return root; // no duplicates allowed

        root->height = max(getheight(root->left), getheight(root->right)) + 1; // updates the height of the current node
        int balance = calculateBalancingFactor(root);                          // then calculates the balancing factor

        if (balance > 1) // left heavy
        {
            if (NN->title < root->left->title) // LL case
                return rightRotation(root);
            else
                return leftRightRotation(root); // LR case
        }
        else if (balance < -1) // right heavy
        {
            if (NN->title > root->right->title) // RR case
                return leftRotation(root);
            else
                return rightLeftRotation(root); // RL case
        }
        return root;
    }

    MovieNode *rightRotation(MovieNode *k1) // LL case
    {
        MovieNode *k2 = k1->left;
        k1->left = k2->right;
        k2->right = k1;
        k1->height = max(getheight(k1->left), getheight(k1->right)) + 1; // updates height
        k2->height = max(getheight(k2->left), getheight(k2->right)) + 1;
        return k2; // return new root
    }

    MovieNode *leftRotation(MovieNode *k1) // RR case
    {
        MovieNode *k2 = k1->right;
        k1->right = k2->left;
        k2->left = k1;
        k1->height = max(getheight(k1->left), getheight(k1->right)) + 1; // update height
        k2->height = max(getheight(k2->left), getheight(k2->right)) + 1;
        return k2; // return new root
    }

    MovieNode *leftRightRotation(MovieNode *k1) // LR case
    {
        k1->left = leftRotation(k1->left); // rotate left first
        return rightRotation(k1);          // then right
    }

    MovieNode *rightLeftRotation(MovieNode *k1) // RL case
    {
        k1->right = rightRotation(k1->right); // rotate right first
        return leftRotation(k1);              // then left
    }

    void searchByYear(MovieNode *root, int year, bool &found) // recursively searches for a movie by its year
    {
        if (!root) // empty
            return;
        searchByYear(root->left, year, found); // inorder searching
        if (root->relyear == year)
        {
            cout << "  >> " << root->title << " (" << YELLOW << root->rating << RESET << ")\n";
            found = true;
        }
        searchByYear(root->right, year, found); // also traverse right
    }

    void searchByRating(MovieNode *root, float minR, float maxR, bool &found) // between a certain threshold of min-max rating
    {
        if (!root) // empty
            return;
        searchByRating(root->left, minR, maxR, found);    // go left
        if (root->rating >= minR && root->rating <= maxR) // falls within the range of ratings
        {
            cout << "  >> " << root->title << " [" << YELLOW << root->rating << RESET << "]\n";
            found = true;
        }
        searchByRating(root->right, minR, maxR, found); // travserse right
    }

    MovieNode *search(MovieNode *root, string title) // standard binary searching
    {
        if (!root) // empty
            return nullptr;
        else if (title > root->title) // traverse right
            return search(root->right, title);
        else if (title < root->title) // else go left
            return search(root->left, title);
        else // found
        {
            root->displayMovie(); // display movie
            return root;
        }
    }

    MovieNode *minValueNode(MovieNode *node) // finds node with minimum value
    {
        MovieNode *current = node;
        while (current->left != nullptr)
            current = current->left;
        return current;
    }

    MovieNode *deleteNode(MovieNode *root, string title) // recursively finds and deletes a node while handling all 3 cases
    {
        if (!root) // empty
            return root;

        if (title < root->title) // go left
            root->left = deleteNode(root->left, title);
        else if (title > root->title) // traverse right
            root->right = deleteNode(root->right, title);
        else
        {
            if ((root->left == nullptr) || (root->right == nullptr)) // either one child or no child
            {
                MovieNode *temp = root->left ? root->left : root->right; // if left exists then left else right
                if (!temp)                                               // no child
                {
                    temp = root;
                    root = nullptr;
                }
                else // either one child
                    *root = *temp;
                delete temp;
            }
            else
            {                                                       // two childs, inorder successor used
                MovieNode *temp = minValueNode(root->right);        // right then minimum value i.e left mose
                root->title = temp->title;                          // copy data into root
                root->right = deleteNode(root->right, temp->title); // delete node
            }
        }

        if (!root)
            return root;

        root->height = 1 + max(getheight(root->left), getheight(root->right)); // update height after deletion
        int balance = calculateBalancingFactor(root);                          // calculate balancing factor with new height

        if (balance > 1 && calculateBalancingFactor(root->left) >= 0) // LL case
            return rightRotation(root);

        if (balance > 1 && calculateBalancingFactor(root->left) < 0) // LR case
        {
            root->left = leftRotation(root->left);
            return rightRotation(root);
        }
        if (balance < -1 && calculateBalancingFactor(root->right) <= 0) // RR case
            return leftRotation(root);

        if (balance < -1 && calculateBalancingFactor(root->right) > 0) // RL case
        {
            root->right = rightRotation(root->right);
            return leftRotation(root);
        }

        return root;
    }
};

class Graph // for recommendations and shortest path
{
public:
    void resetVisited(MovieNode *root) // before every search all visited must be set to false and parents to nullptr
    {
        if (!root)
            return;
        root->visited = false;
        root->parent = nullptr;
        resetVisited(root->left);
        resetVisited(root->right);
    } // prevents distorted results of previous searches from appearing in new search

    void recommendMovies(MovieNode *startNode, HashTableActor &htActor, HashTableGenre &htGenre, HashTableDirector &htDirector) // starting node and hash tables of actors and genre and directors
    {
        if (!startNode) // invalid starting node
            return;

        Queue q;                   // queue to employ BFS (FIFO)
        q.enqueue(startNode);      // enqueue the starting node
        startNode->visited = true; // mark as visited
        // header
        cout << CYAN << "\n--- <3 Recommendations based on '" << startNode->title << "' ---\n"
             << RESET;

        int count = 0;
        int limit = 50; // only 50 recommendations else the terminal becomes too messy

        while (!q.isEmpty() && count < limit) // while recommendations exist and limit not reached, get the next movie from the front of the queue
        {
            MovieNode *current = q.dequeue(); // dequeue the current movie

            ActorNode *currActor = current->actors; // head of the actors linked list in the current movie
            while (currActor)                       // while actors exist
            {
                int index = htActor.hashFunction(currActor->name); // index where the actor exists in the bucket
                ActorNode *globalActor = htActor.table[index];     // go to that bucket in the hash table

                while (globalActor) // travserse the chain to find the actor
                {
                    if (globalActor->name == currActor->name) // if name matches
                    {
                        MovieListNode *listNode = globalActor->movies->head; // head of that actors movies linked list
                        int addedforActor = 0;                               // variable to track how many recommendations for this actor
                        while (listNode && addedforActor < 5)                // loop through the actors linked list of movies
                        {
                            if (count >= limit)
                                return;
                            MovieNode *neighbor = listNode->movie; // this is a neighboring movie
                            if (!neighbor->visited)                // if this movie was not marked
                            {
                                neighbor->visited = true;                                                                                   // mark it as visited
                                cout << "  >> " << neighbor->title << GREEN << " (Same Actor: " << currActor->name << ")" << RESET << endl; // print the recommendation
                                q.enqueue(neighbor);                                                                                        // add to queue to explore its neighbors
                                count++;                                                                                                    // increment count
                                addedforActor++;
                            }
                            listNode = listNode->next; // next movie in the actors filmography
                        }
                        break; // stop searching in the hash chain as the actor is found
                    }
                    globalActor = globalActor->next; // next actor in the chain
                }
                currActor = currActor->next; // next actor in the current movie
            }
            // now for recommendations based on genres
            GenreNode *currGenre = current->genres; // current movies genres
            while (currGenre)                       // loop through every genre this movie is in
            {
                int index = htGenre.hashFunction(currGenre->genre); // hash the genre to find the bucket index
                GenreNode *globalGenre = htGenre.table[index];      // go to that bucket in the hash table
                while (globalGenre)                                 // traverse the chain to find the genre
                {
                    if (globalGenre->genre == currGenre->genre) // found the genre in the database
                    {
                        MovieListNode *listNode = globalGenre->movies->head; // all movies this genre has
                        int addedforGenre = 0;                               // count to track recommendations for this genre
                        while (listNode && addedforGenre < 5)                // loop through the entire movies list with the same genre
                        {
                            if (count >= limit) // limit reached
                                return;
                            MovieNode *neighbor = listNode->movie; // this is a neighbor movie
                            if (!neighbor->visited)                // if we havent seen this movie yet
                            {
                                neighbor->visited = true; // mark it as visited
                                cout << "  >> " << neighbor->title << MAGENTA << " (Same Genre: " << currGenre->genre << ")" << RESET << endl;
                                q.enqueue(neighbor); // enqueue to explore its neighbors
                                count++;             // increment count
                                addedforGenre++;
                            }
                            listNode = listNode->next; // next movie in the genre
                        }
                        break; // stop finding in the chain
                    }
                    globalGenre = globalGenre->next; // move to the next genre in the chain
                }
                currGenre = currGenre->next; // move to the next genre of this movie
            }

            if (current->director != "")
            {                                                           // does director exist
                int index = htDirector.hashFunction(current->director); // find his/her index
                DirectorNode *globalDirector = htDirector.table[index]; // go to the index

                while (globalDirector)
                { // loop through the chain
                    if (globalDirector->name == current->director)
                    {                                                           // name matched
                        MovieListNode *listNode = globalDirector->movies->head; // all movies this director directed
                        int addedForThisDirector = 0;                           // number of movies recommended

                        while (listNode && addedForThisDirector < 5)
                        {
                            if (count >= limit)
                                return;                            // exceeded 50
                            MovieNode *neighbor = listNode->movie; // this movie is a neighbor
                            if (!neighbor->visited)
                            {                             // if it has not been recommended yet
                                neighbor->visited = true; // mark it as visited
                                cout << "  >> " << neighbor->title << BLUE << " (Same Director: " << current->director << ")" << RESET << endl;
                                q.enqueue(neighbor); // enqueue it to find more recommendations from it
                                count++;             // increment count
                                addedForThisDirector++;
                            }
                            listNode = listNode->next; // next movie for this director
                        }
                        break; // name found, stop traversing in chain
                    }
                    globalDirector = globalDirector->next; // next director in chain
                }
            }
        }
    }

    void findShortestPath(MovieNode *m1, MovieNode *m2, HashTableActor &htActor, HashTableGenre &htGenre, HashTableDirector &htDirector) // degree of seperation between movie 1 and movie 2
    {
        if (!m1 || !m2) // if either movie is null
            return;

        Queue q;              // create a queue for BFS
        q.enqueue(m1);        // enqueue the starting movie
        m1->visited = true;   // mark it as visited
        m1->parent = nullptr; // starting node has no parent
        bool found = false;   // tracks if we found the target

        while (!q.isEmpty())
        {
            MovieNode *current = q.dequeue(); // get the next movie
            if (current == m2)                // is this the target movie
            {
                found = true; // found it and stop searching
                break;
            }

            ActorNode *currActor = current->actors; // list of actors in the current movie
            while (currActor)                       // loop through every actor in the movie
            {
                int index = htActor.hashFunction(currActor->name); // find the actors bucketing index
                ActorNode *globalActor = htActor.table[index];     // go to that index in the hash table
                while (globalActor)                                // traverse the chain to find the actor
                {
                    if (globalActor->name == currActor->name) // found the actor
                    {
                        MovieListNode *listNode = globalActor->movies->head; // all movies of that actor
                        while (listNode)                                     // traverse through them
                        {
                            MovieNode *neighbor = listNode->movie; // this is a neighbouring movie
                            if (!neighbor->visited)                // if it was not visited before
                            {
                                neighbor->visited = true;   // mark it as visited
                                neighbor->parent = current; // its parent is the current movie
                                q.enqueue(neighbor);        // add to queue
                            }
                            listNode = listNode->next; // next movie in list
                        }
                        break; // stop finding in chain
                    }
                    globalActor = globalActor->next; // go to next node in chain
                }
                currActor = currActor->next; // next actor in movie
            }

            GenreNode *currGenre = current->genres; // all genres this movie is of
            while (currGenre)                       // loop through them
            {
                int index = htGenre.hashFunction(currGenre->genre); // get their hash index
                GenreNode *globalGenre = htGenre.table[index];      // go to that in the table
                while (globalGenre)                                 // traverse the chain
                {
                    if (globalGenre->genre == currGenre->genre) // found the genre in the chain
                    {
                        MovieListNode *listNode = globalGenre->movies->head; // all movies having that genre
                        while (listNode)                                     // traverse them
                        {
                            MovieNode *neighbor = listNode->movie; // this movie is a neighbor in this list of movies
                            if (!neighbor->visited)                // if it was not marked visited before
                            {
                                neighbor->visited = true;   // mark it as visited
                                neighbor->parent = current; // current movie is its neighbor
                                q.enqueue(neighbor);        // enqueue it for checking its neighbors
                            }
                            listNode = listNode->next; // next movie in the same genre
                        }
                        break; // dont find in chain
                    }
                    globalGenre = globalGenre->next; // next node in chain
                }
                currGenre = currGenre->next; // next genre of the current movie
            }

            if (current->director != "") // does director exist
            {
                int index = htDirector.hashFunction(current->director); // find index in director hash table
                DirectorNode *globalDirector = htDirector.table[index]; // go to that index in the table
                while (globalDirector)
                {
                    if (globalDirector->name == current->director) // names matched
                    {
                        MovieListNode *listNode = globalDirector->movies->head; // head of all movies this director has directed
                        while (listNode)
                        {
                            MovieNode *neighbor = listNode->movie; // this movie is a neighbor
                            if (!neighbor->visited)                // if this movie has not been visited
                            {
                                neighbor->visited = true;
                                neighbor->parent = current; // current is the parent
                                q.enqueue(neighbor);        // enqueue the neighbor to get even more recommendations
                            }
                            listNode = listNode->next;
                        }
                        break; // stop traversing the chain
                    }
                    globalDirector = globalDirector->next; // traverse the chain in the hash table
                }
            }
        }

        if (found)
        {
            cout << GREEN << "\n [V] Shortest Path Found: " << RESET;
            printPath(m2); // call the print function to print the path backwards
            cout << endl;
        }
        else
        {
            cout << RED << "\n [X] No immediate connection found.\n"
                 << RESET; // no connection between the movies
        }
    }

    void printPath(MovieNode *node)
    {
        if (!node) // nullptr
            return;
        if (node->parent) // does this node have a parent
        {
            printPath(node->parent);                          // recursively go up to the parent
            cout << YELLOW << " -> " << RESET << node->title; // after returning prints the title
        } // goes up till the start i.e. movie 1
        else
        {
            cout << node->title; // prints the start node as it has no parent
        }
    }
};