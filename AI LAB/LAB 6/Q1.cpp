#include<bits/stdc++.h>

using namespace std;
// Heuristic: Straight-line distance to Boston [cite: 3]
map<string, int> h = {
    {"Boston", 0}, {"Providence", 50}, {"Portland", 107}, {"New York", 215},
    {"Philadelphia", 270}, {"Baltimore", 360}, {"Syracuse", 260}, {"Buffalo", 400},
    {"Pittsburgh", 470}, {"Cleveland", 550}, {"Columbus", 640}, {"Detroit", 610},
    {"Indianapolis", 780}, {"Chicago", 860}
};

// Graph based on your Assignment 1 Image
map<string, vector<pair<string, int>>> graph = {
    {"Chicago", {{"Detroit", 283}, {"Cleveland", 345}, {"Indianapolis", 182}}},
    {"Detroit", {{"Chicago", 283}, {"Cleveland", 169}, {"Buffalo", 256}}},
    {"Cleveland", {{"Chicago", 345}, {"Detroit", 169}, {"Buffalo", 189}, {"Pittsburgh", 134}, {"Columbus", 144}}},
    {"Buffalo", {{"Detroit", 256}, {"Cleveland", 189}, {"Syracuse", 150}, {"Pittsburgh", 215}}},
    {"Syracuse", {{"Buffalo", 150}, {"Boston", 312}, {"New York", 254}, {"Philadelphia", 253}}},
    {"Pittsburgh", {{"Cleveland", 134}, {"Buffalo", 215}, {"Columbus", 185}, {"Philadelphia", 305}, {"Baltimore", 247}}},
    {"New York", {{"Syracuse", 254}, {"Philadelphia", 97}, {"Providence", 181}, {"Boston", 215}}},
    {"Philadelphia", {{"Syracuse", 253}, {"Pittsburgh", 305}, {"New York", 97}, {"Baltimore", 101}}},
    {"Baltimore", {{"Pittsburgh", 247}, {"Philadelphia", 101}}},
    {"Providence", {{"New York", 181}, {"Boston", 50}}},
    {"Boston", {{"Syracuse", 312}, {"New York", 215}, {"Providence", 50}, {"Portland", 107}}}
};

struct Node {
    string city;
    int g, f;
    string parent;
    bool operator>(const Node& other) const { return f > other.f; }
};

void search(string start, string goal, bool isAStar) {
    priority_queue<Node, vector<Node>, greater<Node>> frontier;
    map<string, pair<int, string>> reached; // stores {g_cost, parent}
    int exploredCount = 0;

    frontier.push({start, 0, h[start], ""});
    reached[start] = {0, ""};

    while (!frontier.empty()) {
        Node current = frontier.top();
        frontier.pop();
        exploredCount++;

        if (current.city == goal) {
            cout << (isAStar ? "--- A* SEARCH ---" : "--- GREEDY BEST-FIRST ---") << endl;
            cout << "Cities Explored: " << exploredCount << endl;
            
            // Path Reconstruction
            vector<string> path;
            string temp = goal;
            while (temp != "") {
                path.push_back(temp);
                temp = reached[temp].second;
            }
            reverse(path.begin(), path.end());
            
            cout << "Path: ";
            for(int i=0; i<path.size(); i++) cout << path[i] << (i==path.size()-1?"":" -> ");
            cout << "\nTotal Path Distance: " << current.g << " miles\n" << endl;
            return;
        }

        for (auto& edge : graph[current.city]) {
            string neighbor = edge.first;
            int step_cost = edge.second;
            int g_new = current.g + step_cost;
            
            // Core Logic Difference:
            // A* uses g+h | Greedy uses ONLY h
            int f_new = isAStar ? (g_new + h[neighbor]) : h[neighbor];

            if (reached.find(neighbor) == reached.end() || (isAStar && g_new < reached[neighbor].first)) {
                reached[neighbor] = {g_new, current.city};
                frontier.push({neighbor, g_new, f_new, current.city});
            }
        }
    }
}

int main() {
    search("Chicago", "Boston", false); // Greedy
    search("Chicago", "Boston", true);  // A*
    return 0;
}