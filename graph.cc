//HEADER
//***************************************************************************
//
// Name: Victoria Torres
// ZId:  Z2043396 
// CSCI 340 PE1
// Simple graph, implements a graph using adjacency lists and uses depth-first search
// to visit and display its vertices and edges.
// Due date: 12/1/2026
//I certify that this is my own work and, where appropriate, an extension
// Of the starter code provided for the assignment.
//
//***************************************************************************


#include "graph.h"
#include <fstream>
#include <iostream>
#include <utility>


using namespace std;

// Variables used to keep track of the DFS traversal.
namespace {
    vector<bool> visited;
    vector<int> visit_order;
    vector<pair<int, int>> traversal_edges;
} 

// Performs depth-first search starting at vertex v.
// it keeps going deeper until there are no unvisited neighbors left
void Graph::Depthfirst(int v)
{
    // Mark this vertex as visited.
    visited[v] = true;

    // Record the order in which the vertex was visited.
    visit_order.push_back(v);

    // Check all neighboring vertices.
    // each neighbor represents a vertex connected to v.
    for (int neighbor : adj_list[v])
    {
        // Only visit vertices that have not been visited yet.
        if (!visited[neighbor])
        {
            // Record the edge used to reach the neighbor.
            // this helps display the traversal path later
            traversal_edges.push_back(make_pair(v, neighbor));

            // Continue the depth-first search.
            Depthfirst(neighbor);
        }
    }
}

// Constructor: reads the graph from the input file.
Graph::Graph(const char* filename)
{
    // start off with zero vertices
    size = 0;

    // Open the input file.
    ifstream fin(filename);
// check if opened successfully
    if (!fin)
    {
        cerr << "Error opening input file." << endl;
        return;
    }

    // Read the number of vertices.
    fin >> size;

    // Create space for the labels and adjacency lists.
    labels.resize(size);
    adj_list.resize(size);

    // Read the vertex labels from the first row.
    for (int i = 0; i < size; i++)
    {
        fin >> labels[i];
    }

    // Read the adjacency matrix.
    for (int i = 0; i < size; i++)
    {
        char row_label;
        fin >> row_label;

        for (int j = 0; j < size; j++)
        {
            int edge;
            fin >> edge;

            // Add an edge when the matrix contains 1.
            if (edge == 1)
            {
                adj_list[i].push_back(j);
            }
        }
    }

    fin.close();
}

// Destructor.
Graph::~Graph()
{
    // Vectors and lists automatically release their memory.
}

// Returns the number of vertices.
int Graph::Getsize() const
{
    return size;
}

// Performs and displays depth-first traversal.
void Graph::Traverse()
{
    // Reset the traversal information.
    visited.assign(size, false);
    visit_order.clear();
    traversal_edges.clear();

    // Visit every vertex, including disconnected components.
    for (int i = 0; i < size; i++)
    {
        if (!visited[i])
        {
            Depthfirst(i);
        }
    }

    // Print the traversal heading.
    cout << "------- traverse of graph ------" << endl;

    // Print vertices in the order they were visited.
    for (int v : visit_order)
    {
        cout << labels[v] << " ";
    }

    cout << endl;

    // Print the edges used during the traversal.
    for (const auto& edge : traversal_edges)
    {
        cout << "(" << labels[edge.first]
             << ", " << labels[edge.second] << ") ";
    }

    cout << endl;

    cout << "--------- end of traverse -------" << endl;
}

// Prints the adjacency list.
void Graph::Print() const
{
    cout << "Number of vertices in the graph: "
         << Getsize() << endl;

    cout << endl;
    cout << "-------- graph -------" << endl;

    // Display each vertex and its neighboring vertices.
    for (int i = 0; i < size; i++)
    {
        cout << labels[i] << ": ";
        // keeps track of whether this is the first neighbor
        bool first = true;

        for (int neighbor : adj_list[i])
        {
            if (!first)
            {
                cout << ", ";
            }
            // the next neighbor's letter using its index
            cout << labels[neighbor];
            first = false;
        }
        // move to the next line before printing the next vertex
        cout << endl;
    }
// print ending line for the garph section
    cout << "------- end of graph ------" << endl;
}
