#include "header.h"


// Files such as txt or csv can be used for data storage and extraction here

//https://stackoverflow.com/questions/1271064/how-do-i-loop-through-all-files-in-a-folder-using-c


// Commits file contents to a dynamic array
Map translateMapFile()
{
    Map map = { 0 };

    FILE* filePointer = fopen("./files/data.map", "r");
    if (!filePointer) { printf("Can't open file\n"); return map; }

    int capacity = MAX_MAP_ROWS * MAX_MAP_COLUMNS; // as large as a map is allowed to be

    map.mapData = calloc(capacity, sizeof(char));  
    int size = 0;
    char value;

    while (fscanf(filePointer, "%c", &value) == 1)
    {
        if (size == capacity) 
        {   
            printf("capacity reached");
            return map; 
        }

        if ((value == '\n') && !map.columns) {map.columns = size; map.columns++; } // the first instance of finding \n should tell us how wide the map is
        else if (value == '\n') map.rows++;                 // every instance of a \n should tell us the height

        map.mapData[size] = value;
        size++;
    }
    
    fclose(filePointer);

    return map;
}
