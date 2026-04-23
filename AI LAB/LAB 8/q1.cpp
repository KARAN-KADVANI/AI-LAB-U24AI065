#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <set>
#include <ctime>

using namespace std;

// Distance Matrix from Image (A=0, B=1, ... H=7)
const int N = 8;
int dists[N][N] = {
    {0, 10, 15, 20, 25, 30, 35, 40},
    {12, 0, 35, 15, 20, 25, 30, 45},
    {25, 30, 0, 10, 40, 20, 15, 35},
    {18, 25, 12, 0, 15, 30, 20, 10},
    {22, 18, 28, 20, 0, 15, 25, 30},
    {35, 22, 18, 28, 12, 0, 40, 20},
    {30, 35, 22, 18, 28, 32, 0, 15},
    {40, 28, 35, 22, 18, 25, 12, 0}
};

struct Node {
    vector<int> path;
    int cost;

    // AIMA Path Cost: g(n) = sum of edge costs
    void calculateCost() {
        cost = 0;
        for (int i = 0; i < path.size() - 1; i++) {
            cost += dists[path[i]][path[i+1]];
        }
        if (path.size() == N) cost += dists[path.back()][path[0]]; // Return to A
    }

    bool operator<(const Node& other) const { return cost < other.cost; }
};

// Local Beam Search with width k
void localBeamSearch(int k) {
    vector<Node> beam;
    
    // Initial: k random permutations starting with City A (0)
    for (int i = 0; i < k; i++) {
        Node n;
        n.path = {0, 1, 2, 3, 4, 5, 6, 7};
        random_shuffle(n.path.begin() + 1, n.path.end());
        n.calculateCost();
        beam.push_back(n);
    }

    int iterations = 100; // Stopping criterion
    while (iterations--) {
        vector<Node> successors;
        for (auto& current : beam) {
            // Successors: Swap mutation as action
            for (int i = 1; i < N; i++) {
                for (int j = i + 1; j < N; j++) {
                    Node next = current;
                    swap(next.path[i], next.path[j]);
                    next.calculateCost();
                    successors.push_back(next);
                }
            }
        }
        sort(successors.begin(), successors.end());
        
        // Select k best states from all successors
        beam.clear();
        for (int i = 0; i < k && i < successors.size(); i++) {
            beam.push_back(successors[i]);
        }
    }

    cout << "Beam Width k=" << k << " | Best Cost: " << beam[0].cost << " | Path: ";
    for (int city : beam[0].path) cout << (char)('A' + city) << " ";
    cout << "A" << endl;
}

int main() {
    srand(time(0));
    cout << "--- Local Beam Search Analysis ---" << endl;
    localBeamSearch(3);
    localBeamSearch(5);
    localBeamSearch(10);
    return 0;
}