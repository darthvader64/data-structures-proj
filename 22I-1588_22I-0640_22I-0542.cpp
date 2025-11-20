#include <iostream>
#include <fstream>
#include <string>
#include <climits>
using namespace std;

// it creates nodes to form linked list which will further be used to connect nodes to indexes of arrays to create an
// adjacency list. Here nodeid creates a unique id for each time to works.

//--------------------------------------------------------------------------------
//-----------------------------LINKED LIST---------------------------------
//      node1:                                                node2:
//      ______   _________
//      |     id (int)                   |    |     id (int)                   |
//      |      (vertex value)      |    |     (vertex value)        |
//      |     node* next--------|->|     node* next---------|--->NULL
//      --------------------------      --------------------------

// Node for a linked list
class ListNode
{
public:
    int id;                                             // Vertex ID
    ListNode *next;                                     // Pointer to the next node
    ListNode(int nodeId) : id(nodeId), next(nullptr) {} // Constructor
};

// Queue implementation using linked list
class Queue
{
    ListNode *front; // Pointer to the front of the queue
    ListNode *rear;  // Pointer to the rear of the queue
public:
    // Constructor
    Queue() : front(nullptr), rear(nullptr) {}

    // Enqueue operation
    void enqueue(int value)
    {
        ListNode *newNode = new ListNode(value); // Create a new node
        if (rear == nullptr)
        {                           // If the queue is empty
            front = rear = newNode; // Make both front and rear point to the new node
        }
        else
        {                         // If the queue is not empty
            rear->next = newNode; // Link the current rear to the new node
            rear = newNode;       // Update rear to point to the new node
        }
    }

    // Dequeue operation
    void dequeue()
    {
        if (front == nullptr)
        {                                     // If the queue is empty
            cout << "Queue is empty" << endl; // Display a message
        }
        else
        {                           // If the queue is not empty
            ListNode *temp = front; // Store the front node in a temporary pointer
            front = front->next;    // Move front to the next node
            if (front == nullptr)
            {                   // If front becomes null, meaning the queue has become empty
                rear = nullptr; // Update rear to null as well
            }
            delete temp; // Delete the old front node
        }
    }

    // Get the front element of the queue
    int Front()
    {
        if (front == nullptr)
        {              // If the queue is empty
            return -1; // Return -1 (assuming -1 indicates an empty queue)
        }
        return front->id; // Return the ID of the front node
    }

    // Check if the queue is empty
    bool isEmpty()
    {
        return (front == nullptr); // Return true if front is null, indicating an empty queue
    }
};

// Node for the graph
class GraphNode
{
public:
    int id;                                              // Vertex ID
    ListNode *head;                                      // Pointer to the head of the linked list of adjacent vertices
    GraphNode(int nodeId) : id(nodeId), head(nullptr) {} // Constructor

    // Function to add an edge (connection) to this node
    void addEdge(int to)
    {
        ListNode *newNode = new ListNode(to); // Create a new node
        newNode->next = head;                 // Link the new node to the current head
        head = newNode;                       // Update the head to the new node
    }

    // Destructor to delete the linked list
    ~GraphNode()
    {
        ListNode *current = head; // Start from the head
        while (current != nullptr)
        {                             // While there are still nodes
            ListNode *temp = current; // Store the current node in a temporary pointer
            current = current->next;  // Move to the next node
            delete temp;              // Delete the current node
        }
    }
};

// Class representing the grid-based graph
class Grid
{
public:
    int size;            // Size of the grid
    GraphNode **nodes;   // Array of pointers to GraphNode objects
    int **adjacencyList; // Adjacency matrix representing connections between nodes

    // Constructor to initialize the grid
    Grid(int n) : size(n)
    {
        // Allocate memory for the nodes array
        nodes = new GraphNode *[n * n];
        // Allocate memory for the adjacency list
        adjacencyList = new int *[n * n];
        // Initialize nodes and adjacency list
        for (int i = 0; i < n * n; ++i)
        {
            nodes[i] = new GraphNode(i);       // Create a new GraphNode with ID i
            adjacencyList[i] = new int[n * n]; // Create a new row in the adjacency matrix
            // Initialize the row to 0 (no connection)
            for (int j = 0; j < n * n; ++j)
            {
                adjacencyList[i][j] = 0;
            }
        }
    }

    // Destructor to free memory
    ~Grid()
    {
        // Delete each GraphNode object and its associated linked list
        for (int i = 0; i < size * size; ++i)
        {
            delete nodes[i];
            delete[] adjacencyList[i];
        }
        // Delete the nodes array and the adjacency list
        delete[] nodes;
        delete[] adjacencyList;
    }

    // Function to add an edge between two nodes
    void addEdge(int from, int to)
    {
        if (from >= 0 && from < size * size && to >= 0 && to < size * size)
        {
            nodes[from]->addEdge(to);    // Add 'to' as an adjacent vertex to 'from'
            nodes[to]->addEdge(from);    // Add 'from' as an adjacent vertex to 'to'
            adjacencyList[from][to] = 1; // Update the adjacency matrix to indicate the connection
            adjacencyList[to][from] = 1; // Update the adjacency matrix to indicate the connection (undirected graph)
        }
    }

    // Function to print the grid visually
    void printVisualGrid()
    {
        for (int i = 0; i < size; ++i)
        {
            for (int j = 0; j < size; ++j)
            {
                cout << (i * size + j); // Print the vertex ID
                if (j != size - 1)
                {
                    if (j > 9)
                    {
                        cout << "--";
                    }
                    else
                    {
                        cout << "   --   ";
                    }
                }
            }
            cout << endl;
            if (i != size - 1)
            {
                for (int k = 0; k < size; ++k)
                {
                    cout << "|"
                         << "\t ";
                }
                cout << endl;
            }
        }
    }

