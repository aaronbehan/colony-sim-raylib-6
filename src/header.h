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


typedef struct Map {
    char* mapData;
    int columns;  // width
    int rows;     // height
} Map;


void UpdateTitleScreen(void);
void UpdateGameplayScreen(void);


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


// --------- characters.c ---------------------------------------------------------------------------------------------

typedef struct UnitArchetype {
    Texture2D atlas;
    char* texturePath;
    char* name;

} UnitArchetype;

typedef struct HierarchyOfNeeds {  // this dictates core, selfish behaviour. if a unit is thirsty, he seeks water
    int thirst;
    int hunger;
    int fatigue;
    int* health; // perhaps a unit could be inflicted with various known conditions?
    int socialEngagement;
} HierarchyOfNeeds;

typedef struct PersonalityTraits {  // what dictates a unit's motivations?
    int godliness;  // how seriously they take their given religion???? who might they pledge themselves to? dogmatism?
    int resilience; // how easy is it to upset this unit. 
    int sanity;   // how rational its behaviour is
    int agreeableness;  // how likely is it that this unit will do another's bidding? 

    int willToDominate;  // how likely is it that this unit will enforce its will on another?
    int pride; 
    int avarice;
    int lust;
    int envy;
    int gluttony;
    int wrath;
    int sloth;
} PersonalityTraits;

// typedef struct SkillTree {
    
// } SkillTree;

typedef struct PhysicalCharacteristics {  
    bool sex;
    int age;
    int size;
    int mass;
    int strength;   // can inform something like capacity, fighting prowess
} PhysicalCharacteristics;

typedef struct SocialCharacteristics {  
    int* skills;  // skill tree? what is this unit's job? what do they contribute? 
    int reputation;
    char* religion;
} SocialCharacteristics;

// For character creation
typedef struct Unit {
    UnitArchetype* consts;
    Texture2D sprite;
    Vector2 position;  
    PFPath waypoint;

    bool selected;  // selected with the mouse

    char* givenName;

    PhysicalCharacteristics characteristics;
    HierarchyOfNeeds needs;
    PersonalityTraits traits;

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

typedef struct Item {
    char* itemName;
    // other item characteristics. properties. 
    Unit* owner; // unique unit reference can be imposed here to signify whether a unit thinks it owns this item. this could cause interesting conflicts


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


// ----- files.c -----

Map translateMapFile(Rectangle renderingRect);


#endif