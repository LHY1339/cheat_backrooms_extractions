#include "menu.h"

#include "global/gvalue.h"
#include "library/gui/gui.h"
#include "library/render/render.h"
#include "menu_left/menu_left.h"
#include "menu_lib/menu_lib.h"
#include "menu_misc/menu_misc.h"
#include "menu_player/menu_player.h"
#include "menu_visual/menu_visual.h"

#include "third_party/sdk/UnrealContainers.hpp"

menu* menu::get()
{
    static menu inst;
    return &inst;
}

void menu::init()
{
}

void menu::main()
{
    if (gvalue::menu_open)
    {
        pre_base();
        base();
        cursor();
    }
    lable();
}

void menu::lable()
{
    menu_lib::set_font(12.0f);
    menu_lib::text(
        SDK::FVector2D(10.0f, 10.0f),
        L"按下 Ins 或 F1 显示/隐藏菜单\n按下 Del 退出修改器",
        false,
        false,
        false
    );
}

void menu::pre_base()
{
    gui::drag(
        menu_lib::menu_pos,
        menu_lib::menu_size,
        menu_lib::drag_pos,
        menu_lib::is_drag
    );
}

void menu::base()
{
    auto lam_back = [&]()-> void
    {
        render::fill_box(
            SDK::FVector2D(menu_lib::menu_pos.X - 2, menu_lib::menu_pos.Y - 2),
            SDK::FVector2D(menu_lib::menu_size.X + 4, menu_lib::menu_size.Y + 4),
            menu_lib::outline_col
        );

        render::fill_box(
            SDK::FVector2D(menu_lib::menu_pos.X, menu_lib::menu_pos.Y),
            SDK::FVector2D(menu_lib::menu_size.X, menu_lib::menu_size.Y),
            menu_lib::back_col
        );
    };

    auto lam_down = [&]()-> void
    {
        render::fill_box(
            SDK::FVector2D(menu_lib::menu_pos.X - 2, menu_lib::menu_pos.Y + menu_lib::menu_size.Y + 8),
            SDK::FVector2D(menu_lib::menu_size.X + 4, 39),
            SDK::FLinearColor(0.4f, 0.1f, 0.0f, 1.0f)
        );
        render::fill_box(
            SDK::FVector2D(menu_lib::menu_pos.X, menu_lib::menu_pos.Y + menu_lib::menu_size.Y + 10),
            SDK::FVector2D(menu_lib::menu_size.X, 35),
            SDK::FLinearColor(0.1f, 0.06f, 0.0f, 1.0f)
        );

        menu_lib::text(SDK::FVector2D(10, menu_lib::menu_size.Y + 18), L"本修改器永久免费开源，问题反馈QQ群：1071845133");
    };

    lam_back();
    lam_down();

    menu_lib::set_font(12);
    menu_lib::menu_size = SDK::FVector2D(600.0f, 400.0f);


    switch (menu_lib::page)
    {
    case menu_page::p_visual:
        menu_visual::get()->main();
        break;
    case menu_page::p_player:
        menu_player::get()->main();
        break;
    case menu_page::p_misc:
        menu_misc::get()->main();
        break;
    }
    menu_left::get()->main();
}

void menu::cursor()
{
    render::fill_box(
        SDK::FVector2D(gvalue::mouse.x - 2, gvalue::mouse.y - 2),
        SDK::FVector2D(4, 4),
        menu_lib::cursor_col
    );
}
