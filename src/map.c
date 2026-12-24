#include "header.h"

TileArchetype* initialiseTileArchetypes(void) 
{
    // Consts
    TileArchetype dataStack[] = {

        {   // 0
            .texturePath = "assets/airTile.png",
            .name = "Air Tile",
        },

        {   // 1
            .texturePath = "assets/dirtTile.png",
            .name = "Dirt Tile"
        }
    };

    int sumOfArchetypes = sizeof(dataStack) / sizeof(dataStack[0]);  // Total number of bytes comprising dataStack divided by number of bytes comprising one item in the array

    TileArchetype* dataHeap = (TileArchetype*)malloc(sizeof(TileArchetype) * (sumOfArchetypes));
    memcpy(dataHeap, dataStack, sizeof(dataStack));

    for (int i = 0; i < sumOfArchetypes; i++) 
    {   // remember that atlas is a 2D texture, which already contains height/width data. then just divide by TILE_SIZE for its tile based dimensions 
        dataHeap[i].atlas = LoadTexture(dataHeap[i].texturePath);
    }

    return dataHeap;
}


// --- Pathfinding ---

// Function to find the node with the lowest fCost in the open list. A star prioritises node with lowest fCost. Compatible.
PFNode* findLowestFCostNode(PFNode** openList, int openListSize) // whenever an array is passed as an argument, the array decays to a pointer to its first element. hence the pointer to a pointer PFNode**
{
    PFNode* lowest = openList[0];  // asserts that the lowest F cost is openList[0]
    for (int i = 1; i < openListSize; i++) // then checks that assertion against all other F costs in openList, starting at index 1
    {
        if (openList[i]->fCost < lowest->fCost || (openList[i]->fCost == lowest->fCost && openList[i]->hCost < lowest->hCost)) {  // lower H cost is the deciding factor when considering F costs of equivalent values
            lowest = openList[i];  // reassigns lowest to the newly discovered lower F cost
        }
    }
    return lowest;
}

// Reconstruct the path from the end node to the start node. Compatible. 
PFPath reconstructPath(PFNode* endNode) 
{
    PFPath path;
    path.numberOfTiles = 0;

    PFNode* current = endNode;
    while (current != NULL) // The loop is purely to count path.numberOfTiles variable
    {
        current = current->parent; // the parent of the very first node will be null
        path.numberOfTiles++;
    }

    // creating a DEEP copy! that means we can free all other memory used to get to this point
    path.node = (PFNode*)malloc(path.numberOfTiles * sizeof(PFNode));  // path.node is a pointer struct member and we must declare how many nodes go into it
    
    current = endNode;
    for (int i = 0; i < path.numberOfTiles; i++) // Populating array with nodes going from end to start
    {
        path.node[i] = *current;  // using pointers to each successive node from end to start
        current = current->parent; 
    }

    // for (int i = 0; i < path.numberOfTiles / 2; i++) // Reversing the array so that it's easy for a unit to follow
    // {
    //     PFNode temp = path.node[i];
    //     path.node[i] = path.node[path.numberOfTiles - 1 - i];
    //     path.node[path.numberOfTiles - 1 - i] = temp;
    // }

    return path;
}

// Get neighbors of a node
int getNeighbors(Map mapData, PFNode* currentNode, PFNode** neighbors) {

    int count = 0;
    
    for (int dx = -1; dx <= 1; dx++) {  // starts at the west corner
        for (int dy = -1; dy <= 1; dy++) {  
            if (dx == 0 && dy == 0) continue; // Skip currentNode

            // Quick and dirty disable diagonal movement
            if (dx == -1 && dy == -1) continue; // Skip currentNode
            if (dx == -1 && dy == 1) continue; // Skip currentNode
            if (dx == 1 && dy == -1) continue; // Skip currentNode
            if (dx == 1 && dy == 1) continue; // Skip currentNode

            int nx = currentNode->position.x + dx;  // taking currentNode.x, adding dx (which could be a negative number) to it   and then storing it in nx
            int ny = currentNode->position.y + dy;  // taking currentNode.y, adding dy to it   and then storing it in ny

            // Checking whether we have reached the edge of the map data
            if (nx < 0 || nx >= mapData.columns ||
                ny < 0 || ny >= mapData.rows)
            {
                continue;
            }

            // row * cols + col
            if (mapData.mapData[(ny * mapData.columns) + nx] == '0') // here, i am checking the position around currentNode inside mapData for walls (which are represented by 1 inside the array)
            {
                PFNode* neighborNode = (PFNode*)calloc(1, sizeof(PFNode));  // initialise the node. apparently very expensive to calloc every time. probably stupid. chatgpt implies i should abandon the idea
                neighborNode->position.x = nx;
                neighborNode->position.y = ny;

                neighbors[count++] = neighborNode;  // and add it to neighbours array while incrementing count by 1
            }
        }
    }

    return count;
}

// Checks if the node is present in the list
int isNodeInList(PFNode** list, int listSize, PFNode* node) 
{
    for (int i = 0; i < listSize; i++) 
    {
        if (list[i]->position.x == node->position.x && list[i]->position.y == node->position.y) {  // this can be simplified through use of vector struct
            return 1;
        }
    }
    return 0;
}

// Return pointer to existing node in a list matching node's position, or NULL if not found
PFNode* getNodeFromList(PFNode** list, int listSize, PFNode* node)
{
    for (int i = 0; i < listSize; i++)
    {
        if (list[i]->position.x == node->position.x && list[i]->position.y == node->position.y) {
            return list[i];
        }
    }
    return NULL;
}


// Function to calculate the heuristic (Euclidean distance)
float calculateHeuristic(PFNode* a, PFNode* b) {
    return sqrtf((a->position.x - b->position.x) * (a->position.x - b->position.x) + (a->position.y - b->position.y) * (a->position.y - b->position.y));
}

