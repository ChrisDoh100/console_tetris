#include <Windows.h>
#include <consoleapi2.h>
#include <processenv.h>
#include <winbase.h>

//going to be used to improve user ui.
void setWinCursor(short x,short y){
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), {x,y});
}