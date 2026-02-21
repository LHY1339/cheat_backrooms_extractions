#include "cheat_console.h"
#include "global/gdefine.h"

#include <Windows.h>
#include <iostream>

cheat_console* cheat_console::get()
{
    static cheat_console inst;
    return &inst;
}

void cheat_console::init()
{
#ifdef CHEAT_DEBUG
    AllocConsole();
    FILE* f = freopen("CONOUT$", "w+", stdout);
#endif
}

void cheat_console::exit()
{
    FreeConsole();
}
