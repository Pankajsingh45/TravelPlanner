#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define TABLE_SIZE 10
#define MAX_DEST 100
#define MAX_WISHLIST 10
#define MAX_REMINDERS 10

// Structures
typedef struct Destination
{
    char name[50];
    char description[100];
    char interest[50];
    float cost;
    float rating;
} Destination;

typedef struct Node
{
    Destination dest;
    struct Node *next;
} Node;

typedef struct StackNode
{
    Destination dest;
    struct StackNode *next;
} StackNode;

typedef struct User
{
    char username[30];
    char password[30];
    Destination wishlist[MAX_WISHLIST];
    int wishlistCount;
    Node *itinerary;
    char reminders[MAX_REMINDERS][100];
    int reminderCount;
} User;

// Graph adjacency list node for weighted edges
typedef struct AdjListNode
{
    int destIndex;
    int distance;
    struct AdjListNode *next;
} AdjListNode;

// Graph adjacency list
typedef struct AdjList
{
    AdjListNode *head;
} AdjList;

// Graph structure
typedef struct Graph
{
    int V; // number of vertices
    AdjList *array;
} Graph;

// Hash Node for interests
typedef struct HashNode
{
    Destination dest;
    struct HashNode *next;
} HashNode;

// Raw destination structure for clean initialization
typedef struct {
    char *name;
    char *description;
    char *interest;
    float cost;
    float rating;
} RawDestination;

// Global Variables
Destination destinations[MAX_DEST]; // unified array for all categories
int destCount = 0;

Destination popularCities[MAX_DEST / 4];
Destination hillStations[MAX_DEST / 4];
Destination beaches[MAX_DEST / 4];
Destination nationalParks[MAX_DEST / 4];
int cityCount = 0, hillStationCount = 0, beachCount = 0, nationalParkCount = 0;

User currentUser;
StackNode *undoStack = NULL;
StackNode *redoStack = NULL;
HashNode *hashTable[TABLE_SIZE] = {NULL};

// Graph pointer
Graph *graph = NULL;

// Function declarations
void signup();
int login();
void mainMenu();
void viewDestinations();
void searchDestination();
void sortDestinations();
void deleteDestination();
void undoDelete();
void redoDelete();
void addToWishlist();
void viewWishlist();
void addItinerary();
void viewItinerary();
void setReminder();
void viewReminders();
void recommendByInterest();
void recommendTopRated();
void addConnection();
void displayGraph();
void showNeighbors();
void shortestPathDijkstra();

int findDestinationIndex(char *name);
void insertToHashTable(Destination dest);

void push(StackNode **stack, Destination dest);
Destination pop(StackNode **stack);

unsigned int hash(char *interest);

int compareDestinations(Destination a, Destination b, int choice);
void quickSort(Destination arr[], int low, int high, int choice);

Graph *createGraph(int V);
AdjListNode *newAdjListNode(int dest, int dist);
void addEdge(Graph *graph, int src, int dest, int dist);

void initializeDestinations();
void addDestinationsToMainArray();

void fillDestinations(Destination destArr[], int *count, RawDestination rawArr[], int rawCount);
void clearStack(StackNode **stack);
void rebuildGraph();

// Raw destination data arrays

RawDestination rawCities[] = {
    {"Delhi", "Capital with Red Fort, Qutub Minar", "city", 5000, 4.5},
    {"Mumbai", "Gateway of India, Bollywood", "city", 8000, 4.7},
    {"Bangalore", "Silicon Valley of India", "city", 7000, 4.6},
    {"Jaipur", "Pink City with Hawa Mahal", "city", 5500, 4.5},
    {"Kolkata", "City of Joy with Howrah Bridge", "city", 6000, 4.4},
    {"Chennai", "Cultural capital with Marina Beach", "city", 6500, 4.3}
};

RawDestination rawHillStations[] = {
    {"Shimla", "Queen of Hills with toy train", "hill station", 6000, 4.6},
    {"Manali", "Himalayan resort with snow activities", "hill station", 6500, 4.6},
    {"Darjeeling", "Tea capital with Kanchenjunga view", "hill station", 7000, 4.5},
    {"Ooty", "Queen of Nilgiris with botanical gardens", "hill station", 6500, 4.4},
    {"Munnar", "Kerala's tea country", "hill station", 7500, 4.7}
};

