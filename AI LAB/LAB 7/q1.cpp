#include <iostream>
#include <vector>
#include <ctime>
#include <cmath>
#include <iomanip>

using namespace std;

typedef vector<int> State; // Index = Column, Value = Row

// Heuristic: Number of pairs of attacking queens
int getH(const State& s) {
    int h = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = i + 1; j < 8; j++) {
            if (s[i] == s[j] || abs(s[i] - s[j]) == abs(i - j)) h++;
        }
    }
    return h;
}

// AIMA Steepest-Ascent: Moves only if a neighbor is strictly better
void steepestAscent(int trialNum, int& totalSolved) {
    State current(8);
    for(int i=0; i<8; i++) current[i] = rand() % 8;
    
    int initH = getH(current);
    int steps = 0;
    
    while (true) {
        int currentH = getH(current);
        State bestNeighbor = current;
        int bestH = currentH;

        for (int col = 0; col < 8; col++) {
            for (int row = 0; row < 8; row++) {
                if (row == current[col]) continue;
                State neighbor = current;
                neighbor[col] = row;
                int nh = getH(neighbor);
                if (nh < bestH) {
                    bestH = nh;
                    bestNeighbor = neighbor;
                }
            }
        }

        if (bestH >= currentH) { // Local Minimum Reached
            bool solved = (currentH == 0);
            if(solved) totalSolved++;
            cout << "Trial " << setw(2) << trialNum << " | Init H: " << setw(2) << initH 
                 << " | Final H: " << setw(2) << currentH << " | Steps: " << setw(2) << steps 
                 << " | Status: " << (solved ? "SOLVED" : "FAIL (Local Min)") << endl;
            break;
        }
        current = bestNeighbor;
        steps++;
    }
}

int main() {
    srand(time(0));
    int solved = 0;
    cout << "--- Q1: Steepest-Ascent Hill Climbing (50 Trials) ---\n";
    for (int i = 1; i <= 50; i++) steepestAscent(i, solved);
    cout << "\nTotal Solved: " << solved << "/50 Success Rate: " << (solved/50.0)*100 << "%" << endl;
    return 0;
}