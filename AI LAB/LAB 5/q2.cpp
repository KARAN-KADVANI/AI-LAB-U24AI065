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

void printPath(Node* node) {
    if (node == nullptr) return;
    printPath(node->parent);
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

Node* depth_limited_search(State initial, State goal, int limit, int &explored) {
    Node* root = new Node(initial);
    stack<Node*> frontier; 
    frontier.push(root);
    bool cutoff_occurred = false;

    while (!frontier.empty()) {
        Node* node = frontier.top();
        frontier.pop();
        explored++; // Increment for every node popped from frontier

        if (node->state == goal) return node;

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
    return nullptr;
}

void iterative_deepening_search(State initial, State goal) {
    int total_explored = 0; // Cumulative counter for all iterations
    
    for (int depth = 0; depth < 50; depth++) {
        int current_iteration_explored = 0;
        Node* result = depth_limited_search(initial, goal, depth, current_iteration_explored);
        
        total_explored += current_iteration_explored; // Add current iteration to total
        
        cout << "Depth " << depth << " explored: " << current_iteration_explored << " states." << endl;

        if (result) {
            cout << "\nGoal found at depth " << depth << "!" << endl;
            cout << "Total states explored across all iterations: " << total_explored << endl;
            cout << "\n--- Full Solution Path ---" << endl;
            printPath(result);
            return;
        }
    }
}

int main() {
    State initial = {3, 3, 1};
    State goal = {0, 0, 0};
    iterative_deepening_search(initial, goal);
    return 0;
}