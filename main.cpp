#include "game.h"
#include "intro.h"


int main() {
    
    bool runornorun=intro();
    if(runornorun){
        rungame();
    }
    return 0;
}
