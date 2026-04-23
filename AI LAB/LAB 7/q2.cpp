#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cmath>
#include <iomanip>

using namespace std;

typedef vector<int> State; // Index = Column, Value = Row

// Valid Heuristic: Number of pairs of attacking queens
int getH(const State& state) {
    int attacks = 0;
    int n = state.size();
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (state[i] == state[j] || abs(state[i] - state[j]) == abs(i - j)) {
                attacks++;
            }
        }
    }
    return attacks;
}

State getRandomState() {
    State s(8);
    for (int i = 0; i < 8; i++) s[i] = rand() % 8;
    return s;
}

// 1. First-Choice Hill Climbing
pair<int, int> firstChoice(State current) {
    int steps = 0;
    while (true) {
        int current_h = getH(current);
        if (current_h == 0) return {0, steps};
        bool improved = false;
        for (int i = 0; i < 100; i++) { // Randomly sample neighbors
            int col = rand() % 8, row = rand() % 8;
            int old = current[col];
            current[col] = row;
            if (getH(current) < current_h) {
                improved = true; steps++; break;
            }
            current[col] = old;
        }
        if (!improved) return {getH(current), steps};
    }
}

// 2. Random-Restart Hill Climbing
pair<int, int> randomRestart() {
    int totalSteps = 0;
    while (true) {
        State current = getRandomState();
        while (true) {
            int curH = getH(current);
            if (curH == 0) return {0, totalSteps};
            State bestN = current; int bestH = curH;
            for (int c = 0; c < 8; c++) {
                int oldR = current[c];
                for (int r = 0; r < 8; r++) {
                    if (r == oldR) continue;
                    current[c] = r;
                    int nh = getH(current);
                    if (nh < bestH) { bestH = nh; bestN = current; }
                }
                current[c] = oldR;
            }
            if (bestH >= curH) break; // Stuck, trigger Restart
            current = bestN; totalSteps++;
        }
    }
}

// 3. Simulated Annealing
pair<int, int> simulatedAnnealing(State current) {
    int steps = 0;
    double T = 100.0;
    while (T > 0.01 && getH(current) > 0) {
        int curH = getH(current);
        int col = rand() % 8, row = rand() % 8;
        int oldR = current[col];
        State next = current; next[col] = row;
        int nextH = getH(next);
        int dE = curH - nextH;
        if (dE > 0 || (exp(dE / T) > (double)rand() / RAND_MAX)) {
            current = next;
        }
        T *= 0.99; // Cooling schedule
        steps++;
    }
    return {getH(current), steps};
}

void runExperiment(string name) {
    cout << "\n--- Algorithm: " << name << " ---\n";
    cout << "Trial | Init H | Final H | Steps | Status\n";
    int success = 0;
    for (int i = 1; i <= 50; i++) {
        State start = getRandomState();
        int initH = getH(start);
        pair<int, int> res;
        if (name == "First-Choice") res = firstChoice(start);
        else if (name == "Random-Restart") res = randomRestart();
        else res = simulatedAnnealing(start);
        if (res.first == 0) success++;
        cout << setw(5) << i << " | " << setw(6) << initH << " | " << setw(7) << res.first 
             << " | " << setw(5) << res.second << " | " << (res.first == 0 ? "SUCCESS" : "FAIL") << endl;
    }
    cout << "Success Rate: " << (success / 50.0) * 100 << "%\n";
}

int main() {
    srand(time(0));
    runExperiment("First-Choice");
    runExperiment("Random-Restart");
    runExperiment("Simulated-Annealing");
    return 0;
}