#include "i240050_i240059_Project.cpp" //import the implementation file
#include <exception>
#include <vector>

#ifndef BOLD // bold text and color codes, also checks if bold is already defined
#define RESET "\033[0m"
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define BLUE "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN "\033[1;36m"
#define WHITE "\033[1;37m"
#define BOLD "\033[1m"
#define BG_BLUE "\033[44;1;37m" // bg blue and text white
#endif

string cleanString(string s)
{
    while (!s.empty() && isspace(s.front()))
    {                  // remoces spaces at the start of the string
        s.erase(0, 1); // delete character at index 0 i.e. spaces
    }
    while (!s.empty())
    {                               // removing spaces at the end
        unsigned char c = s.back(); // last character
        if (isspace(c) || c == 160 || c == 194)
        {                 // invisible characters and spaces
            s.pop_back(); // delete them
        }
        else
        {
            break; // real letter or numbers
        }
    }
    return s; // return the cleaned string
}

vector<string> parseCsvRow(const string &line)
{
    vector<string> fields;
    string field;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i)
    {
        const char c = line[i];
        if (c == '"')
        {
            if (inQuotes && i + 1 < line.size() && line[i + 1] == '"')
            {
                field += '"';
                ++i;
            }
            else
            {
                inQuotes = !inQuotes;
            }
        }
        else if (c == ',' && !inQuotes)
        {
            fields.push_back(field);
            field.clear();
        }
        else
        {
            field += c;
        }
    }
    fields.push_back(field);
    return fields;
}

void printHeader()
{ // function to print a beautiful box before the menu
    cout << BG_BLUE << BOLD << "\xC9\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xBB" << RESET << "\n";
    cout << BG_BLUE << BOLD << "\xBA                                              \xBA" << RESET << "\n";
    cout << BG_BLUE << BOLD << "\xBA  [O]   MOVIE DATA MANAGER SYSTEM   [O]       \xBA" << RESET << "\n";
    cout << BG_BLUE << BOLD << "\xBA                                              \xBA" << RESET << "\n";
    cout << BG_BLUE << BOLD << "\xC8\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xBC" << RESET << "\n";
} // \xC9 is the top left corner, \xCD is the horizontal line, \xBB is the top right corner, \xBA is the vertical line

