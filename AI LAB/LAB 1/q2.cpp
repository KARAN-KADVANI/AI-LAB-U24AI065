#include<bits/stdc++.h>
using namespace std;

unordered_map<string, vector<string>> graph;

// Changed to support directed edges based on the image arrows
void addEdge(string from, string to, bool bidirectional = false) {
    graph[from].push_back(to);
    if (bidirectional) {
        graph[to].push_back(from);
    }
}

void BFS(string start) {
    unordered_set<string> visited;
    queue<string> q;

    q.push(start);
    visited.insert(start);
    while(!q.empty()){
        string curr = q.front();
        q.pop();
        for(auto frnd : graph[curr]){
            if(!visited.count(frnd)){
                visited.insert(frnd);
                q.push(frnd);
                cout << curr << " -> " << frnd << endl;
            }
        }
    }
}

void DFS(string current, unordered_set<string>& visited) {
    visited.insert(current);
    for(string near : graph[current]){
        if(!visited.count(near)){
            cout << current << " -> " << near << endl;
            DFS(near, visited);
        }
    }
}

int main() {
    // Mapping based on the specific arrows in the image 
    
    // Raj connections
    addEdge("Raj", "Priya", true);   // Bidirectional arrow [cite: 42, 54]
    addEdge("Raj", "Sunil", true);   // Bidirectional arrow [cite: 42, 47]
    
    // Priya connections
    addEdge("Priya", "Aarav");       // Unidirectional: Priya -> Aarav [cite: 54, 57]
    addEdge("Priya", "Akash");       // Unidirectional: Priya -> Akash [cite: 54, 46]
    
    // Sunil connections
    addEdge("Sunil", "Akash");       // Unidirectional: Sunil -> Akash [cite: 47, 46]
    addEdge("Sunil", "Sneha");       // Unidirectional: Sunil -> Sneha [cite: 47, 50]
    
    // Akash connections
    addEdge("Akash", "Raj");         // Unidirectional: Akash -> Raj [cite: 46, 42]
    addEdge("Akash", "Neha", true);  // Bidirectional: Akash <-> Neha [cite: 46, 59]
    
    // Neha (Center) connections
    addEdge("Neha", "Priya");        // Unidirectional: Neha -> Priya [cite: 59, 54]
    addEdge("Neha", "Aarav");        // Unidirectional: Neha -> Aarav [cite: 59, 57]
    
    // Sneha connections
    addEdge("Sneha", "Neha");        // Unidirectional: Sneha -> Neha [cite: 50, 59]
    addEdge("Sneha", "Rahul", true); // Bidirectional: Sneha <-> Rahul [cite: 50, 67]
    
    // Maya connections
    addEdge("Maya", "Sunil");        // Unidirectional: Maya -> Sunil [cite: 52, 47]
    addEdge("Maya", "Sneha");        // Unidirectional: Maya -> Sneha [cite: 52, 50]
    addEdge("Maya", "Arjun");        // Unidirectional: Maya -> Arjun [cite: 52, 68]
    
    // Rahul connections
    addEdge("Rahul", "Neha", true);  // Bidirectional: Rahul <-> Neha [cite: 67, 61]
    addEdge("Rahul", "Arjun", true); // Bidirectional: Rahul <-> Arjun [cite: 67, 66]
    addEdge("Rahul", "Pooja");       // Unidirectional: Rahul -> Pooja [cite: 67, 70]
    
    // Others
    addEdge("Aarav", "Neha");        // Unidirectional: Aarav -> Neha (Right) [cite: 57, 61]
    addEdge("Arjun", "Neha");        // Unidirectional: Arjun -> Neha (Right) [cite: 66, 61]
    addEdge("Arjun", "Arjun");       // Unidirectional: Arjun -> Arjun (Bottom) [cite: 66, 68]
    addEdge("Pooja", "Arjun");       // Unidirectional: Pooja -> Arjun (Bottom) [cite: 70, 68]
    addEdge("Arjun", "Pooja");       // Unidirectional: Arjun (Bottom) -> Pooja (Bottom) [cite: 68, 69]

    cout << "Travel using BFS (Starting from Sneha):" << endl;
    BFS("Sneha");

    cout << "\n\nTravel using DFS (Starting from Sneha):" << endl;
    unordered_set<string> v;
    DFS("Sneha", v);

    return 0;
}