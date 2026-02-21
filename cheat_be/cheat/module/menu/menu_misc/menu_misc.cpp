#include "menu_misc.h"

#include "cheat/cheat_save/cheat_save.h"
#include "module/menu/menu_lib/menu_lib.h"

menu_misc* menu_misc::get()
{
    static menu_misc inst;
    return &inst;
}

void menu_misc::main()
{
    left();
}

void menu_misc::left()
{
    menu_lib::pice(SDK::FVector2D(110, 10), SDK::FVector2D(200, menu_lib::menu_size.Y - 20));

    if (menu_lib::button_color_text(" ", SDK::FVector2D(120, 20), SDK::FVector2D(180, 30), L"保存配置"))
    {
        cheat_save::get()->save();
    }

    if (menu_lib::button_color_text(" ", SDK::FVector2D(120, 60), SDK::FVector2D(180, 30), L"加载配置"))
    {
        cheat_save::get()->load();
    }
}
