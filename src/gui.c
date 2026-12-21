#include "header.h"


// static Texture2D buttonTexture;


Rectangle* initialiseButtons(int numberOfButtons)
{
    Rectangle* roomCreationButtons = malloc(sizeof(Rectangle) * (numberOfButtons));

    roomCreationButtons[0] = (Rectangle){GetScreenWidth() - 150, 10, 80, 80};
    roomCreationButtons[1] = (Rectangle){GetScreenWidth() - 150, 150, 80, 80};
    roomCreationButtons[2] = (Rectangle){GetScreenWidth() - 150, 290, 80, 80};

    return roomCreationButtons;
}


bool detectButtonMouseCollision(Rectangle* buttons, int* placeRoomState, int numberOfButtons)
{
    bool buttonClicked = false;

    for (int i = 0; i < numberOfButtons; i++) {
        if (CheckCollisionPointRec(GetMousePosition(), buttons[i])) {
            if (*placeRoomState == i) *placeRoomState = -1; // if player is clicking on THE SAME button, we toggle place room state. 
            else *placeRoomState = i; // OTHERWISE we switch placeroomstate to the value that corresponds with the new button was clicked

            buttonClicked = true;
            break;  // collision detected - stop iterating through buttons
        }
        if (i == numberOfButtons - 1) buttonClicked = false;  // iterated through all buttons and no collision detected
    }

    return buttonClicked;
}