#include "header.h"


// Files such as txt or csv can be used for data storage and extraction here

//https://stackoverflow.com/questions/1271064/how-do-i-loop-through-all-files-in-a-folder-using-c


// Commits file contents to a dynamic array
int* returnMapFileContents()
{
    FILE* filePointer = fopen("./files/data.map", "r");
    if (!filePointer) { printf("Can't open file\n"); return NULL; }

    int capacity = MAX_MAP_ROWS * MAX_MAP_COLUMNS; // as large as a map is allowed to be
    int *array = calloc(capacity, sizeof(int));  
    int size = 0;
    int value;

    while (fscanf(filePointer, "%d", &value) == 1)
    {
        if (size == capacity) 
        {

        }

        array[size] = value;
        size++;
    }
    
    fclose(filePointer);

    return array;
}