RawDestination rawBeaches[] = {
    {"Goa", "Beach capital with Portuguese heritage", "beach", 10000, 4.8},
    {"Andaman", "Pristine beaches & cellular jail", "beach", 15000, 4.9},
    {"Kovalam", "Kerala's crescent-shaped beach", "beach", 8000, 4.4},
    {"Puri", "Famous for Jagannath Temple & beach", "beach", 5000, 4.2},
    {"Gokarna", "Peaceful alternative to Goa", "beach", 6000, 4.3}
};

RawDestination rawNationalParks[] = {
    {"Ranthambore", "Best tiger spotting in Rajasthan", "national park", 7000, 4.4},
    {"Jim Corbett", "India's first national park", "national park", 7500, 4.5},
    {"Kaziranga", "Home to one-horned rhinos", "national park", 9000, 4.6},
    {"Sundarbans", "Mangrove forest with royal bengal tigers", "national park", 8500, 4.5}
};

// ------------------- Main -------------------
int main()
{
    initializeDestinations();
    addDestinationsToMainArray();

    // Initialize hash table with these destinations
    for (int i = 0; i < destCount; i++)
    {
        insertToHashTable(destinations[i]);
    }

    // Create graph and add connections
    graph = createGraph(destCount);

    // Original connections
    addEdge(graph, findDestinationIndex("Delhi"), findDestinationIndex("Jaipur"), 280);
    addEdge(graph, findDestinationIndex("Delhi"), findDestinationIndex("Shimla"), 350);
    addEdge(graph, findDestinationIndex("Mumbai"), findDestinationIndex("Goa"), 600);
    addEdge(graph, findDestinationIndex("Shimla"), findDestinationIndex("Manali"), 250);
    addEdge(graph, findDestinationIndex("Jaipur"), findDestinationIndex("Ranthambore"), 400);
    addEdge(graph, findDestinationIndex("Bangalore"), findDestinationIndex("Kovalam"), 700);
    addEdge(graph, findDestinationIndex("Kolkata"), findDestinationIndex("Sundarbans"), 100);
    addEdge(graph, findDestinationIndex("Chennai"), findDestinationIndex("Munnar"), 500);
    addEdge(graph, findDestinationIndex("Manali"), findDestinationIndex("Ranthambore"), 500);
    addEdge(graph, findDestinationIndex("Goa"), findDestinationIndex("Gokarna"), 300);
    
    // Additional connections
    addEdge(graph, findDestinationIndex("Delhi"), findDestinationIndex("Mumbai"), 1400);
    addEdge(graph, findDestinationIndex("Bangalore"), findDestinationIndex("Chennai"), 350);
    addEdge(graph, findDestinationIndex("Mumbai"), findDestinationIndex("Puri"), 1700);
    addEdge(graph, findDestinationIndex("Jaipur"), findDestinationIndex("Delhi"), 280); // Duplicate for clarity
    addEdge(graph, findDestinationIndex("Ooty"), findDestinationIndex("Munnar"), 300);
    addEdge(graph, findDestinationIndex("Darjeeling"), findDestinationIndex("Kolkata"), 600);
    addEdge(graph, findDestinationIndex("Andaman"), findDestinationIndex("Chennai"), 1200);
    addEdge(graph, findDestinationIndex("Jim Corbett"), findDestinationIndex("Delhi"), 250);
    addEdge(graph, findDestinationIndex("Kaziranga"), findDestinationIndex("Kolkata"), 800);
    addEdge(graph, findDestinationIndex("Gokarna"), findDestinationIndex("Bangalore"), 450);

    printf("<==================== Welcome to Travel Planner =====================>\n");
    printf("\n");
    printf("================<%d popular Indian destinations>===================== n", destCount);
 printf("\n");
 printf("<========= Featuring Cities, Hill Stations, Beaches, and National Parks========>");
 printf("\n");
    while (1)
    {
        printf("\n1. Sign Up\n2. Login\n3. Exit\nChoose: ");
        int choice;
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            signup();
            break;
        case 2:
            if (login())
                mainMenu();
            break;
        case 3:
            printf("Goodbye!\n");
            exit(0);
        default:
            printf("Invalid option.\n");
        }
    }
    return 0;
}

