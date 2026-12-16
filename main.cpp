#include "game.h"
#include "display.h"
#include "checks.h"


int main() {
    //hides cursor
    toggleCursorVisibility(false);
    //runs game
    do{
        rungame();
    }while(checkplayer());
    //On game finished clear the screen.
    system("cls");
    //shows cursor again after game ends.
    toggleCursorVisibility(true);    
}
