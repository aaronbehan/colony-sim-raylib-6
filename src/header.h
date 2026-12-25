#ifndef HEADER_H
#define HEADER_H

#include <stdlib.h>  // for mem allocation
#include <string.h>  // for memcpy
#include <stdio.h>
#include <math.h>    // for sqrtf
#include <stddef.h>  // for NULL definition
#include <stdbool.h>  // for bool definition

#include "include/raylib.h"
#include "include/raymath.h"


#define TILE_SIZE 16
#define MAX_MAP_ROWS 1000
#define MAX_MAP_COLUMNS 1000
#define SECOND 1.0f        // very close to one second


// Types and structure definitions
typedef enum GameScreen { TITLE, GAMEPLAY } GameScreen;
typedef enum RoomType { TESTROOM1, TESTROOM2 } RoomType;
typedef enum UnitType { STANDARD } UnitType;


// Global variables
extern GameScreen currentScreen; // simply declaring that this variable exists. we define it in main.c


// --- screens ---

void UpdateTitleScreen(void);
void UpdateGameplayScreen(void);


// ----- files.c -----

typedef struct Map {
    char* mapData;
    int columns;  // width
    int rows;     // height
} Map;

Map translateMapFile(Rectangle renderingRect);


// ---- gui.c -------

Rectangle* initialiseButtons(int numberOfButtons);
bool detectButtonMouseCollision(Rectangle* buttons, int* placeRoomState, int numberOfButtons);


// ----- map.c -------

typedef struct TileArchetype
{
    Texture2D atlas;
    char* texturePath;
    char* name;
} TileArchetype;

typedef struct PFNode {
    Vector2 position;
    float gCost; // how far the node is from the STARTING node
    float hCost; // (heuristic) how far the node is from the TARGET node
    float fCost; // gCost + hCost
    struct PFNode* parent; // Parent node for path reconstruction
    int walkable; // 1 if walkable, 0 if not
} PFNode;

typedef struct PFPath {
    PFNode* node;
    int numberOfTiles;
} PFPath;

TileArchetype* initialiseTileArchetypes(void);
int* returnMapData(Vector2 mapLimits);
PFPath aStar(Vector2 currentPos, Vector2 targetPos, Map mapData);


// --------- characters.c --------------------------------------------------------------------------

typedef struct UnitArchetype {
    Texture2D atlas;
    char* texturePath;
    char* name;

} UnitArchetype;

// typedef struct SkillTree {
    
// } SkillTree;

// typedef struct Composition 
//{
    // percentages or quantities??? of the following: this could supersede mass 
    //flesh
    //bone
    // could actually be something like a string. where an element of the world is represented by a char
    // for example: f = flesh (maybe 1kg?)
    //              b = bone  (maybe 1kg?)
    //              c = copper
    //              ffffbc  (this string tells us that the unit is 6kg, is comprised of 4 sixths flesh, 1 sixth bone, 1 sixth copper [maybe he's wearing a copper breastplate?] )
//}

typedef struct HierarchyOfNeeds {  // this dictates core, selfish behaviour. if a unit is thirsty, he seeks water
    int thirst;
    int hunger;
    int fatigue;
    int* health; // perhaps a unit could be inflicted with various known conditions?
    int socialEngagement;
} HierarchyOfNeeds;

typedef struct Characteristics {  // what dictates a unit's motivations?
    char sex;  // f/m
    float age;
    int size;  // in centimetres 
    int mass;  // in kilograms
    int* composition;  // what is the unit literally made out of? flesh, bone, but what about creatures that are made of rock, steel. could have a chemistry.c file to handle basic stuff 
    float strength;   // can inform something like carry capacity? fighting prowess. the fact that it is a float means it can affect other stats by multiplying it by either 0.9 or 1.1

    //SocialCharacteristics 
    float beauty;  // keep this as a float so that it can be a modifier! multiply other things by 1.1 or 0.9 in order to increase or reduce them respectively
    int* job;  // this could dictate where a character gravitates towards once their needs are met
    int reputation;
    char* religion;
    
    // Personality traits - what dictates a unit's motivation? 
    int godliness;  // how seriously they take their given religion???? who might they pledge themselves to? dogmatism?
    int resilience; // how easy is it to upset this unit. 
    int sanity;   // how rational its behaviour is
    int agreeableness;  // how likely is it that this unit will do another's bidding? 

    int willToDominate;  // how likely is it that this unit will enforce its will on another?
    int cowardice; // ???? 
    int pride;   // how li
    int avarice;  // how likely to steal?
    int lust;
    int envy;  
    int gluttony;
    int wrath;  // affects 
    int sloth;  // affects fatigue?
} Characteristics;

// For character creation
typedef struct Unit {
    UnitArchetype* consts;
    Texture2D sprite;
    Vector2 position;  
    PFPath waypoint;

    bool selected;  // selected with the mouse

    char* givenName;  // perhaps units with special names can be given special properities

    HierarchyOfNeeds needs;
    float* modifiers; // ??? if inflicted with a cold, should a modifier value be imposed on the unit's other values. strength * 0.8 for example. potion of awesomeness = reputation * 1.3

    float lineOfSight;

    Vector2* memory; // fixed array of vector2 pointers? this way, we can have fixed indices for remembering the location of specific things
                    // for example, the unit remembers that food was at or around {-24, -58} and food is always index 4. meanwhile, mr unit remembers
                    // that his bed is at {-41, -63} which is always at index 2. 
                    // INFORMATION EXCHANGE BETWEEN UNITS. if one unit knows where to find X, another unit can ask him and find out

    // bool* searching; // perhaps this does not actually need to be a stored variable, but rather can be dictated by the behaviour tree every frame
                        // for example, if a unit is hungry, there is no need to set a boolean searchFood value when the behaviour tree conditions will
                        // be the exact same and will trigger the unit to consult its memory for where it last saw food 

    int* inventory;  // what the unit is currently carrying around 

} Unit;

UnitArchetype* initialiseUnitArchetypes(void);
Unit initialiseUnit(UnitArchetype* archetypes, int archetype);
Unit* initialiseUnitArray(int numberOfUnits);


// --- items --- 

typedef struct ItemArchetype
{
    Texture2D atlas;
    char* texturePath;
    char* name;

} ItemArchetype;

typedef struct Item {
    char* itemName;
    // other item characteristics. properties. 
    Unit* owner; // unique unit reference can be imposed here to signify whether a unit thinks it owns this item. this could cause interesting conflicts
    // this would also have a composition. this indicates how edible an item is. if it's made of metal/wood, not edible. 
    

} Item;


// ----- rooms.c -----------

typedef struct RoomArchetype
{
    Texture2D atlas;
    char* texturePath;
    char* name;

    //animation frames
    // int number of upgrades
    // int* to a certain value that it will likely increase? for example, library might increment an invisible or invisible research value
} RoomArchetype;

typedef struct Room {
    RoomArchetype* consts;
    float x;
    float y;
    float width;
    float height;
} Room;

RoomArchetype* initialiseRoomArchetypes(void);
Room* initialiseRoomData(int numberOfRooms);
Room initialiseSingleRoom(int roomType, RoomArchetype* roomArchetypes);
void createRoom(Room* rooms, int* numberOfRooms, Vector2* mousePosGridLocked, Map* map);


// ----------- time.c -----------------------

typedef struct {
    float Lifetime;
}Timer;

void StartTimer(Timer* timer, float duration);
void UpdateTimer(Timer* timer);
bool TimerDone(Timer* timer);



#endif