// The core function of pathfinding logic
PFPath aStar(Vector2 currentPos, Vector2 targetPos, Map mapData)
{
    // Initialising start and end nodes
    PFNode* startNode = (PFNode*)malloc(sizeof(PFNode));  // don't forget to free this and the endNode!
    startNode->position.x = currentPos.x;
    startNode->position.y = currentPos.y;
    startNode->gCost = 0.0f;
    startNode->hCost = 0.0f;
    startNode->fCost = 0.0f;
    startNode->parent = NULL;
    
    PFNode* endNode = (PFNode*)malloc(sizeof(PFNode));
    endNode->position.x = targetPos.x;
    endNode->position.y = targetPos.y;
    endNode->gCost = 0.0f;
    endNode->hCost = 0.0f;
    endNode->fCost = 0.0f;
    endNode->parent = NULL;

    PFPath path = { 0 };  // the path i can expect to return upon finding endNode

    int openListAllowance = 20;  // DELIBERATELY QUITE LOW SO THAT YOU REMEMBER TO FIX THIS! the idea is that if this allowance is exceeded, then we manually allocate more, but this has not been done yet
    int closedListAllowance = 20;

    PFNode** openList = (PFNode**)malloc(sizeof(PFNode*) * openListAllowance);
    int openListSize = 0;

    PFNode** closedList = (PFNode**)malloc(sizeof(PFNode*) * closedListAllowance);  
    int closedListSize = 0;

    openList[openListSize++] = startNode;  // putting the first node into the start list and then incrementing by 1

    while (openListSize > 0) // loop will not stop until it has exhausted all nodes
    {
        PFNode* currentNode = findLowestFCostNode(openList, openListSize);  // searches through openList and assigns node with lowest F cost to current node

        // Remove currentNode from openList
        for (int i = 0; i < openListSize; i++) // iterates through openList
        {
            if (openList[i] == currentNode) // it finds the currentNode inside openList
            {
                openList[i] = openList[--openListSize];  // it takes the very last element in openList and puts it at the address currentNode was found at
                break;
            } // i get that you're concerned about the ACTUAL CONTENTS of the list, but, because openlistsize is decremented (momentarily) to 0, it is basically the same as being empty because the next value to be added to the list will be at index 0 because it has been reduced to this value on the first iteration of the root for loop
        }
        
        // Before adding current node to closedList, check if memory has been exceeded and add more if necessary
        if ((closedListSize + 1) >= closedListAllowance)  
        {
            closedListAllowance = 2 * closedListSize;
            PFNode** temp = realloc(closedList, sizeof(PFNode*) * (closedListAllowance));  // not sure whether PFNode needs to be a pointer or a pointer to a pointer
            if (temp) closedList = temp;
        }
        closedList[closedListSize++] = currentNode;  // adds currentNode to closedList and increases closedListSize by 1
            
        if ((currentNode->position.x == endNode->position.x) && (currentNode->position.y == endNode->position.y))  // exit function if currentNode has reached endNode coordinates
        {
            path = reconstructPath(currentNode);  // make sure that this is a deep copy of path data

            // free all memory
            for (int i = 0; i < openListSize; i++) free(openList[i]);
            free(openList);

            for (int i = 0; i < closedListSize; i++) free(closedList[i]);
            free(closedList);

            free(endNode);

            return path;
        }

        PFNode* neighbors[8];  // creates a pointer to an array of 8 neighbours
        int neighborCount = getNeighbors(mapData, currentNode, neighbors);  // stores 8 nodes (that neighbour currentNode) in neighbours array and returns number of neighbours created. only neighbours that are out of bounds or inside a wall do not get created

        for (int i = 0; i < neighborCount; i++) // iterates through the newly made neighbours array
        {
            PFNode* neighbor = neighbors[i];

            // If neighbor is in closed list, discard the newly allocated neighbor
            if (isNodeInList(closedList, closedListSize, neighbor)) {
                free(neighbor);
                continue;
            }

            float tentativeGCost = currentNode->gCost + calculateHeuristic(currentNode, neighbor);

            // Check if an equivalent node already exists in openList
            PFNode* existingOpen = getNodeFromList(openList, openListSize, neighbor);

            if (existingOpen == NULL) {
                // Not present in open list: add the newly allocated neighbor
                if ((openListSize + 1) >= openListAllowance) 
                { // checking if more memory is needed
                    openListAllowance = (openListAllowance > 0) ? (2 * openListAllowance) : 4;
                    PFNode** temp = realloc(openList, sizeof(PFNode*) * (openListAllowance));
                    if (temp) openList = temp;
                }
                // initialise its members before pushing
                neighbor->gCost = tentativeGCost;
                neighbor->hCost = calculateHeuristic(neighbor, endNode);
                neighbor->fCost = neighbor->gCost + neighbor->hCost;
                neighbor->parent = currentNode;

                openList[openListSize++] = neighbor;
            } else {
                // An equivalent node exists in open list: see if this path is better
                if (tentativeGCost < existingOpen->gCost) {
                    existingOpen->gCost = tentativeGCost;
                    existingOpen->parent = currentNode;
                    existingOpen->hCost = calculateHeuristic(existingOpen, endNode);
                    existingOpen->fCost = existingOpen->gCost + existingOpen->hCost;
                }
                // discard the duplicate allocation
                free(neighbor);
            }
        }
    }

    // free all memory
    for (int i = 0; i < openListSize; i++) free(openList[i]);
    free(openList);

    for (int i = 0; i < closedListSize; i++) free(closedList[i]);
    free(closedList);

    free(endNode);

    return path;  // this just mitigates an annoying warning
}