// ------------------- Initialize Destinations Using Helper -------------------
void initializeDestinations()
{
    cityCount = hillStationCount = beachCount = nationalParkCount = 0;
    fillDestinations(popularCities, &cityCount, rawCities, sizeof(rawCities) / sizeof(rawCities[0]));
    fillDestinations(hillStations, &hillStationCount, rawHillStations, sizeof(rawHillStations) / sizeof(rawHillStations[0]));
    fillDestinations(beaches, &beachCount, rawBeaches, sizeof(rawBeaches) / sizeof(rawBeaches[0]));
    fillDestinations(nationalParks, &nationalParkCount, rawNationalParks, sizeof(rawNationalParks) / sizeof(rawNationalParks[0]));
}

// ------------------- Fill Destinations Helper -------------------
void fillDestinations(Destination destArr[], int *count, RawDestination rawArr[], int rawCount)
{
    for (int i = 0; i < rawCount; i++)
    {
        strncpy(destArr[*count].name, rawArr[i].name, sizeof(destArr[*count].name) -1);
        destArr[*count].name[sizeof(destArr[*count].name)-1] = '\0';
        strncpy(destArr[*count].description, rawArr[i].description, sizeof(destArr[*count].description)-1);
        destArr[*count].description[sizeof(destArr[*count].description)-1] = '\0';
        strncpy(destArr[*count].interest, rawArr[i].interest, sizeof(destArr[*count].interest)-1);
        destArr[*count].interest[sizeof(destArr[*count].interest)-1] = '\0';
        destArr[*count].cost = rawArr[i].cost;
        destArr[*count].rating = rawArr[i].rating;
        (*count)++;
    }
}

// ------------------- Combine All Destinations Into Unified Array -------------------
void addDestinationsToMainArray()
{
    int index = 0;
    for (int i = 0; i < cityCount; i++)
        destinations[index++] = popularCities[i];
    for (int i = 0; i < hillStationCount; i++)
        destinations[index++] = hillStations[i];
    for (int i = 0; i < beachCount; i++)
        destinations[index++] = beaches[i];
    for (int i = 0; i < nationalParkCount; i++)
        destinations[index++] = nationalParks[i];
    destCount = index;
}

// ------------------- Main Menu -------------------
void mainMenu()
{
    int choice;
    while (1)
    {
        printf("\n<=========================== Main Menu ==================================>\n");
        printf("1. View Destinations\n2. Search Destination\n3. Sort Destinations\n");
        printf("4. Delete Destination\n5. Undo Delete\n6. Redo Delete\n7. Add to Wishlist\n8. View Wishlist\n");
        printf("9. Add to Itinerary\n10. View Itinerary\n11. Set Reminder\n12. View Reminders\n");
        printf("13. Recommend by Interest\n14. Top Rated Recommendations\n");
        printf("15. Travel Information Search\n16. Add Connection Between Destinations \n");
        printf("17. Display Destination Connections \n18. Show Connected Destinations (Neighbors)\n");
        printf("19. Find Shortest Path Between Destinations \n20. Logout\n");
        printf("Choose: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            viewDestinations();
            break;
        case 2:
            searchDestination();
            break;
        case 3:
            sortDestinations();
            break;
        case 4:
            deleteDestination();
            break;
        case 5:
            undoDelete();
            break;
        case 6:
            redoDelete();
            break;
        case 7:
            addToWishlist();
            break;
        case 8:
            viewWishlist();
            break;
        case 9:
            addItinerary();
            break;
        case 10:
            viewItinerary();
            break;
        case 11:
            setReminder();
            break;
        case 12:
            viewReminders();
            break;
        case 13:
            recommendByInterest();
            break;
        case 14:
            recommendTopRated();
            break;
        case 15:
            searchDestination();
            break;
        case 16:
            addConnection();
            break;
        case 17:
            displayGraph();
            break;
        case 18:
            showNeighbors();
            break;
        case 19:
            shortestPathDijkstra();
            break;
        case 20:
            printf("Logged out.\n");
            return;
        default:
            printf("Invalid option.\n");
        }
    }
}

