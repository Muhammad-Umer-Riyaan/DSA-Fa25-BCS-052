#include <iostream>
#include <vector>
#include <queue>
#include <string>

using namespace std;

// ============================================================================
// LAB TASK 1 & LAB TASK 2: Graph Class with Recursive DFS and BFS
// ============================================================================
class Graph {
private:
    int numVertices;
    vector<vector<int>> adjList;
    bool isDirected;

    // Helper function for Lab Task 1: Recursive DFS
    void dfsRecursiveHelper(int vertex, vector<bool>& visited) {
        visited[vertex] = true;
        cout << vertex << " ";

        for (int neighbor : adjList[vertex]) {
            if (!visited[neighbor]) {
                dfsRecursiveHelper(neighbor, visited);
            }
        }
    }

public:
    Graph(int vertices, bool directed = false) {
        numVertices = vertices;
        isDirected = directed;
        adjList.resize(vertices);
    }

    void addEdge(int src, int dest) {
        if (src >= 0 && src < numVertices && dest >= 0 && dest < numVertices) {
            adjList[src].push_back(dest);
            if (!isDirected) {
                adjList[dest].push_back(src);
            }
        } else {
            cout << "[Error] Invalid vertex index.\n";
        }
    }

    void displayGraph() {
        cout << "\nAdjacency List Representation:\n";
        for (int i = 0; i < numVertices; i++) {
            cout << "Vertex " << i << " -> ";
            for (int neighbor : adjList[i]) {
                cout << neighbor << " ";
            }
            cout << "\n";
        }
    }

    // Lab Task 1: Recursive Method of DFS
    void DFS(int startVertex) {
        if (startVertex < 0 || startVertex >= numVertices) {
            cout << "[Error] Invalid start vertex.\n";
            return;
        }
        vector<bool> visited(numVertices, false);
        cout << "Recursive DFS Traversal starting from vertex " << startVertex << ": ";
        dfsRecursiveHelper(startVertex, visited);
        cout << "\n";
    }

    // Lab Task 2: Breadth-First Search (BFS)
    void BFS(int startVertex) {
        if (startVertex < 0 || startVertex >= numVertices) {
            cout << "[Error] Invalid start vertex.\n";
            return;
        }
        vector<bool> visited(numVertices, false);
        queue<int> q;

        visited[startVertex] = true;
        q.push(startVertex);

        cout << "BFS Traversal starting from vertex " << startVertex << ": ";
        while (!q.empty()) {
            int current = q.front();
            q.pop();
            cout << current << " ";

            for (int neighbor : adjList[current]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        cout << "\n";
    }
};

// ============================================================================
// LAB TASK 3: Graph Part of Project (Hospital Department & Ambulance Network)
// Continuing the Hospital System theme from Lab 10: Models hospital wards/
// departments and emergency corridors using a Graph to check connectivity,
// find nearest emergency exits/departments (BFS), and explore routes (DFS).
// ============================================================================
class HospitalNavigationGraph {
private:
    int numDepartments;
    vector<string> departmentNames;
    vector<vector<int>> corridors;

    void dfsProjectHelper(int deptId, vector<bool>& visited) {
        visited[deptId] = true;
        cout << "[" << departmentNames[deptId] << "]";
        for (int nextDept : corridors[deptId]) {
            if (!visited[nextDept]) {
                cout << " -> ";
                dfsProjectHelper(nextDept, visited);
            }
        }
    }

public:
    HospitalNavigationGraph(const vector<string>& names) {
        departmentNames = names;
        numDepartments = names.size();
        corridors.resize(numDepartments);
    }

    void connectDepartments(int u, int v) {
        if (u >= 0 && u < numDepartments && v >= 0 && v < numDepartments) {
            corridors[u].push_back(v);
            corridors[v].push_back(u);
        }
    }

    void displayMap() {
        cout << "\n--- HOSPITAL DEPARTMENT & CORRIDOR MAP ---\n";
        for (int i = 0; i < numDepartments; i++) {
            cout << i << ". " << departmentNames[i] << " connects to: ";
            for (size_t j = 0; j < corridors[i].size(); j++) {
                cout << departmentNames[corridors[i][j]];
                if (j + 1 < corridors[i].size()) cout << ", ";
            }
            cout << "\n";
        }
    }

    // Uses Recursive DFS to inspect all reachable departments from a starting ward
    void exploreReachableDepartmentsDFS(int startDept) {
        if (startDept < 0 || startDept >= numDepartments) return;
        vector<bool> visited(numDepartments, false);
        cout << "\n[DFS Route Inspection] Starting at " << departmentNames[startDept] << ":\n";
        dfsProjectHelper(startDept, visited);
        cout << "\n";
    }

    // Uses BFS to find the shortest corridor path (minimum hops) between two departments
    void findShortestTransferBFS(int startDept, int targetDept) {
        if (startDept < 0 || startDept >= numDepartments || targetDept < 0 || targetDept >= numDepartments) {
            cout << "[Error] Invalid department ID.\n";
            return;
        }

        vector<bool> visited(numDepartments, false);
        vector<int> parent(numDepartments, -1);
        queue<int> q;

        visited[startDept] = true;
        q.push(startDept);

        bool found = false;
        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            if (curr == targetDept) {
                found = true;
                break;
            }

            for (int neighbor : corridors[curr]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    parent[neighbor] = curr;
                    q.push(neighbor);
                }
            }
        }

        if (!found) {
            cout << "\nNo corridor path exists between " << departmentNames[startDept]
                 << " and " << departmentNames[targetDept] << ".\n";
            return;
        }

        // Reconstruct shortest path
        vector<int> path;
        for (int v = targetDept; v != -1; v = parent[v]) {
            path.push_back(v);
        }

        cout << "\n[BFS Shortest Patient Transfer Path] (" << path.size() - 1 << " corridor hops):\n";
        for (int i = static_cast<int>(path.size()) - 1; i >= 0; i--) {
            cout << departmentNames[path[i]];
            if (i > 0) cout << " ==> ";
        }
        cout << "\n";
    }
};

