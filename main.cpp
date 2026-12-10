#include "game.h"
#include "intro.h"


int main() {
    
    bool runornorun=intro();
    while(runornorun){
        rungame();
        runornorun=intro();
    }
    return 0;
}
