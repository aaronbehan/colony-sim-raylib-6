// Files such as txt, csv and map can be used for data storage and data extraction here

#include "header.h"

// Commits file contents to a dynamic array
Map translateMapFile(Rectangle renderingRect)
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
            printf("capacity reached!!!!!!");
            return map; 
        }

        if ((value == '\n') && !map.columns) {map.columns = size; map.columns++; } // the first instance of finding \n should tell us how wide the map is
        else if (value == '\n') map.rows++;                                        // every instance of a \n should tell us the height

        map.mapData[size] = value;
        size++;
    }
    
    fclose(filePointer);

    // Do not allow small files to inform map data, otherwise we get a segfault
    if ((map.columns < (int){renderingRect.width}) || (map.rows < (int){renderingRect.height})) 
    {
        printf("Map data file is too small.");

        free(map.mapData);
        Map map = { 0 };
        return map; 
    }

    return map;
}
