#include<bits/stdc++.h>

using namespace std;

struct State {
    int girls_left, boys_left, boat_position;
    bool operator<(const State& o) const {
        if (girls_left != o.girls_left) return girls_left < o.girls_left;
        if (boys_left != o.boys_left) return boys_left < o.boys_left;
        return boat_position < o.boat_position;
    }
    bool operator==(const State& o) const {
        return girls_left == o.girls_left && boys_left == o.boys_left && boat_position == o.boat_position;
    }
};

struct Node {
    State state;
    Node* parent;
    int depth;
    Node(State s, Node* p = nullptr, int d = 0) : state(s), parent(p), depth(d) {}
};

// --- NEW FUNCTION: PATH RECONSTRUCTION ---
void printPath(Node* node) {
    if (node == nullptr) return;
    printPath(node->parent); // Recursive call to print from root down
    
    cout << "Step " << node->depth << ": (" 
         << node->state.girls_left << "G, " 
         << node->state.boys_left << "B, Boat:" 
         << (node->state.boat_position == 1 ? "Left" : "Right") << ")" << endl;
}

bool isValid(State s) {
    if (s.girls_left < 0 || s.girls_left > 3 || s.boys_left < 0 || s.boys_left > 3) return false;
    int gR = 3 - s.girls_left;
    int bR = 3 - s.boys_left;
    if (s.girls_left > 0 && s.girls_left < s.boys_left) return false;
    if (gR > 0 && gR < bR) return false;
    return true;
}

vector<Node*> expand(Node* node) {
    vector<Node*> successors;
    State s = node->state;
    vector<pair<int, int>> moves = {{1,0}, {2,0}, {0,1}, {0,2}, {1,1}};

    for (auto m : moves) {
        State next = s;
        if (s.boat_position == 1) {
            next.girls_left -= m.first; 
            next.boys_left -= m.second; 
            next.boat_position = 0;
        } else {
            next.girls_left += m.first; 
            next.boys_left += m.second; 
            next.boat_position = 1;
        }
        if (isValid(next)) {
            successors.push_back(new Node(next, node, node->depth + 1));
        }
    }
    return successors;
}

Node* depth_limited_search(State initial, State goal, int limit) {
    Node* root = new Node(initial);
    stack<Node*> frontier; 
    frontier.push(root);
    bool cutoff_occurred = false;

    int iteration = 0; // This acts as your "Explored States" counter

    while (!frontier.empty()) {
        Node* node = frontier.top();
        frontier.pop();
        
        iteration++; // Increment every time a state is popped
        
        
        cout << "Iteration " << iteration << " | Depth: " << node->depth;
        cout << " | State: (" << node->state.girls_left << "G, " 
             << node->state.boys_left << "B, Boat: " 
             << (node->state.boat_position == 1 ? "L" : "R") << ")" << endl;

        if (node->state == goal) {
            cout << "\nTotal states explored: " << iteration << endl;
            return node;
        }

        if (node->depth >= limit) {
            cutoff_occurred = true;
        } else {
            for (Node* child : expand(node)) {
                bool is_cycle = false;
                Node* curr = node;
                while (curr) {
                    if (curr->state == child->state) { is_cycle = true; break; }
                    curr = curr->parent;
                }
                if (!is_cycle) frontier.push(child);
            }
        }
    }
    
    // Print the final count if the goal was not found
    cout << "\nTotal states explored before cutoff: " << iteration << endl;
    return cutoff_occurred ? nullptr : nullptr;
}


int main() {
    State initial = {3, 3, 1}; // (3 Girls, 3 Boys, Boat Left)
    State goal = {0, 0, 0};    // (0 Girls, 0 Boys, Boat Right)
    int limit = 3;             // Your specific DLS limit

    cout << "--- Running Depth-Limited Search (Limit: " << limit << ") ---" << endl;
    
    Node* result = depth_limited_search(initial, goal, limit);

    if (result != nullptr) {
        cout << "Success! Goal reached within limit." << endl;
        printPath(result); // This will print all steps from root to goal
    } else {
        // Since solution is at depth 11, limit 3 will always trigger this
        cout << "Result: Goal not found within depth limit of " << limit << "." << endl;
    }

    return 0;
}