// ------------------- Core Functions -------------------
void signup()
{
    printf("Create username: ");
    scanf("%s", currentUser.username);
    printf("Create password: ");
    scanf("%s", currentUser.password);
    currentUser.wishlistCount = 0;
    currentUser.itinerary = NULL;
    currentUser.reminderCount = 0;
    printf("Signup successful! Please login.\n");
}

int login()
{
    char user[30], pass[30];
    printf("Username: ");
    scanf("%s", user);
    printf("Password: ");
    scanf("%s", pass);
    if (strcmp(user, currentUser.username) == 0 && strcmp(pass, currentUser.password) == 0)
    {
        printf("Login successful!\n");
        return 1;
    }
    else
    {
        printf("Incorrect username or password.\n");
        return 0;
    }
}

// ------------------- Destination Management -------------------
void viewDestinations()
{
    if (destCount == 0)
    {
        printf("No destinations available.\n");
        return;
    }
    printf("\nDestinations:\n");
    for (int i = 0; i < destCount; i++)
    {
        printf("%d. %s - %s | %s | Cost: %.2f | Rating: %.1f\n", i + 1,
               destinations[i].name, destinations[i].description, destinations[i].interest,
               destinations[i].cost, destinations[i].rating);
    }
}

void searchDestination()
{
    char search[50];
    printf("Enter name to search: ");
    scanf("%s", search);
    for (int i = 0; i < destCount; i++)
    {
        if (strcmp(destinations[i].name, search) == 0)
        {
            printf("Found: %s - %s | %s | Cost: %.2f | Rating: %.1f\n",
                   destinations[i].name, destinations[i].description,
                   destinations[i].interest, destinations[i].cost, destinations[i].rating);
            return;
        }
    }
    printf("Destination not found.\n");
}

