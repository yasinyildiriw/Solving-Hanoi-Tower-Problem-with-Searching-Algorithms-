/* 
    These functions are compulsory for search algorithms but they are specific
    to problems. More clearly, you must must update their blocks but do not change
    their input and output parameters.
    
    Also, you can add new functions at the end of file by declaring them in GRAPH_SEARCH.h
*/

#include "GRAPH_SEARCH.h"
#include "data_types.h"
#include <stdio.h>
#include <stdlib.h>

//______________________________________________________________________________
State* Create_State() {
    State *state = (State*)malloc(sizeof(State));
    int i,j;
    if (state == NULL)
        Warning_Memory_Allocation();

    // Initialize all pegs to 0
    for (i = 0; i < 3; i++) {
        for (j = 0; j < MAX_DISK; j++) {
            state->pegs[i][j] = 0;
        }
        state->top_disks[i] = 0;
    }

    // Put all disks on Peg 0 in decreasing order (bottom to top)
    for (i = 0; i < MAX_DISK; i++) {
        state->pegs[0][i] = MAX_DISK - i;
    }

    state->top_disks[0] = MAX_DISK;
    state->top_disks[1] = 0;
    state->top_disks[2] = 0;
    state->reduced = 0;

    // Disk 1 is on peg 0 initially
    state->peg = 0;

    printf("Initial state created:\n");
    Print_State(state);

    return state;
}

//______________________________________________________________________________
void Print_State(const State *state) {
	int i,j;
    for (i = 0; i < 3; i++) {
    	
        printf("Peg %d: ", i);
        for (j = 0; j < MAX_DISK; j++) {
            printf("%d ", state->pegs[i][j]);
        }
        printf("\n");
    }
    printf("Top disks: [%d, %d, %d]\n", state->top_disks[0], state->top_disks[1], state->top_disks[2]);
    printf("Disk 1 is on peg: %d\n", state->peg);
}

//______________________________________________________________________________
void Print_Action(enum ACTIONS action)
{
    int from = action / 3 + 1; // peg index 1-based
    int to   = action % 3 + 1;

    printf("Move from Peg %d to Peg %d\n", from, to);
}
//______________________________________________________________________________
int Result(const State *const parent_state, const enum ACTIONS action, Transition_Model *const trans_model)
{

    State new_state = *parent_state; // Copy the parent state to modify
    int from_where = -1;
    int to_where = action % 3;
    int i,j;

    // Determine from_where based on action
    for (i = 1; i <= 3; i++) {
        if (action < i * 3) {
            from_where = i -1;
            break;
        }
      
    }

    if (from_where == -1 || from_where == to_where)
    	
        return FALSE;
	
    int top = new_state.top_disks[from_where];// which disk are we transferring
	int reduce = new_state.reduced; 

    if (top == 0)
        return FALSE;

    // Check if the destination peg has any smaller disk on top
    for (j = MAX_DISK-top-reduce; j>=0; j--) {
    
        if (new_state.pegs[to_where][j] != 0) {
        	
            return FALSE;
        }
    }

    // Move the disk
   
    new_state.pegs[from_where][MAX_DISK - top-reduce] = 0;   // Remove from original peg
    new_state.pegs[to_where][MAX_DISK - top-reduce] = top;   // Place on target peg

    new_state.top_disks[to_where] = top;

    // Update top of from_where
    new_state.top_disks[from_where] = 0;
    for (i = 0; i < MAX_DISK; i++) {
        if (new_state.pegs[from_where][i] > 0) {
            new_state.top_disks[from_where] = new_state.pegs[from_where][i];
            break;
        }
    }
    new_state.peg = -1;  // Default: not found
	for (i = 0; i < 3; i++) {
	    for (j = 0; j < MAX_DISK; j++) {
	        if (new_state.pegs[i][j] == 1) {
	            new_state.peg = i;
	            break;  // stop as soon as found
	        }
	    }
	    if (new_state.peg != -1) break;
	    
	}

    // Optional: if disk 1 is on the last peg, reduce all peg values by 1
    if (new_state.peg == 2) {
    	new_state.reduced +=1;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < MAX_DISK; j++) {
                if (new_state.pegs[i][j] > 0) {
                    new_state.pegs[i][j] -= 1;
                	
                	}
				}
			if (new_state.top_disks[i]>0){
            	new_state.top_disks[i]-=1;
            }
        }
    }

    // Record the peg that has disk 1 (possibly for goal checking)

    trans_model->new_state = new_state;
    trans_model->step_cost = 1.0;
    return TRUE;
}


//______________________________________________________________________________
#include <math.h>

float Compute_Heuristic_Function(const State *const state, const State *const goal)
{
	State state1 = *state;
	float value;
    float sum = 0.0;
	int i,j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < MAX_DISK; j++) {
            value = (float)state1.pegs[i][j];
            if(value>0){
            	sum+=pow(2,value);
			}
            
			
        }
    }
  
    return sum;
}

//_______________ Update if your goal state is not determined initially ___________________________________
int Goal_Test(const State *const state, const State *const goal_state)
{
    return Compare_States(state, goal_state);
}

// ==================== WRITE YOUR OPTIONAL FUNCTIONS (IF REQUIRED) ==========================
State* Create_Goal_State() {
	int i,j;
    State* goal = (State*)malloc(sizeof(State));
    if (goal == NULL) {
        printf("Memory allocation failed for goal state.\n");
        exit(EXIT_FAILURE);
    }

    // Clear all pegs first
    for (i = 0; i < 3; i++) {
        for (j = 0; j < MAX_DISK; j++) {
            goal->pegs[i][j] = 0;
        }
        goal->top_disks[i] = 0;
    }

    // Fill peg 2 (index = 2) with disks from largest to smallest
    for (j = 0; j < MAX_DISK; j++) {
        goal->pegs[2][j] = 0;
    }

    // Update top_disks
    goal->top_disks[2] = 0;
    goal->top_disks[0] = 0;
    goal->top_disks[1] = 0;
	goal->reduced = MAX_DISK;
    // Disk 1 is on peg 2
    goal->peg = 2;

    // Optional: set heuristic to 0 (for A*)
    goal->h_n = 0.0;

    return goal;
}
