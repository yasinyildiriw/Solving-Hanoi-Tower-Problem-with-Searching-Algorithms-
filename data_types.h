#ifndef DATA_TYPES_H
#define DATA_TYPES_H
#define MAX_DISK 3
#define ACTIONS_NUMBER  9 

// ==================== WRITE YOUR OPTIONAL DATA TYPES IF YOU NEED =============

enum CITIES 
{
	Arad,    Bucharest, Craiova,  Drobeta, Eforie,
	Fagaras, Giurgiu,   Hirsova,  Iasi,    Lugoj,
	Mehadia, Neamt,     Oradea,   Pitesti, Rimnicu_Vilcea,
	Sibiu,   Timisoara, Urziceni, Vaslui,  Zerind
};

enum PEGS{
	First,Second,Third
};
// ====== WRITE YOUR COMPULSORY (BUT SPECIFIC TO THE PROBLEM) DATA TYPES =======

enum ACTIONS // All possible actions
{
	First_to_First,   First_to_Second,    First_to_Third,
	Second_to_First,  Second_to_Second,   Second_to_Third,
	Third_to_First,   Third_to_Second,    Third_to_Third
};

typedef struct {
    int pegs[3][MAX_DISK];
    int top_disks[3];
    int peg; // maybe for identifying final peg of disk 1?
    int reduced;
    float h_n;
} State;

// ================== YOU DO NOT NEED TO CHANGE THIS PART ======================

enum METHODS
{
	BreastFirstSearch = 1,   UniformCostSearch = 2,        DepthFirstSearch = 3,    
	DepthLimitedSearch= 4,   IterativeDeepeningSearch = 5, GreedySearch = 6,
    AStarSearch = 7, GeneralizedAStarSearch = 8  
};

// This struct is used to determine a new state and action in transition model
typedef struct Transition_Model
{
    State new_state;
    float step_cost;
}Transition_Model;

typedef struct Node
{
    State state;
    float path_cost;
    enum ACTIONS action; //The action applied to the parent to generate this node
    struct Node *parent;
    int Number_of_Child; // required for depth-first search algorithms
}Node;

typedef struct Queue  // Used for frontier
{
    Node *node;
    struct Queue *next;
}Queue;



#endif
