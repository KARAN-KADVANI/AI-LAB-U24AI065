/*

Q1 The following figure shows the start state and goal state for the 8-puzzle problem.
Find the number of states explored before reaching the goal state using the BFS
algorithm.

*/

#include<bits/stdc++.h>

using namespace std;

typedef vector<int> state;

struct node {
    state matrix; 
    int distance;
};

int find_zero(const state & s ) {
    for(int i=0 ; i<9 ; i++) {
        if(s[i]==0) return i;
    }
    return -1;
}

void BFS_state_explored(state start,state goal) {

    queue<node> q;
    set<state> visited;

    q.push({start,0});
    visited.insert(start);

    int states_explored=0;

    int dilemma_row[]={-1,1,0,0};
    int dilemma_column[]={0,0,-1,1};

    while(!q.empty()) {
        node current=q.front();
        q.pop();
        states_explored++;
        
        if(current.matrix==goal) {
            cout << "GOAL REACHED !!" << endl;
            cout << "TOTAL DISTANCE : " << current.distance << endl;
            cout << "TOTAL NUMBER OF STATES EXPLORED : " << states_explored << endl; 
            return;
        }

        int zero_index=find_zero(current.matrix);
        int row=zero_index/3;
        int column=zero_index%3;


        for(int i=0 ; i<4 ; i++) {
            int new_row=row + dilemma_row[i];
            int new_column=column + dilemma_column[i];

            if(new_row>=0 && new_row < 3 && new_column >= 0 && new_column<3) {
                state new_matrix=current.matrix;
                swap(new_matrix[zero_index],new_matrix[new_row*3 + new_column]);
                if(visited.find(new_matrix)==visited.end()) {
                    q.push({new_matrix,current.distance+1});
                    visited.insert(new_matrix);
                }
            }
        }
    }
    cout << endl << " ------ NO SOLUTION FOUND -----" << endl;
}

int main() {

    state start = {7, 2, 4, 5, 0, 6, 8, 3, 1};
    state goal  = {0, 1, 2, 3, 4, 5, 6, 7, 8};

    BFS_state_explored(start, goal);

    return 0;
}