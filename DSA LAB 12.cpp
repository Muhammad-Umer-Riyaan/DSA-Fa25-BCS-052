#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>
#include <iomanip>

using namespace std;

// ============================================================================
// DSA LAB 12 - LAB TASK 1: Minimum Spanning Tree (MST) Part of Project
// Project Domain: Hospital Infrastructure & Emergency Corridor Network
// (Continuing the Hospital System from Labs 10 & 11)
//
// Objective: Connect all hospital departments (Emergency, ICU, Operation Theater,
// Radiology, Pharmacy, Main Reception, Lab) using minimum total corridor /
// oxygen-pipeline / emergency-network cost via Kruskal's & Prim's MST.
// ============================================================================

struct CorridorEdge {
    int src;
    int dest;
    int distanceMeters; // Weight: corridor length or utility pipeline cost
};

// Disjoint Set Union (Union-Find) for Kruskal's MST Algorithm
class DisjointSet {
private:
    vector<int> parent;
    vector<int> rank;

public:
    DisjointSet(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int findSet(int v) {
        if (v == parent[v])
            return v;
        return parent[v] = findSet(parent[v]); // Path compression
    }

    bool unionSets(int a, int b) {
        a = findSet(a);
        b = findSet(b);
        if (a != b) {
            if (rank[a] < rank[b])
                swap(a, b);
            parent[b] = a;
            if (rank[a] == rank[b])
                rank[a]++;
            return true;
        }
        return false;
    }
};

class HospitalMSTNetwork {
private:
    int numDepartments;
    vector<string> departmentNames;
    vector<CorridorEdge> edges;
    vector<vector<pair<int, int>>> adjList; // {neighbor, weight} for Prim's

public:
    HospitalMSTNetwork(const vector<string>& names) {
        departmentNames = names;
        numDepartments = static_cast<int>(names.size());
        adjList.resize(numDepartments);
    }

    void addCorridor(int u, int v, int distance) {
        if (u < 0 || u >= numDepartments || v < 0 || v >= numDepartments) {
            cout << "[Error] Invalid department index.\n";
            return;
        }
        edges.push_back({u, v, distance});
        adjList[u].push_back({v, distance});
        adjList[v].push_back({u, distance});
    }

    void displayAllCorridors() const {
        cout << "\n--- ALL POSSIBLE HOSPITAL CORRIDOR / PIPELINE CONNECTIONS ---\n";
        cout << left << setw(24) << "Department A"
             << setw(24) << "Department B"
             << "Distance / Cost (m)\n";
        cout << "--------------------------------------------------------------------\n";
        for (const auto& e : edges) {
            cout << left << setw(24) << departmentNames[e.src]
                 << setw(24) << departmentNames[e.dest]
                 << e.distanceMeters << " m\n";
        }
        cout << "--------------------------------------------------------------------\n";
    }

    // Kruskal's Algorithm to find Minimum Spanning Tree
    void computeKruskalMST() const {
        vector<CorridorEdge> sortedEdges = edges;
        sort(sortedEdges.begin(), sortedEdges.end(), [](const CorridorEdge& a, const CorridorEdge& b) {
            return a.distanceMeters < b.distanceMeters;
        });

        DisjointSet dsu(numDepartments);
        vector<CorridorEdge> mstResult;
        int totalMinCost = 0;

        for (const auto& edge : sortedEdges) {
            if (dsu.unionSets(edge.src, edge.dest)) {
                mstResult.push_back(edge);
                totalMinCost += edge.distanceMeters;
                if (static_cast<int>(mstResult.size()) == numDepartments - 1) {
                    break;
                }
            }
        }

        if (static_cast<int>(mstResult.size()) != numDepartments - 1) {
            cout << "\n[Warning] Graph is disconnected; a full spanning tree cannot be formed.\n";
            return;
        }

        cout << "\n================ KRUSKAL'S MST (OPTIMAL NETWORK) ================\n";
        cout << left << setw(24) << "From Department"
             << setw(24) << "To Department"
             << "Length (m)\n";
        cout << "-----------------------------------------------------------------\n";
        for (const auto& e : mstResult) {
            cout << left << setw(24) << departmentNames[e.src]
                 << setw(24) << departmentNames[e.dest]
                 << e.distanceMeters << " m\n";
        }
        cout << "-----------------------------------------------------------------\n";
        cout << "Total Minimum Backbone Length / Cost: " << totalMinCost << " meters\n";
        cout << "=================================================================\n";
    }

