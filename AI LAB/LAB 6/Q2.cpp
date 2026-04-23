#include<bits/stdc++.h>

using namespace std;

// 0=Empty, 1=Wall, 2=Start, 3=Reward
vector<vector<int>> maze = {
    {2, 0, 0, 0, 1},
    {0, 1, 0, 0, 3},
    {0, 3, 0, 1, 1},
    {0, 1, 0, 0, 1},
    {3, 0, 0, 0, 3}
};

struct Node {
    int x, y, g, f;
    Node* parent;
    Node(int _x, int _y, int _g, int _f, Node* _p) 
        : x(_x), y(_y), g(_g), f(_f), parent(_p) {}
};

// --- FIX: Custom Comparator for Pointers ---
struct CompareNode {
    bool operator()(Node* a, Node* b) {
        return a->f > b->f; // Min-heap based on f value
    }
};

int getH(int x, int y, int gx, int gy) { 
    return abs(x - gx) + abs(y - gy); 
}

void recordAndPrintPath(Node* goalNode, set<pair<int, int>>& final_record) {
    vector<pair<int, int>> path;
    Node* temp = goalNode;
    while (temp != nullptr) {
        final_record.insert({temp->x, temp->y});
        path.push_back({temp->x, temp->y});
        temp = temp->parent;
    }
    reverse(path.begin(), path.end());
    for (size_t i = 0; i < path.size(); i++) {
        cout << "(" << path[i].first << "," << path[i].second << ")" << (i < path.size() - 1 ? " -> " : "");
    }
    cout << endl;
}

int aStarMaze(int sx, int sy, int gx, int gy, set<pair<int, int>>& final_record) {
    // --- UPDATED: Using the custom comparator ---
    priority_queue<Node*, vector<Node*>, CompareNode> frontier;
    set<pair<int, int>> visited_in_search;
    
    Node* startNode = new Node(sx, sy, 0, getH(sx, sy, gx, gy), nullptr);
    frontier.push(startNode);
    visited_in_search.insert({sx, sy});

    int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};

    while (!frontier.empty()) {
        Node* curr = frontier.top();
        frontier.pop();

        if (curr->x == gx && curr->y == gy) {
            cout << "Path: ";
            recordAndPrintPath(curr, final_record);
            return curr->g;
        }

        for (int i = 0; i < 4; i++) {
            int nx = curr->x + dx[i], ny = curr->y + dy[i];
            if (nx >= 0 && nx < 5 && ny >= 0 && ny < 5 && maze[nx][ny] != 1) {
                if (visited_in_search.find({nx, ny}) == visited_in_search.end()) {
                    visited_in_search.insert({nx, ny});
                    int next_g = curr->g + 1;
                    frontier.push(new Node(nx, ny, next_g, next_g + getH(nx, ny, gx, gy), curr));
                }
            }
        }
    }
    return 0;
}

int main() {
    cout << "--- Maze A* Agent Path Tracking ---" << endl;
    vector<pair<int, int>> rewards = {{1, 4}, {2, 1}, {4, 0}, {4, 4}}; 
    int curX = 0, curY = 0, total_cost = 0;
    set<pair<int, int>> final_path_tiles;

    for (int i = 0; i < 4; i++) {
        total_cost += aStarMaze(curX, curY, rewards[i].first, rewards[i].second, final_path_tiles);
        curX = rewards[i].first; curY = rewards[i].second; 
    }

    cout << "\nUnique tiles on path: " << final_path_tiles.size() << endl; // Results in 16
    cout << "Total Cost: " << total_cost << endl;
    return 0;
}