int main()
{

    AVL avl;                 // tree to store movies
    HashTableActor hashA;    // hash table for actors
    HashTableGenre hashG;    // hash table for genres
    HashTableDirector hashD; // hash table for directors
    Graph graph;             // graph for recommendations and paths

    ifstream file("movie.csv"); // open the csv file
    if (!file.is_open())
    { // file does not exist
        cout << RED << "Error: Could not open movie_metadata.csv" << RESET << endl;
        return 0;
    }

    string line;
    getline(file, line); // ignore the first line

    int titleCol = 11;       // column 11 holds names
    int actor1Col = 10;      // column 10 holds actors
    int actor2Col = 6;       // column 6 holds actors
    int actor3Col = 14;      // column 14 holds actors
    int genreCol = 9;        // column 9 holds genres
    int directorCol = 1;     // column 1 holds directors
    int releaseYearCol = 23; // column 23 holds release year
    int ratingCol = 25;      // column 25 holds rating
    int i = 0;
    int csvRowNumber = 1;

    while (getline(file, line))
    {
        ++csvRowNumber;
        vector<string> fields = parseCsvRow(line);
        const size_t requiredColumns = 26;
        if (fields.size() < requiredColumns)
        {
            cerr << "Skipping malformed CSV row " << csvRowNumber
                 << ": expected at least " << requiredColumns << " columns, found "
                 << fields.size() << endl;
            continue;
        }

        string title = cleanString(fields[titleCol]); // stores columns in strings
        if (title.empty())
        {
            cerr << "Skipping CSV row " << csvRowNumber << ": title is empty" << endl;
            continue;
        }
        string actor1 = fields[actor1Col];
        string actor2 = fields[actor2Col];
        string actor3 = fields[actor3Col];
        string genre = fields[genreCol];
        string director = cleanString(fields[directorCol]);
        string releaseYear = fields[releaseYearCol];
        string rating = fields[ratingCol];

        float ratingFloat = 0.0f;
        int releaseYearInt = 0;
        try
        {
            if (!rating.empty()) ratingFloat = stof(rating);
            if (!releaseYear.empty()) releaseYearInt = stoi(releaseYear);
        }
        catch (const exception &error)
        {
            cerr << "Skipping CSV row " << csvRowNumber << ": invalid rating/year ("
                 << error.what() << ")" << endl;
            continue;
        }
        ActorNode *actorList = nullptr;                                                                       // actors in the movie
        GenreNode *genreList = nullptr;                                                                       // genres of the movie
        MovieNode *movie = new MovieNode(title, actorList, genreList, director, ratingFloat, releaseYearInt); // creating a new movie node
        avl.root = avl.insert(avl.root, movie);                                                               // insert the node into the avl
        hashD.insertDirector(director, movie);                                                                // insert into the director hash table

        if (actor1 != "")
        {
            hashA.insertActor(actor1, movie);            // add to Hash Table
            ActorNode *newActor = new ActorNode(actor1); // create a new node
            newActor->next = movie->actors;              // insert at head in the linked list
            movie->actors = newActor;
        }
        if (actor2 != "")
        { // actor2 added to hash table and linked list
            hashA.insertActor(actor2, movie);
            ActorNode *newActor = new ActorNode(actor2);
            newActor->next = movie->actors;
            movie->actors = newActor;
        }
        if (actor3 != "")
        { // actor3 added to hash table and linked list
            hashA.insertActor(actor3, movie);
            ActorNode *newActor = new ActorNode(actor3);
            newActor->next = movie->actors;
            movie->actors = newActor;
        }

        string tempGen = ""; // split genres
        for (char c : genre)
        { // loop through it
            if (c == '|')
            { // seperator
                if (tempGen != "")
                {                                                 // empty buffer
                    tempGen = cleanString(tempGen);               // clean genre
                    hashG.insertGenre(tempGen, movie);            // insert into hash table
                    GenreNode *newGenre = new GenreNode(tempGen); // create a new node
                    newGenre->next = movie->genres;               // insert into linked list of genres for the movie
                    movie->genres = newGenre;                     // inserting at head
                }
                tempGen = ""; // reset buffer
            }
            else
            {
                tempGen += c; // add characters
            }
        }
        if (tempGen != "")
        {                                   // last genre
            tempGen = cleanString(tempGen); // same procedure
            hashG.insertGenre(tempGen, movie);
            GenreNode *newGenre = new GenreNode(tempGen);
            newGenre->next = movie->genres;
            movie->genres = newGenre;
        }

        i++;
    }

    file.close(); // close file
    cout << GREEN << " [V] Dataset Loaded! Total Movies: " << i << RESET << endl
         << endl; // 5043 movies loaded

    int choice;
    string input, input2;

    while (true)
    {
        cout << endl;
        printHeader(); // blue header
        // menu choices
        cout << BOLD << " 1." << RESET << GREEN << " Search Movie by Title [O]" << RESET << "\n";
        cout << BOLD << " 2." << RESET << GREEN << " Search by Actor (^_^)" << RESET << "\n";
        cout << BOLD << " 3." << RESET << GREEN << " Search by Genre <+>" << RESET << "\n";
        cout << BOLD << " 4." << RESET << GREEN << " Search by Director [^-^] " << RESET << "\n";
        cout << BOLD << " 5." << RESET << GREEN << " Search by Year [Y]" << RESET << "\n";
        cout << BOLD << " 6." << RESET << GREEN << " Search by Rating (*)" << RESET << "\n";
        cout << BOLD << " 7." << RESET << MAGENTA << " Get Recommendations (BFS) <3" << RESET << "\n";
        cout << BOLD << " 8." << RESET << MAGENTA << " Find Shortest Path ==>" << RESET << "\n";
        cout << BOLD << " 9." << RESET << YELLOW << " Update Movie Rating [U]" << RESET << "\n";
        cout << BOLD << " 10." << RESET << RED << " Delete a Movie [X]" << RESET << "\n";
        cout << BOLD << " 11." << RESET << RED << " Exit [X]" << RESET << "\n";
        cout << CYAN << " >> Enter Choice: " << RESET;
        cin >> choice;
        cin.ignore(); // clear input buffer

        if (choice == 1)
        {
            cout << "Enter Movie Title: "; // searching by movie
            getline(cin, input);
            input = cleanString(input);                      // clean input
            MovieNode *result = avl.search(avl.root, input); // search in AVL O(log n)
            if (!result)
                cout << RED << " [X] Movie not found.\n"
                     << RESET; // returned null
        }
        else if (choice == 2)
        {
            cout << "Enter Actor Name: "; // search for actors movies
            getline(cin, input);
            input = cleanString(input);  // clean the input
            hashA.searchAndPrint(input); // search the actor in the hash table
        }
        else if (choice == 3)
        { // search for genres
            cout << "Enter Genre: ";
            getline(cin, input);
            input = cleanString(input);  // clean input
            hashG.searchAndPrint(input); // search the genres and all movies in it
        }
        else if (choice == 4)
        { // search for director
            cout << "Enter Director Name: ";
            getline(cin, input);
            input = cleanString(input);  // clean the input
            hashD.searchAndPrint(input); // search the director and all movies he/she directed
        }
        else if (choice == 5)
        { // search by release year
            int year;
            cout << "Enter Release Year: ";
            cin >> year;
            bool found = false;
            cout << "\n>>> Movies from " << year << " <<<\n";
            avl.searchByYear(avl.root, year, found); // display all movies by release year
            if (!found)
                cout << RED << " [X] No movies found for this year.\n"
                     << RESET; // bool returned as false
        }
        else if (choice == 6)
        { // min max rating
            float minR, maxR;
            cout << "Enter Min Rating (0.0 - 10.0): ";
            cin >> minR; // minimum threshold
            cout << "Enter Max Rating (0.0 - 10.0): ";
            cin >> maxR; // maximum threshold
            bool found = false;
            cout << "\n>>> Movies Rated " << minR << " to " << maxR << " <<<\n";
            avl.searchByRating(avl.root, minR, maxR, found);
            if (!found)
                cout << RED << " [X] No movies found in this range.\n"
                     << RESET; // bool returned as false
        }
        else if (choice == 7)
        { // recommendations
            cout << "Enter Movie Title: ";
            getline(cin, input);
            input = cleanString(input);                     // clean the input
            MovieNode *start = avl.search(avl.root, input); // does the starting movie exist
            if (start)
            {
                graph.resetVisited(avl.root);                      // reset previous search visited and parents
                graph.recommendMovies(start, hashA, hashG, hashD); // recommend movied based on actors and genres
            }
            else
            {
                cout << RED << " [X] Movie not found.\n"
                     << RESET; // starting movie not found
            }
        }
        else if (choice == 8)
        { // shortest path between two movies
            cout << "Enter First Movie: ";
            getline(cin, input);
            input = cleanString(input); // clean the input
            cout << "Enter Second Movie: ";
            getline(cin, input2);
            input2 = cleanString(input2); // clean the input

            MovieNode *m1 = avl.search(avl.root, input);
            MovieNode *m2 = avl.search(avl.root, input2);
            if (m1 && m2)
            {                                                        // if both movies exist
                graph.resetVisited(avl.root);                        // reset searching
                graph.findShortestPath(m1, m2, hashA, hashG, hashD); // find shortest path based on actors or genres
            }
            else
            {
                cout << RED << " [X] One or both movies not found.\n"
                     << RESET;
            }
        }
        else if (choice == 11)
        { // exit the menu
            cout << RED << " Goodbye!\n"
                 << RESET;
            break;
        }
        else if (choice == 10)
        { // delete a movie from the avl
            cout << "Enter Movie Title to Delete: ";
            getline(cin, input);
            input = cleanString(input);                 // clean the input
            avl.root = avl.deleteNode(avl.root, input); // delete in avl
            cout << GREEN << "The movie has been deleted.\n"
                 << RESET;
        }
        else if (choice == 9)
        { // update rating of a movie
            cout << "Enter Movie Title: ";
            getline(cin, input);
            input = cleanString(input); // clean the input
            MovieNode *result = avl.search(avl.root, input);
            if (result)
            {               // if the movie exists
                float newR; // new rating for it
                cout << "Enter New Rating: ";
                cin >> newR;
                result->updateRating(newR); // update rating for the movie
            }
            else
            {
                cout << RED << "Movie not found.\n"
                     << RESET;
            }
        }
    }
    return 0;
}