    // Prim's Algorithm to find Minimum Spanning Tree starting from a chosen department
    void computePrimMST(int startDept = 0) const {
        if (startDept < 0 || startDept >= numDepartments) {
            cout << "[Error] Invalid starting department.\n";
            return;
        }

        vector<int> key(numDepartments, INT_MAX);
        vector<int> parent(numDepartments, -1);
        vector<bool> inMST(numDepartments, false);

        key[startDept] = 0;

        for (int count = 0; count < numDepartments - 1; count++) {
            int minKey = INT_MAX;
            int u = -1;

            for (int v = 0; v < numDepartments; v++) {
                if (!inMST[v] && key[v] < minKey) {
                    minKey = key[v];
                    u = v;
                }
            }

            if (u == -1) break; // Disconnected check
            inMST[u] = true;

            for (const auto& neighbor : adjList[u]) {
                int v = neighbor.first;
                int weight = neighbor.second;
                if (!inMST[v] && weight < key[v]) {
                    parent[v] = u;
                    key[v] = weight;
                }
            }
        }

        int totalMinCost = 0;
        cout << "\n====== PRIM'S MST (STARTING AT: " << departmentNames[startDept] << ") ======\n";
        cout << left << setw(24) << "Connected From"
             << setw(24) << "Connected To"
             << "Length (m)\n";
        cout << "-----------------------------------------------------------------\n";
        for (int i = 0; i < numDepartments; i++) {
            if (i != startDept && parent[i] != -1) {
                cout << left << setw(24) << departmentNames[parent[i]]
                     << setw(24) << departmentNames[i]
                     << key[i] << " m\n";
                totalMinCost += key[i];
            }
        }
        cout << "-----------------------------------------------------------------\n";
        cout << "Total Minimum Backbone Length / Cost: " << totalMinCost << " meters\n";
        cout << "=================================================================\n";
    }
};

int main() {
    vector<string> departments = {
        "Main Reception",      // 0
        "Emergency Room (ER)", // 1
        "Radiology & X-Ray",   // 2
        "ICU",                 // 3
        "Operation Theater",   // 4
        "Pathology Lab",       // 5
        "Pharmacy"             // 6
    };

    HospitalMSTNetwork hospitalNetwork(departments);

    // Pre-configured weighted corridors / oxygen & emergency network links (in meters)
    hospitalNetwork.addCorridor(0, 1, 25); // Main Reception <-> Emergency Room
    hospitalNetwork.addCorridor(0, 6, 15); // Main Reception <-> Pharmacy
    hospitalNetwork.addCorridor(0, 5, 40); // Main Reception <-> Pathology Lab
    hospitalNetwork.addCorridor(1, 2, 20); // Emergency Room <-> Radiology
    hospitalNetwork.addCorridor(1, 3, 18); // Emergency Room <-> ICU
    hospitalNetwork.addCorridor(2, 4, 30); // Radiology <-> Operation Theater
    hospitalNetwork.addCorridor(2, 5, 22); // Radiology <-> Pathology Lab
    hospitalNetwork.addCorridor(3, 4, 12); // ICU <-> Operation Theater
    hospitalNetwork.addCorridor(5, 6, 28); // Pathology Lab <-> Pharmacy

    int choice;
    while (true) {
        cout << "\n--- DSA LAB 12: HOSPITAL NETWORK MST SYSTEM ---\n";
        cout << "1. Display All Hospital Departments & Candidate Corridors\n";
        cout << "2. Compute Minimum Spanning Tree using Kruskal's Algorithm\n";
        cout << "3. Compute Minimum Spanning Tree using Prim's Algorithm\n";
        cout << "4. Add a New Candidate Corridor Link\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number between 1 and 5.\n";
            continue;
        }

        if (choice == 1) {
            cout << "\nHospital Departments (0 to " << departments.size() - 1 << "):\n";
            for (size_t i = 0; i < departments.size(); i++) {
                cout << "  [" << i << "] " << departments[i] << "\n";
            }
            hospitalNetwork.displayAllCorridors();

        } else if (choice == 2) {
            hospitalNetwork.computeKruskalMST();

        } else if (choice == 3) {
            int startDept;
            cout << "Enter starting department ID (0-" << departments.size() - 1 << "): ";
            cin >> startDept;
            hospitalNetwork.computePrimMST(startDept);

        } else if (choice == 4) {
            int u, v, dist;
            cout << "Enter Source Dept ID, Destination Dept ID, and Distance (meters): ";
            cin >> u >> v >> dist;
            if (dist <= 0) {
                cout << "Distance must be positive.\n";
            } else {
                hospitalNetwork.addCorridor(u, v, dist);
                cout << "[Success] Corridor added.\n";
            }

        } else if (choice == 5) {
            cout << "Exiting DSA Lab 12. Goodbye!\n";
            break;

        } else {
            cout << "Invalid choice. Please select between 1 and 5.\n";
        }
    }

    return 0;
}