    // Function to print the adjacency list
    void printAdjacencyList()
    {
        cout << "Adjacency List:" << endl;
        for (int i = 0; i < size * size; ++i)
        {
            cout << "Node " << i << " connects to:";
            for (int j = 0; j < size * size; ++j)
            {
                if (adjacencyList[i][j] == 1)
                {
                    cout << j << " ";
                }
            }
            cout << endl;
        }
    }

    // Function to apply Dijkstra's algorithm to find the shortest path
    int dijkstraShortestPath(int source, int target)
    {
        int *distance = new int[size * size];  // Array to store distances from the source
        bool *visited = new bool[size * size]; // Array to track visited vertices
        int time = 0;                          // Initialize time to 0

        // Initialize distance array and visited array
        for (int i = 0; i < size * size; ++i)
        {
            distance[i] = INT_MAX;
            visited[i] = false;
        }

        distance[source] = 0; // Distance from source to itself is 0

        Queue q;           // Create a queue for BFS traversal
        q.enqueue(source); // Enqueue the source vertex

        // BFS traversal
        while (!q.isEmpty())
        {
            int u = q.Front(); // Get the front vertex
            q.dequeue();       // Dequeue the front vertex

            if (visited[u])
            {
                continue; // Skip if the vertex is already visited
            }

            visited[u] = true; // Mark the vertex as visited

            // Traverse the adjacency list of vertex u
            for (ListNode *temp = nodes[u]->head; temp != nullptr; temp = temp->next)
            {
                int v = temp->id; // Get the ID of the adjacent vertex
                if (!visited[v] && distance[u] != INT_MAX && distance[u] + adjacencyList[u][v] < distance[v])
                {
                    distance[v] = distance[u] + adjacencyList[u][v]; // Update the distance
                    q.enqueue(v);                                    // Enqueue the adjacent vertex
                    time++;                                          // Increment time for each visited vertex
                }
            }
        }

        delete[] distance; // Free memory
        delete[] visited;  // Free memory

        return time; // Return time taken
    }
};

// Function to write data to a file
void writeDataToFile()
{
    ofstream file("project1.txt"); // Open the file for writing
    int T, N, I, R, O, location, orderLocation, deliveryTimeLimit, totalTime = 0;
    string restaurantName, orderName;

    // Get the number of test cases
    cout << "Enter the number of test cases: ";
    cin >> T;
    file << T << endl;

    for (int i = 0; i < T; ++i)
    {
        // Input details for each test case
        cout << "Test Case " << i + 1 << ":" << endl;
        cout << "Enter grid size (N), number of riders (I), and number of restaurants (R): ";
        cin >> N >> I >> R;
        file << N << " " << I << " " << R << endl;

        // Check if grid size is within limits
        int extreme = N * N;
        if (N > extreme || N <= 0)
        {
            cout << "Invalid input: Grid size must be a positive integer and within limit." << endl;
            return;
        }

        // Create the grid
        Grid cityGrid(N);

        // Add edges to the grid
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                int current = i * N + j;
                if (j < N - 1)
                    cityGrid.addEdge(current, current + 1);
                if (i < N - 1)
                    cityGrid.addEdge(current, current + N);
            }
        }

        // Print visual representation of the grid
        cityGrid.printVisualGrid();
        // Print adjacency list
        cityGrid.printAdjacencyList();

        // Input details for each restaurant and its orders
        for (int j = 0; j < R; ++j)
        {
            cout << "Restaurant " << j + 1 << ":" << endl;
            cout << "Enter restaurant name, location, and number of orders: ";
            cin.ignore(); // Ignore the newline character in the buffer
            getline(cin, restaurantName);
            cin >> location >> O;
            file << restaurantName << " " << location << " " << O << endl;

            for (int k = 0; k < O; ++k)
            {
                cout << "Order " << k + 1 << ":" << endl;
                cout << "Enter order name, order location, and delivery time limit: ";
                cin.ignore(); // Ignore the newline character in the buffer
                getline(cin, orderName);
                cin >> orderLocation >> deliveryTimeLimit;
                file << orderName << " " << orderLocation << " " << deliveryTimeLimit << endl;
            }
        }
        // Run Dijkstra's algorithm to find the shortest path
        cout << "Running Dijkstra's algorithm..." << endl;
        // Assuming the last location and order location are needed for Dijkstra's algorithm
        int timePerOrder = cityGrid.dijkstraShortestPath(location, orderLocation); // Get time taken per order
        totalTime += timePerOrder;                                                 // Accumulate time for each test case
        cout << "Total time taken to reach destination for test case " << i + 1 << ": " << timePerOrder << endl;
    }
    // Output total time taken for all test cases
    cout << "Total time taken for all test cases: " << totalTime << endl;
    // Close the file
    file.close();
    cout << "Data successfully written to project1.txt." << endl;
}

// Main function
int main()
{
    int choice;
    cout << "Menu:" << endl;
    cout << "1. Input Data and Write to File" << endl;
    cout << "2. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    switch (choice)
    {
    case 1:
        writeDataToFile();
        break;
    case 2:
        cout << "Exiting program." << endl;
        return 0;
    default:
        cout << "Invalid choice." << endl;
        return 1;
    }
    return 0;
}