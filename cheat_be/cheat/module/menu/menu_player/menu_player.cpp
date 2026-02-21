#include "menu_player.h"

#include "global/gvalue.h"
#include "module/menu/menu_lib/menu_lib.h"
#include "module/player/player.h"

menu_player* menu_player::get()
{
    static menu_player inst;
    return &inst;
}

void menu_player::main()
{
    left();
    right();
}

void menu_player::left()
{
    menu_lib::pice(SDK::FVector2D(110, 10), SDK::FVector2D(180.0f, menu_lib::menu_size.Y - 20));

    menu_lib::check_box(" ", SDK::FVector2D(120, 20), SDK::FVector2D(20, 20), SDK::FVector2D(10, 10), &gvalue::inf_energy);
    menu_lib::text(SDK::FVector2D(150, 20), L"无限体力");

    menu_lib::check_box(" ", SDK::FVector2D(120, 50), SDK::FVector2D(20, 20), SDK::FVector2D(10, 10), &gvalue::inf_sanity);
    menu_lib::text(SDK::FVector2D(150, 50), L"无限San值");
}

void menu_player::right()
{
    {
        menu_lib::pice(SDK::FVector2D(300, 10), SDK::FVector2D(290.0f, 80));
        
        static float money = 5000.0f;
        menu_lib::drag_bar("money", SDK::FVector2D(310, 20), SDK::FVector2D(200, 20), SDK::FVector2D(10, 20), &money, 0.0f, 9999);

        const std::wstring wstr = std::to_wstring((int)money) + L" $";
        menu_lib::text(SDK::FVector2D(520, 20), wstr.c_str());

        if (menu_lib::button_color_text(" ", SDK::FVector2D(310, 50), SDK::FVector2D(130, 30), L"设置金钱"))
        {
            player::get()->set_money(money);
        }

        if (menu_lib::button_color_text(" ", SDK::FVector2D(450, 50), SDK::FVector2D(130, 30), L"添加金钱"))
        {
            player::get()->add_money(money);
        }
    }

    {
        menu_lib::pice(SDK::FVector2D(300, 100), SDK::FVector2D(290.0f, 80));
        
        static float xp = 1000.0f;
        menu_lib::drag_bar("xp", SDK::FVector2D(310, 110), SDK::FVector2D(200, 20), SDK::FVector2D(10, 20), &xp, 0.0f, 6000);

        const std::wstring wstr = std::to_wstring((int)xp) + L" XP";
        menu_lib::text(SDK::FVector2D(520, 110), wstr.c_str());

        if (menu_lib::button_color_text(" ", SDK::FVector2D(310, 140), SDK::FVector2D(130, 30), L"设置经验值"))
        {
            player::get()->set_xp(xp);
        }

        if (menu_lib::button_color_text(" ", SDK::FVector2D(450, 140), SDK::FVector2D(130, 30), L"添加经验值"))
        {
            player::get()->add_xp(xp);
        }
    }

    {
        menu_lib::pice(SDK::FVector2D(300, 190), SDK::FVector2D(290.0f, 80));
        
        static float token = 100;
        menu_lib::drag_bar("token", SDK::FVector2D(310, 200), SDK::FVector2D(200, 20), SDK::FVector2D(10, 20), &token, 0.0f, 999);

        const std::wstring wstr = std::to_wstring((int)token) + L" 点";
        menu_lib::text(SDK::FVector2D(520, 200), wstr.c_str());

        if (menu_lib::button_color_text(" ", SDK::FVector2D(310, 230), SDK::FVector2D(130, 30), L"设置MEG信誉"))
        {
            player::get()->set_token(token);
        }

        if (menu_lib::button_color_text(" ", SDK::FVector2D(450, 230), SDK::FVector2D(130, 30), L"添加MEG信誉"))
        {
            player::get()->add_token(token);
        }
    }
}