int main() {
    int choice;

    while (true) {
        cout << "\n================ DSA LAB 11: GRAPHS (DFS & BFS) ================\n";
        cout << "1. Run Lab Task 1 & 2 (Standard Graph: Recursive DFS & BFS)\n";
        cout << "2. Run Lab Task 3 (Project Graph: Hospital Navigation System)\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter 1, 2, or 3.\n";
            continue;
        }

        if (choice == 1) {
            int vertices, edges;
            cout << "\nEnter number of vertices: ";
            cin >> vertices;
            if (vertices <= 0) {
                cout << "Number of vertices must be positive.\n";
                continue;
            }

            Graph g(vertices, false);
            cout << "Enter number of edges: ";
            cin >> edges;

            cout << "Enter " << edges << " edges (format: u v, 0-indexed):\n";
            for (int i = 0; i < edges; i++) {
                int u, v;
                cin >> u >> v;
                g.addEdge(u, v);
            }

            g.displayGraph();

            int startNode;
            cout << "\nEnter starting vertex for DFS and BFS: ";
            cin >> startNode;

            // Lab Task 1 Output
            g.DFS(startNode);
            // Lab Task 2 Output
            g.BFS(startNode);

        } else if (choice == 2) {
            // Lab Task 3: Hospital Navigation & Emergency Transfer Graph
            vector<string> departments = {
                "Main Reception",      // 0
                "Emergency Room (ER)", // 1
                "Radiology & X-Ray",   // 2
                "ICU",                 // 3
                "Operation Theater",   // 4
                "Pharmacy"             // 5
            };

            HospitalNavigationGraph hospitalMap(departments);
            hospitalMap.connectDepartments(0, 1); // Reception <-> ER
            hospitalMap.connectDepartments(0, 5); // Reception <-> Pharmacy
            hospitalMap.connectDepartments(1, 2); // ER <-> Radiology
            hospitalMap.connectDepartments(1, 3); // ER <-> ICU
            hospitalMap.connectDepartments(2, 4); // Radiology <-> Operation Theater
            hospitalMap.connectDepartments(3, 4); // ICU <-> Operation Theater

            hospitalMap.displayMap();

            int startDept, targetDept;
            cout << "\nEnter starting department ID (0-" << departments.size() - 1 << ") for DFS inspection: ";
            cin >> startDept;
            hospitalMap.exploreReachableDepartmentsDFS(startDept);

            cout << "\nEnter source department ID and destination department ID for BFS shortest transfer path: ";
            cin >> startDept >> targetDept;
            hospitalMap.findShortestTransferBFS(startDept, targetDept);

        } else if (choice == 3) {
            cout << "Exiting DSA Lab 11. Goodbye!\n";
            break;
        } else {
            cout << "Invalid choice. Select 1, 2, or 3.\n";
        }
    }

    return 0;
}