int compareDestinations(Destination a, Destination b, int choice)
{
    if (choice == 1) // Name
        return strcmp(a.name, b.name);
    else if (choice == 2) // Cost
        return (a.cost > b.cost) - (a.cost < b.cost);
    return 0;
}
void quickSort(Destination arr[], int low, int high, int choice)
{
    if (low < high)
    {
        int i = low - 1;
        Destination pivot = arr[high];
        for (int j = low; j < high; j++)
        {
            if (compareDestinations(arr[j], pivot, choice) < 0)
            {
                i++;
                Destination temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        Destination temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        int pi = i + 1;

        quickSort(arr, low, pi - 1, choice);
        quickSort(arr, pi + 1, high, choice);
    }
}

void sortDestinations()
{
    if (destCount == 0)
    {
        printf("No destinations to sort.\n");
        return;
    }
    int choice;
    printf("Sort by: 1. Name  2. Cost\nChoose: ");
    scanf("%d", &choice);

    if (choice != 1 && choice != 2)
    {
        printf("Invalid choice.\n");
        return;
    }

    quickSort(destinations, 0, destCount - 1, choice);
    printf("Destinations sorted.\n");
}

void deleteDestination()
{
    if (destCount == 0)
    {
        printf("No destinations to delete.\n");
        return;
    }
    int index;
    viewDestinations();
    printf("Enter destination number to delete: ");
    scanf("%d", &index);
    if (index < 1 || index > destCount)
    {
        printf("Invalid index.\n");
        return;
    }
    index--;

    push(&undoStack, destinations[index]);

    clearStack(&redoStack); // clear redo stack on new action

    for (int i = index; i < destCount - 1; i++)
    {
        destinations[i] = destinations[i + 1];
    }
    destCount--;

    rebuildGraph();

    printf("Destination deleted.\n");
}

void undoDelete()
{
    if (undoStack == NULL)
    {
        printf("Nothing to undo.\n");
        return;
    }
    Destination dest = pop(&undoStack);
    destinations[destCount++] = dest;
    insertToHashTable(dest);
    push(&redoStack, dest);

    rebuildGraph();

    printf("Undo successful.\n");
}

void redoDelete()
{
    if (redoStack == NULL)
    {
        printf("Nothing to redo.\n");
        return;
    }
    Destination dest = pop(&redoStack);
    // Remove dest from destinations
    int idx = -1;
    for (int i = 0; i < destCount; i++)
    {
        if (strcmp(destinations[i].name, dest.name) == 0)
        {
            idx = i;
            break;
        }
    }
    if (idx != -1)
    {
        for (int i = idx; i < destCount - 1; i++)
        {
            destinations[i] = destinations[i + 1];
        }
        destCount--;
    }
    push(&undoStack, dest);

    rebuildGraph();

    printf("Redo successful.\n");
}

// ------------------- Wishlist -------------------
void addToWishlist()
{
    if (currentUser.wishlistCount >= MAX_WISHLIST)
    {
        printf("Wishlist full.\n");
        return;
    }
    char name[50];
    printf("Enter destination to add to wishlist: ");
    scanf("%s", name);
    int idx = findDestinationIndex(name);
    if (idx == -1)
    {
        printf("Destination not found.\n");
        return;
    }
    currentUser.wishlist[currentUser.wishlistCount++] = destinations[idx];
    printf("Added to wishlist.\n");
}

void viewWishlist()
{
    if (currentUser.wishlistCount == 0)
    {
        printf("Wishlist empty.\n");
        return;
    }
    printf("Your Wishlist:\n");
    for (int i = 0; i < currentUser.wishlistCount; i++)
    {
        printf("%d. %s\n", i + 1, currentUser.wishlist[i].name);
    }
}

// ------------------- Itinerary -------------------
void addItinerary()
{
    char name[50];
    printf("Enter destination to add to itinerary: ");
    scanf("%s", name);
    int idx = findDestinationIndex(name);
    if (idx == -1)
    {
        printf("Destination not found.\n");
        return;
    }
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->dest = destinations[idx];
    newNode->next = NULL;

    if (currentUser.itinerary == NULL)
    {
        currentUser.itinerary = newNode;
    }
    else
    {
        Node *temp = currentUser.itinerary;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    printf("Destination added to itinerary.\n");
}

void viewItinerary()
{
    if (currentUser.itinerary == NULL)
    {
        printf("Itinerary empty.\n");
        return;
    }
    printf("Your Itinerary:\n");
    Node *temp = currentUser.itinerary;
    while (temp != NULL)
    {
        printf("- %s\n", temp->dest.name);
        temp = temp->next;
    }
}

// ------------------- Reminders -------------------
void setReminder()
{
    if (currentUser.reminderCount >= MAX_REMINDERS)
    {
        printf("Reminder limit reached.\n");
        return;
    }
    char name[50];
    printf("Enter destination for reminder: ");
    scanf("%s", name);
    int idx = findDestinationIndex(name);
    if (idx == -1)
    {
        printf("Destination not found.\n");
        return;
    }
    
    char reminder[100];
    printf("Enter reminder note (max 100 chars): ");
    getchar(); // Clear input buffer
    fgets(reminder, sizeof(reminder), stdin);
    reminder[strcspn(reminder, "\n")] = '\0'; // Remove newline
    
    snprintf(currentUser.reminders[currentUser.reminderCount++], 100, 
             "Reminder for %s: %s", name, reminder);
    printf("Reminder set successfully.\n");
}

void viewReminders()
{
    if (currentUser.reminderCount == 0)
    {
        printf("No reminders set.\n");
        return;
    }
    printf("Your Reminders:\n");
    for (int i = 0; i < currentUser.reminderCount; i++)
    {
        printf("%d. %s\n", i+1, currentUser.reminders[i]);
    }
}

// ------------------- Recommendations -------------------
void recommendByInterest()
{
    char interest[50];
    printf("Enter interest to get recommendations: ");
    scanf("%s", interest);
    unsigned int idx = hash(interest);
    HashNode *temp = hashTable[idx];
    if (!temp)
    {
        printf("No recommendations for interest '%s'\n", interest);
        return;
    }
    printf("Recommendations for interest '%s':\n", interest);
    while (temp)
    {
        if (strcmp(temp->dest.interest, interest) == 0)
        {
            printf("- %s | Cost: %.2f | Rating: %.1f\n",
                   temp->dest.name, temp->dest.cost, temp->dest.rating);
        }
        temp = temp->next;
    }
}

void recommendTopRated()
{
    if (destCount == 0)
    {
        printf("No destinations available.\n");
        return;
    }
    printf("Top Rated Destinations:\n");
    for (int i = 0; i < destCount; i++)
    {
        if (destinations[i].rating >= 4.0)
        {
            printf("- %s | Rating: %.1f\n", destinations[i].name, destinations[i].rating);
        }
    }
}

// ------------------- Graph (Adjacency List) -------------------
Graph *createGraph(int V)
{
    Graph *graph = (Graph *)malloc(sizeof(Graph));
    graph->V = V;
    graph->array = (AdjList *)malloc(V * sizeof(AdjList));
    for (int i = 0; i < V; i++)
        graph->array[i].head = NULL;
    return graph;
}

AdjListNode *newAdjListNode(int dest, int dist)
{
    AdjListNode *newNode = (AdjListNode *)malloc(sizeof(AdjListNode));
    newNode->destIndex = dest;
    newNode->distance = dist;
    newNode->next = NULL;
    return newNode;
}

void addEdge(Graph *graph, int src, int dest, int dist)
{
    if (src < 0 || src >= graph->V || dest < 0 || dest >= graph->V)
    {
        printf("Invalid indices for connection.\n");
        return;
    }

    AdjListNode *newNode = newAdjListNode(dest, dist);
    newNode->next = graph->array[src].head;
    graph->array[src].head = newNode;

    // Since undirected graph, add edge both ways
    newNode = newAdjListNode(src, dist);
    newNode->next = graph->array[dest].head;
    graph->array[dest].head = newNode;
}

// ------------------- Enhanced Display Graph Function -------------------
void displayGraph()
{
    if (graph == NULL || graph->V == 0)
    {
        printf("Graph is empty. No connections available.\n");
        return;
    }
    
    printf("\n=== Destination Connections ===\n");
    printf("(Format: Source -> Destination (Distance))\n\n");
    
    // To avoid printing duplicate connections (since graph is undirected)
    int *printed = (int *)calloc(graph->V * graph->V, sizeof(int));
    
    for (int i = 0; i < graph->V; i++)
    {
        AdjListNode *temp = graph->array[i].head;
        while (temp != NULL)
        {
            // Only print if not already printed in reverse
            if (!printed[i * graph->V + temp->destIndex] && 
                !printed[temp->destIndex * graph->V + i])
            {
                printf("%-15s -> %-15s (Distance: %d)\n", 
                       destinations[i].name, 
                       destinations[temp->destIndex].name, 
                       temp->distance);
                
                // Mark as printed
                printed[i * graph->V + temp->destIndex] = 1;
            }
            temp = temp->next;
        }
    }
    
    free(printed);
}

void showNeighbors()
{
    char name[50];
    printf("Enter destination to show neighbors: ");
    scanf("%s", name);
    int idx = findDestinationIndex(name);
    if (idx == -1)
    {
        printf("Destination not found.\n");
        return;
    }
    if (graph == NULL)
    {
        printf("No connections available.\n");
        return;
    }
    printf("Neighbors of %s:\n", name);
    AdjListNode *temp = graph->array[idx].head;
    if (!temp)
        printf("No neighbors.\n");
    while (temp)
    {
        printf("- %s (Distance: %d)\n", destinations[temp->destIndex].name, temp->distance);
        temp = temp->next;
    }
}

// ------------------- Dijkstra Algorithm -------------------
void shortestPathDijkstra()
{
    if (destCount == 0)
    {
        printf("No destinations available.\n");
        return;
    }
    if (graph == NULL || graph->V == 0)
    {
        printf("No connections available. Add connections first.\n");
        return;
    }
    char startName[50], endName[50];
    printf("Enter start destination: ");
    scanf("%s", startName);
    int start = findDestinationIndex(startName);
    if (start == -1)
    {
        printf("Start destination not found.\n");
        return;
    }
    printf("Enter end destination: ");
    scanf("%s", endName);
    int end = findDestinationIndex(endName);
    if (end == -1)
    {
        printf("End destination not found.\n");
        return;
    }

    int dist[graph->V];
    int prev[graph->V];
    int visited[graph->V];

    for (int i = 0; i < graph->V; i++)
    {
        dist[i] = INT_MAX;
        prev[i] = -1;
        visited[i] = 0;
    }
    dist[start] = 0;

    for (int i = 0; i < graph->V - 1; i++)
    {
        int u = -1, minDist = INT_MAX;
        for (int j = 0; j < graph->V; j++)
        {
            if (!visited[j] && dist[j] < minDist)
            {
                u = j;
                minDist = dist[j];
            }
        }
        if (u == -1)
            break;
        visited[u] = 1;

        AdjListNode *temp = graph->array[u].head;
        while (temp != NULL)
        {
            int v = temp->destIndex;
            int weight = temp->distance;
            if (!visited[v] && dist[u] != INT_MAX && dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;
                prev[v] = u;
            }
            temp = temp->next;
        }
    }

    if (dist[end] == INT_MAX)
    {
        printf("No path found between %s and %s.\n", startName, endName);
        return;
    }

    // Reconstruct path
    int path[graph->V];
    int count = 0;
    for (int at = end; at != -1; at = prev[at])
    {
        path[count++] = at;
    }

    printf("Shortest path from %s to %s (distance = %d):\n", startName, endName, dist[end]);
    for (int i = count - 1; i >= 0; i--)
    {
        printf("%s", destinations[path[i]].name);
        if (i > 0)
            printf(" -> ");
    }
    printf("\n");
}

// ------------------- Helper Functions -------------------
int findDestinationIndex(char *name)
{
    for (int i = 0; i < destCount; i++)
    {
        if (strcmp(destinations[i].name, name) == 0)
            return i;
    }
    return -1;
}

void insertToHashTable(Destination dest)
{
    unsigned int index = hash(dest.interest);
    HashNode *newNode = (HashNode *)malloc(sizeof(HashNode));
    newNode->dest = dest;
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

unsigned int hash(char *interest)
{
    unsigned int hashVal = 0;
    for (int i = 0; interest[i] != '\0'; i++)
    {
        hashVal = (hashVal * 31) + interest[i];
    }
    return hashVal % TABLE_SIZE;
}

// ------------------- Undo/Redo Stack -------------------
void push(StackNode **stack, Destination dest)
{
    StackNode *newNode = (StackNode *)malloc(sizeof(StackNode));
    newNode->dest = dest;
    newNode->next = *stack;
    *stack = newNode;
}

Destination pop(StackNode **stack)
{
    if (*stack == NULL)
    {
        Destination empty;
        memset(&empty, 0, sizeof(Destination));
        return empty;
    }
    StackNode *temp = *stack;
    Destination dest = temp->dest;
    *stack = temp->next;
    free(temp);
    return dest;
}

void clearStack(StackNode **stack)
{
    while (*stack != NULL)
    {
        StackNode *temp = *stack;
        *stack = temp->next;
        free(temp);
    }
}

void rebuildGraph()
{
    if (graph != NULL)
    {
        free(graph->array);
        free(graph);
    }
    graph = createGraph(destCount);
}

// ------------------- Add Connection Wrapper -------------------
void addConnection()
{
    if (destCount < 2)
    {
        printf("Add at least 2 destinations before adding connections.\n");
        return;
    }
    char srcName[50], destName[50];
    int dist;

    printf("Enter source destination: ");
    scanf("%s", srcName);
    int src = findDestinationIndex(srcName);
    if (src == -1)
    {
        printf("Source destination not found.\n");
        return;
    }
    printf("Enter destination: ");
    scanf("%s", destName);
    int dest = findDestinationIndex(destName);
    if (dest == -1)
    {
        printf("Destination not found.\n");
        return;
    }
    printf("Enter distance: ");
    scanf("%d", &dist);
    if (dist <= 0)
    {
        printf("Distance must be positive.\n");
        return;
    }

    addEdge(graph, src, dest, dist);
    printf("Connection added between %s and %s with distance %d.\n", srcName, destName, dist);
}
