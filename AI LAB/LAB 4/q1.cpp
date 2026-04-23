#include<bits/stdc++.h>

using namespace std;


struct Node {
    string state; //used for storing the current city on which you are present.     
    Node* parent; // it points to the node of parent or from where this node come from.
    int path_cost; // keep tracks of path cost.
    
    // this is Constructor to initialize a node.
    Node(string s, Node* p, int c) : state(s), parent(p), path_cost(c) {}
};

// Comparator for Priority Queue for picking smallest path cost
struct CompareNode {
    bool operator()(Node* n1, Node* n2) { 
        return n1->path_cost > n2->path_cost; 
    }
};

// The City Map Graph
map<string, vector<pair<string, int>>> graph = {
    {"Chicago", {{"Detroit", 283}, {"Cleveland", 345}, {"Indianapolis", 182}}},
    {"Detroit", {{"Chicago", 283}, {"Buffalo", 256}, {"Cleveland", 169}}},
    {"Cleveland", {{"Chicago", 345}, {"Detroit", 169}, {"Buffalo", 189}, {"Pittsburgh", 134}, {"Columbus", 144}}},
    {"Indianapolis", {{"Chicago", 182}, {"Columbus", 176}}},
    {"Columbus", {{"Indianapolis", 176}, {"Cleveland", 144}, {"Pittsburgh", 185}}},
    {"Pittsburgh", {{"Cleveland", 134}, {"Columbus", 185}, {"Buffalo", 215}, {"Philadelphia", 305}, {"Baltimore", 247}}},
    {"Buffalo", {{"Detroit", 256}, {"Cleveland", 189}, {"Pittsburgh", 215}, {"Syracuse", 150}}},
    {"Syracuse", {{"Buffalo", 150}, {"Philadelphia", 253}, {"New York", 254}, {"Boston", 312}}},
    {"Baltimore", {{"Pittsburgh", 247}, {"Philadelphia", 101}}},
    {"Philadelphia", {{"Pittsburgh", 305}, {"Baltimore", 101}, {"Syracuse", 253}, {"New York", 97}}},
    {"New York", {{"Philadelphia", 97}, {"Syracuse", 254}, {"Providence", 181}, {"Boston", 215}}},
    {"Providence", {{"New York", 181}, {"Boston", 50}}},
    {"Boston", {{"Syracuse", 312}, {"New York", 215}, {"Providence", 50}, {"Portland", 107}}},
    {"Portland", {}}
};

//Function to print the final path using Parent Pointers
void printPath(Node* node) {
    if (node == nullptr) return;
    printPath(node->parent);
    cout << node->state << (node->state == "Portland" ? "" : " -> ");
}

// Best-First Search Algorithm
void bestFirstSearch(string initial, string goal) {
    // node <- NODE(STATE=problem.INITIAL)
    Node* startNode = new Node(initial, nullptr, 0);
    
    
    priority_queue<Node*, vector<Node*>, CompareNode> frontier;
    frontier.push(startNode);
    
    
    map<string, Node*> reached;
    reached[initial] = startNode;

    int states_explored = 0;

    while (!frontier.empty()) {
        
        Node* node = frontier.top();
        frontier.pop();
        states_explored++;

        
        if (node->state == goal) {
            cout << "Goal Reached! Total Cost: " << node->path_cost << " miles" << endl;
            cout << "Path: ";
            printPath(node);
            cout << "\nTotal States Explored: " << states_explored << endl;
            return;
        }

        
        for (auto& edge : graph[node->state]) {
            string new_state = edge.first;
            int step_cost = edge.second;
            int total_path_cost = node->path_cost + step_cost;

            // if s is not in reached or child.PATH-COST < reached[s].PATH-COST
            if (reached.find(new_state) == reached.end() || total_path_cost < reached[new_state]->path_cost) {
                Node* child = new Node(new_state, node, total_path_cost);
                reached[new_state] = child; // add s to reached
                frontier.push(child);      // add child to frontier
            }
        }
    }
    cout << "Failure: Goal not reachable." << endl;
}

int main() {
    bestFirstSearch("Chicago", "Syracuse");
    return 0;
}