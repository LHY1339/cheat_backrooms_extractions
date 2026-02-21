#include "cheat.h"

#include <cinttypes>

#include "cheat_console/cheat_console.h"
#include "cheat_hook/cheat_hook.h"
#include "cheat_save/cheat_save.h"
#include "global/gvalue.h"
#include "library/gui/gui.h"
#include "module/menu/menu.h"
#include "module/navigation/navigation.h"
#include "module/player/player.h"
#include "module/visual/visual.h"

cheat* cheat::get()
{
    static cheat inst;
    return &inst;
}

void cheat::main()
{
    init();
    exit();
}

void cheat::post_render_call()
{
    __try
    {
        gui::main();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        printf("gui::main() error code : %d\n", GetExceptionCode());
    }
    

    __try
    {
        navigation::get()->main();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        printf("navigation::get()->main() error code : %d\n", GetExceptionCode());
    }

    __try
    {
        visual::get()->main();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        printf("visual::get()->main() error code : %d\n", GetExceptionCode());
    }

    __try
    {
        player::get()->main();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        printf("player::get()->main() error code : %d\n", GetExceptionCode());
    }
    
    __try
    {
        menu::get()->main();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        printf("menu::get()->main() error code : %d\n", GetExceptionCode());
    }
}

bool cheat::process_event_call(SDK::UObject* obj, SDK::UFunction* func, void* param)
{
    const bool player_valid = player::get()->process_event_call(obj, func, param);
    return player_valid;
}

void cheat::init()
{
    cheat_save::get()->init();
    cheat_save::get()->load();
    
    menu::get()->init();
    visual::get()->init();
    player::get()->init();

    cheat_console::get()->init();
    cheat_hook::get()->init();
}

void cheat::exit()
{
    while (!gvalue::is_clean)
    {
        Sleep(10);
    }
    FreeLibraryAndExitThread(gvalue::dll_inst, 0);
}
