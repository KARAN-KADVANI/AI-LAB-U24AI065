/*

Q1 The following figure shows the start state and goal state for the 8-puzzle problem.
Find the number of states explored before reaching the goal state using the BFS
algorithm.

*/

#include<bits/stdc++.h> 

using namespace std;

typedef vector<int> state;//changing the name of data structure vector<int> to state, because inside it , vector of state will be stored. 

struct node {
    state matrix; //represent state
    int distance;//represent depth level.
};

//using QUEUE for DFS traversal.

//explicitly forming a QUEUE.

struct Queue {
    vector<node> arr;
    int front;
    int rear;

    Queue() {
        front = 0;
        rear = 0; 
    }

    void enqueue(node n) {
        arr.push_back(n);
        rear++; 
    }

    node dequeue() {
        // Returns the element at front and then increments front
        return arr[front++]; 
    }

    bool isEmpty() {
        // If front catches up to or passes rear, the queue is empty
        return front >= rear;
    }
    
    int size() {
        return rear - front;
    }

    node get_front() {
        return arr[front];
    }
};


//for finding zero in the vector of state
//const is used to prevent changes in state vector during the program run.
int find_zero(const state & s ) {
    for(int i=0 ; i<9 ; i++) {
        if(s[i]==0) return i;
    }
    return -1;//if not found return -1 .
}

//function for BFS traveresal
void BFS_state_explored(state start,state goal) {

    Queue q;//initialising a queue named as variable 'q'.
    set<state> visited;//using a set of vectors named visited to check whether the current state vector is visited or not.

    q.enqueue({start,0});//adding he starting node in queue.
    visited.insert(start);//adding the front most element into the queue.

    int states_explored=0;//variable for keep tracking the total states explored during the traversal.

    //it is used for moving the zero to the "up","down","left" and "right".
    

    /*
    
    dr dc movement 
    -1 0    up     
    1  0   down 
    0 -1   left
    0  1   right 

    */

    int d_row[]={-1,1,0,0};
    int d_column[]={0,0,-1,1};

    //main block of code runs until the queue is empty.

    while(!q.isEmpty()) {
        node current=q.get_front();//current node is the front element present in the queue.
        q.dequeue();//after storing the first element in current we will explore all possible state formed from it 
        //and dequeue it from the queue to prevent repetation of steps 

        states_explored++;//explored the element 
        

        //check if the current matrix is equal to the goal matrix

        if(current.matrix==goal) {
            cout << "GOAL REACHED !!" << endl;
            cout << "TOTAL DISTANCE : " << current.distance << endl;
            cout << "TOTAL NUMBER OF STATES EXPLORED : " << states_explored << endl; 
            return;
        }


        int zero_index=find_zero(current.matrix);//storing the index at which zero is present 
        int row=zero_index/3;//storing the current row number.
        int column=zero_index%3;//storing the current column number.

        //checking up,down,left and right state

        for(int i=0 ; i<4 ; i++) {
            int new_row=row + d_row[i];//new row after shifting 
            int new_column=column + d_column[i];//new column after shifting

            //if the 0 is present in corner or edge place then if condition will fail for some shifts.

            if(new_row>=0 && new_row < 3 && new_column >= 0 && new_column<3) {
                state new_matrix=current.matrix;//storing current matrix into new matrix
                swap(new_matrix[zero_index],new_matrix[new_row*3 + new_column]);//shifting zero to the up or down or right or left position.
                //checking if the state obtained after shifting 0s position it is visited or not.
                if(visited.find(new_matrix)==visited.end()) {
                    q.enqueue({new_matrix,current.distance+1});
                    visited.insert(new_matrix);
                }
            }
        }
    }
    cout << endl << " NO SOLUTION FOUND " << endl;//if not found then no print no solution found.
}

int main() {
    //start and goal matrix as given in the question.
    state start = {7, 2, 4, 5, 0, 6, 8, 3, 1};
    state goal  = {0, 1, 2, 3, 4, 5, 6, 7, 8};

    BFS_state_explored(start, goal);//BFS traversal function call 

    return 0;
}
