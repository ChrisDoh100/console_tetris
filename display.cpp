#include <Windows.h>
#include <utility>

std::pair<int,int> getScreenSize(){
    //Get screen Info.
    CONSOLE_SCREEN_BUFFER_INFO screensize;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &screensize);

    //Get current size of screen in int.
    int columns {screensize.srWindow.Right-screensize.srWindow.Left+1};
    int rows {screensize.srWindow.Bottom-screensize.srWindow.Top+1};

    std::pair<int,int> currentScreenSize{std::make_pair(columns, rows)};
    //maintain size of current screen after function finishes.
    static std::pair<int,int> lastscreensize{currentScreenSize};
    //if current screen is different to last, clear the screen to prevent old data being left on screen.
    if(lastscreensize!=currentScreenSize){
        system("cls");
        lastscreensize=currentScreenSize;
    }
    return std::make_pair(columns, rows);
};

void setWinCursor(short x,short y){
    //Sets windows cursor position.
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), {x,y});
}

void toggleCursorVisibility(bool state){
    CONSOLE_CURSOR_INFO cursor;
    
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor);

    cursor.bVisible=state;

    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE),&cursor);
}