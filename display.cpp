#include <Windows.h>
#include <utility>

std::pair<int,int> getScreenSize(){
    CONSOLE_SCREEN_BUFFER_INFO screensize;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &screensize);

    int columns {screensize.srWindow.Right-screensize.srWindow.Left+1};
    int rows {screensize.srWindow.Bottom-screensize.srWindow.Top+1};

    std::pair<int,int> currentScreenSize{std::make_pair(columns, rows)};
    static std::pair<int,int> lastscreensize{currentScreenSize};

    if(lastscreensize!=currentScreenSize){
        system("cls");
        lastscreensize=currentScreenSize;
    }
    return std::make_pair(columns, rows);
};

void setWinCursor(short x,short y){
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), {x,y});
}

void toggleCursorVisibility(bool state){
    CONSOLE_CURSOR_INFO cursor;
    
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor);

    cursor.bVisible=state;

    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE),&cursor);
}