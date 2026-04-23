    #include<bits/stdc++.h>

    using namespace std;

    const int V = 14; 
    // Helper function to print city names based on IDs
    string getCityName(int id) {
        string names[] = {"Chicago", "Detroit", "Cleveland", "Indianapolis", "Columbus", 
                        "Buffalo", "Pittsburgh", "Baltimore", "Philadelphia", "New York", 
                        "Syracuse", "Providence", "Boston", "Portland"};
        return names[id];
    }

    void findPaths(int graph[V][V], int start, int goal, bool isBFS) {
        // Each element in the frontier: {current_city_id, path_vector, current_total_cost}
        struct Node {
            int id; 
            vector<int> path;
            int cost;
        };

        deque<Node> q;
        q.push_back({start, {start}, 0});

        cout << (isBFS ? "\n--- BFS Paths ---" : "\n--- DFS Paths ---") << endl;

        while (!q.empty()) {
            Node current;
            if (isBFS) {
                current = q.front();
                q.pop_front();  
            } else {
                current = q.back();
                q.pop_back();
            }

            // Check if we reached the goal 
            if (current.id == goal) {
                cout << "Cost " << current.cost << ": ";
                for (int i = 0; i < current.path.size(); i++) {
                    cout << getCityName(current.path[i]) << (i == current.path.size() - 1 ? "" : " -> ");
                }
                cout << endl;
                continue;
            }

            // Explore neighbors [cite: 2]
            for (int neighbor = 0; neighbor < V; neighbor++) {
                // If there is a connection (cost is not 0 and not INT_MAX)
                if (graph[current.id][neighbor] > 0 && graph[current.id][neighbor] != INT_MAX) {
                    
                    // Cycle Detection: check if neighbor is already in the current path
                    if (find(current.path.begin(), current.path.end(), neighbor) == current.path.end()) {
                        vector<int> newPath = current.path;
                        newPath.push_back(neighbor);
                        q.push_back({neighbor, newPath, current.cost + graph[current.id][neighbor]});
                    }
                }
            }
        }
    }

    int main() {

        
        int graph[V][V] = {INT_MAX}; // Initialize all to 0

        // 0: Chicago, 1: Detroit, 2: Cleveland, 3: Indianapolis, 4: Columbus
        // 5: Buffalo, 6: Pittsburgh, 7: Baltimore, 8: Philadelphia, 9: New York
        // 10: Syracuse, 11: Providence, 12: Boston, 13: Portland

        // Chicago (0) connections
        graph[0][1] = 283; graph[1][0] = 283; // Detroit
        graph[0][2] = 345; graph[2][0] = 345; // Cleveland 
        graph[0][3] = 182; graph[3][0] = 182; // Indianapolis

        // Detroit (1) connections
        graph[1][2] = 169; graph[2][1] = 169; // Cleveland
        graph[1][5] = 256; graph[5][1] = 256; // Buffalo

        // Cleveland (2) connections
        graph[2][4] = 144; graph[4][2] = 144; // Columbus
        graph[2][5] = 189; graph[5][2] = 189; // Buffalo
        graph[2][6] = 134; graph[6][2] = 134; // Pittsburgh

        // Indianapolis (3) connections
        graph[3][4] = 176; graph[4][3] = 176; // Columbus

        // Columbus (4) connections
        graph[4][6] = 185; graph[6][4] = 185; // Pittsburgh

        // Buffalo (5) connections
        graph[5][6] = 215; graph[6][5] = 215; // Pittsburgh
        graph[5][10] = 150; graph[10][5] = 150; // Syracuse

        // Pittsburgh (6) connections
        graph[6][7] = 247; graph[7][6] = 247; // Baltimore
        graph[6][8] = 305; graph[8][6] = 305; // Philadelphia

        // Baltimore (7) connections
        graph[7][8] = 101; graph[8][7] = 101; // Philadelphia

        // Philadelphia (8) connections
        graph[8][9] = 97; graph[9][8] = 97;   // New York

        // New York (9) connections
        graph[9][10] = 254; graph[10][9] = 254; // Syracuse
        graph[9][11] = 181; graph[11][9] = 181; // Providence
        graph[9][12] = 215; graph[12][9] = 215; // Boston

        // Syracuse (10) connections
        graph[10][12] = 312; graph[12][10] = 312; // Boston

        // Providence (11) connections
        graph[11][12] = 50; graph[12][11] = 50; // Boston

        // Boston (12) connections
        graph[12][13] = 107; graph[13][12] = 107; // Portland

        for(int i=0 ; i<14 ; i++) {
            graph[i][i]=0;
        }

        findPaths(graph, 10, 0, true);
        findPaths(graph, 10, 0, false);
        
        return 0;
    }