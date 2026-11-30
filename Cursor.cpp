#include <Windows.h>
#include <consoleapi2.h>
#include <processenv.h>
#include <winbase.h>


void setWinCursor(short x,short y){
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), {x,y});
}