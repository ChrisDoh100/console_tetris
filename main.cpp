#include "game.h"
#include "Cursor.h"


int main() {
    //hides cursor
    toggleCursorVisibility(false);
    //runs game
    rungame();
    //shows cursor again after game ends.
    toggleCursorVisibility(true);    
}
