#include "Color.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

void Col(int c)
{
    HANDLE hConsole;
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, c);
}