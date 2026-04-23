#include<bits/stdc++.h>

using namespace std;

typedef pair<int, int> Pos; 


struct Node {
    Pos state;         // Current (r, c)
    Node* parent;      // Pointer for path reconstruction
    int path_cost;     // g(n): steps from start
    int f;             // f(n): evaluation function value

    Node(Pos s, Node* p, int cost, int priority) 
        : state(s), parent(p), path_cost(cost), f(priority) {}
};

// 3. Custom Comparator for Priority Queue (Min-Priority)
struct CompareNode {
    bool operator()(Node* n1, Node* n2) {
        return n1->f > n2->f; // Smallest f comes to the top
    }
};

// 4. abs_value Heuristic
int abs_value(Pos p1, Pos p2) {
    return abs(p1.first - p2.first) + abs(p1.second - p2.second);
}

// 5. Global Grid (0 = Hallway/Navigable, 1 = Wall/Blocked)
int grid[5][11] = {
    {1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,1}, // Row 1: The main hallway
    {1,0,1,1,1,0,1,1,1,0,1},
    {1,0,0,0,1,0,0,0,0,0,1}, // Row 3: Entry point is here
    {1,1,1,1,1,1,1,1,1,1,1}
};

// 6. Path Printing Function
void printPath(Node* node) {
    if (node == nullptr) return;
    printPath(node->parent);
    cout << "(" << node->state.first << "," << node->state.second << ") ";
}

// 7. Best-First Search Algorithm
void best_first_search(Pos initial, Pos goal) {
    // frontier <- a priority queue ordered by f
    priority_queue<Node*, vector<Node*>, CompareNode> frontier;
    
    // reached <- a lookup table mapping state to node
    map<Pos, Node*> reached;

    // node <- NODE(STATE=problem.INITIAL)
    Node* startNode = new Node(initial, nullptr, 0, abs_value(initial, goal));
    frontier.push(startNode);
    reached[initial] = startNode;

    while (!frontier.empty()) {
        // node <- POP(frontier)
        Node* node = frontier.top();
        frontier.pop();

        // if problem.IS-GOAL(node.STATE) then return node
        if (node->state == goal) {
            cout << "Goal Reached! Total Steps: " << node->path_cost << endl;
            cout << "Evacuation Route: ";
            printPath(node);
            cout << endl;
            return;
        }

        // EXPAND logic: Check Up, Down, Left, Right
        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};

        for (int i = 0; i < 4; i++) {
            Pos new_state = {node->state.first + dr[i], node->state.second + dc[i]};

            // Boundary and Wall checking
            if (new_state.first >= 0 && new_state.first < 5 && new_state.second >= 0 && new_state.second < 11 
                && grid[new_state.first][new_state.second] == 0) {
                
                int new_cost = node->path_cost + 1;

                // if s is not in reached or child.PATH-COST < reached[s].PATH-COST
                if (reached.find(new_state) == reached.end() || new_cost < reached[new_state]->path_cost) {
                    Node* child = new Node(new_state, node, new_cost, abs_value(new_state, goal));
                    reached[new_state] = child;
                    frontier.push(child);
                }
            }
        }
    }
    cout << "No path found to exit." << endl;
}

int main() {
    Pos entry = {3, 1}; // Row 3, Col 1
    Pos exit = {1, 9};  // Row 1, Col 9
    best_first_search(entry, exit);
    return 0;
}