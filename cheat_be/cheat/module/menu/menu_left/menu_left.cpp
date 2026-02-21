#include "menu_left.h"

#include "library/render/render.h"
#include "module/menu/menu_lib/menu_lib.h"
#include "global/gvalue.h"

menu_left* menu_left::get()
{
    static menu_left inst;
    return &inst;
}

void menu_left::main()
{
    menu_lib::pice(SDK::FVector2D(0, 0), SDK::FVector2D(100, menu_lib::menu_size.Y));
    
    const float target_y = 10 + (int)menu_lib::page * 40;
    current_y = current_y + (target_y - current_y) * 15 * gvalue::delta_time;
    render::fill_box(menu_lib::attach(10, current_y), SDK::FVector2D(80, 30), menu_lib::normal_col);

#define BUTTON(_page_,_name_,_ypos_) \
if (menu_lib::button_text(#_page_, SDK::FVector2D(10, _ypos_), SDK::FVector2D(80, 30), L#_name_)) \
{ \
menu_lib::page = menu_page::_page_; \
}

    BUTTON(p_visual, 视觉, 10);
    BUTTON(p_player, 玩家, 50);
    BUTTON(p_misc, 杂项, 90);

#undef BUTTON

    if (menu_lib::button_text("", SDK::FVector2D(10, menu_lib::menu_size.Y - 40), SDK::FVector2D(80, 30), L"LHY1339 "))
    {
        system("start https://afdian.com/a/lhy1339");
    }
}
