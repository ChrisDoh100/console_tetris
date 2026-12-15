#include <Windows.h>

//going to be used to improve user ui.
void setWinCursor(short x,short y){
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), {x,y});
}

void toggleCursorVisibility(bool state){
    CONSOLE_CURSOR_INFO cursor;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor);
    cursor.bVisible=state;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE),&cursor);
}