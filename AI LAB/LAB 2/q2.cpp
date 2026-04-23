#include<bits/stdc++.h>
using namespace std;

typedef vector<int> state;

struct node {
    state matrix; //a matrix which represents the 8-puzzle problem contents in single vector 3*3=9.
    int distance; // This is the depth for traversal 
};


#define MAX_SIZE 200000 // Large enough for your 8-puzzle search


struct Stack {
    node* arr;
    int top;
    int capacity;

    // Constructor: Allocates memory on the heap
    Stack(int size = MAX_SIZE) {
        capacity = size;
        arr = new node[capacity]; 
        top = -1; // -1 indicates the stack is empty
    }

    // Destructor: Frees memory to prevent leaks
    ~Stack() {
        delete[] arr;
    }

    bool isFull() {
        return top == capacity - 1;
    }

    bool isEmpty() {
        return top == -1;
    }

    void push(node n) {
        if (isFull()) {
            cout << "Stack Overflow!" << endl;
            return;
        }
        arr[++top] = n; // Increment top, then insert
    }

    node pop() {
        if (isEmpty()) {
            cout << "Stack Underflow!" << endl;
            return { {}, -1 }; // Return empty node
        }
        return arr[top--]; // Return element, then decrement top
    }

    node peek() {
        if (!isEmpty()) return arr[top];
        return { {}, -1 };
    }

};

int find_zero(const state & s) {
    for(int i=0; i<9; i++) if(s[i]==0) return i;
    return -1;
}

void DFS_state_explored(state start, state goal, int depth_limit = 100000) {
    Stack s; // Use stack for DFS
    set<state> visited;

    s.push({start, 0});
    int states_explored = 0;

    int d_row[] = {-1, 1, 0, 0}; // Up, Down, Left, Right
    int d_col[] = {0, 0, -1, 1};

    while(!s.isEmpty()) {
        node current = s.peek();
        s.pop();

        // Standard DFS doesn't always use a global visited set like BFS
        // but for AI puzzles, we must track visited to avoid cycles
        if(visited.count(current.matrix)) continue;
        visited.insert(current.matrix);            
        
        states_explored++;

        if(current.matrix == goal) {
            cout << "GOAL REACHED (DFS) !!" << endl;
            cout << "TOTAL PATH COST (DEPTH): " << current.distance << endl;
            cout << "TOTAL NUMBER OF STATES EXPLORED: " << states_explored << endl; 
            return;
        }

        // Limit depth to prevent infinite searching
        if(current.distance < depth_limit) {
            int zero_idx = find_zero(current.matrix);
            int r = zero_idx / 3;
            int c = zero_idx % 3;

            for(int i = 0; i < 4; i++) {
                int nr = r + d_row[i];
                int nc = c + d_col[i];

                if(nr >= 0 && nr < 3 && nc >= 0 && nc < 3) {
                    state next_s = current.matrix;
                    swap(next_s[zero_idx], next_s[nr * 3 + nc]);
                    s.push({next_s, current.distance + 1});
                }
            }
        }
    }
    cout << "No solution found within depth limit." << endl;
}

int main() {
    state start = {7, 2, 4, 5, 0, 6, 8, 3, 1};
    state goal  = {0, 1, 2, 3, 4, 5, 6, 7, 8};

    DFS_state_explored(start, goal);
    return 0;
}