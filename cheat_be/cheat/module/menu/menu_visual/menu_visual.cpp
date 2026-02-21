#include "menu_visual.h"

#include <format>

#include "global/gvalue.h"
#include "module/menu/menu_lib/menu_lib.h"

menu_visual* menu_visual::get()
{
    static menu_visual inst;
    return &inst;
}

void menu_visual::main()
{
    menu_lib::menu_size.X = 1000.0f;

    esp();
    distance();
    flash();
}

void menu_visual::esp()
{
    menu_lib::pice(SDK::FVector2D(110, 10), SDK::FVector2D(480, menu_lib::menu_size.Y - 20));

#define BE_TEXT(_x_,_text_) \
menu_lib::text(SDK::FVector2D(_x_ - 5, 20), L#_text_);

    BE_TEXT(180, 启用)
    BE_TEXT(240, 方框)
    BE_TEXT(300, 名称)
    BE_TEXT(360, 距离)
    BE_TEXT(420, 连线)
    BE_TEXT(480, 范围)
    BE_TEXT(540, 导航)

#undef BE_TEXT

#define BE_TEXT(_y_,_text_) \
menu_lib::text(SDK::FVector2D(120, _y_), L#_text_);

    BE_TEXT(60, 玩家)
    BE_TEXT(100, 实体)
    BE_TEXT(140, 互动)
    BE_TEXT(180, 拾取)
    BE_TEXT(220, 结束)
    BE_TEXT(260, 信号)
    BE_TEXT(300, 躲藏)
    BE_TEXT(340, 其他)

#undef BE_TEXT

#define BE_CHECK(_y_,_type_) \
menu_lib::check_box(" ", SDK::FVector2D(180, _y_), SDK::FVector2D(20, 20), SDK::FVector2D(10, 10), &gvalue::esp_##_type_.enable); \
menu_lib::check_box(" ", SDK::FVector2D(240, _y_), SDK::FVector2D(20, 20), SDK::FVector2D(10, 10), &gvalue::esp_##_type_.box); \
menu_lib::check_box(" ", SDK::FVector2D(300, _y_), SDK::FVector2D(20, 20), SDK::FVector2D(10, 10), &gvalue::esp_##_type_.name); \
menu_lib::check_box(" ", SDK::FVector2D(360, _y_), SDK::FVector2D(20, 20), SDK::FVector2D(10, 10), &gvalue::esp_##_type_.distance); \
menu_lib::check_box(" ", SDK::FVector2D(420, _y_), SDK::FVector2D(20, 20), SDK::FVector2D(10, 10), &gvalue::esp_##_type_.line); \
menu_lib::check_box(" ", SDK::FVector2D(480, _y_), SDK::FVector2D(20, 20), SDK::FVector2D(10, 10), &gvalue::esp_##_type_.extent); \
menu_lib::check_box(" ", SDK::FVector2D(540, _y_), SDK::FVector2D(20, 20), SDK::FVector2D(10, 10), &gvalue::esp_##_type_.nav);

    BE_CHECK(60, player)
    BE_CHECK(100, entity)
    BE_CHECK(140, interact)
    BE_CHECK(180, pickup)
    BE_CHECK(220, end)
    BE_CHECK(260, signal)
    BE_CHECK(300, hide)
    BE_CHECK(340, other)

#undef BE_CHECK
}

void menu_visual::distance()
{
    const float pos_x = 600;
    const float size_x = 180;

    menu_lib::pice(SDK::FVector2D(pos_x, 10), SDK::FVector2D(size_x, menu_lib::menu_size.Y - 20));

    {
        const std::wstring wstr = L"透视距离：" + std::to_wstring((int)gvalue::esp_distance) + L"米";
        menu_lib::text(SDK::FVector2D(pos_x + 10, 20), wstr.c_str());
        menu_lib::drag_bar("visual_distance", SDK::FVector2D(pos_x + 10, 50), SDK::FVector2D(size_x - 20, 20), SDK::FVector2D(10, 20), &gvalue::esp_distance, 0.0f, 1000.0f);
    }

    {
        const std::wstring wstr = L"导航距离：" + std::to_wstring((int)gvalue::nav_distance) + L"米";
        menu_lib::text(SDK::FVector2D(pos_x + 10, 80), wstr.c_str());
        menu_lib::drag_bar("nav_distance", SDK::FVector2D(pos_x + 10, 110), SDK::FVector2D(size_x - 20, 20), SDK::FVector2D(10, 20), &gvalue::nav_distance, 0.0f, 1000.0f);
    }

    {
        const std::wstring wstr = L"导航刷新时间：" + std::format(L"{:.1f}", gvalue::nav_flush_time) + L"秒";
        menu_lib::text(SDK::FVector2D(pos_x + 10, 140), wstr.c_str());
        menu_lib::drag_bar("nav_flush_time", SDK::FVector2D(pos_x + 10, 170), SDK::FVector2D(size_x - 20, 20), SDK::FVector2D(10, 20), &gvalue::nav_flush_time, 0.0f, 2.0f);
    }

    {
        const std::wstring wstr = L"视野范围：" + std::to_wstring((int)gvalue::fov);
        menu_lib::text(SDK::FVector2D(pos_x + 10, 200), wstr.c_str());
        menu_lib::drag_bar("fov", SDK::FVector2D(pos_x + 10, 230), SDK::FVector2D(size_x - 20, 20), SDK::FVector2D(10, 20), &gvalue::fov, 0.0f, 180.0f);
    }
}

void menu_visual::flash()
{
    const float pos_x = 790;
    const float size_x = 200;

    menu_lib::pice(SDK::FVector2D(pos_x, 10), SDK::FVector2D(size_x, menu_lib::menu_size.Y - 20));

    {
        const std::wstring wstr = L"手电亮度：" + std::to_wstring((int)gvalue::flash_lit);
        menu_lib::text(SDK::FVector2D(pos_x + 10, 20), wstr.c_str());
        menu_lib::drag_bar("flash_lit", SDK::FVector2D(pos_x + 10, 50), SDK::FVector2D(size_x - 20, 20), SDK::FVector2D(10, 20), &gvalue::flash_lit, 0.0f, 500.0f);
    }

    {
        const std::wstring wstr = L"手电衰减距离：" + std::to_wstring((int)gvalue::flash_att);
        menu_lib::text(SDK::FVector2D(pos_x + 10, 80), wstr.c_str());
        menu_lib::drag_bar("flash_att", SDK::FVector2D(pos_x + 10, 110), SDK::FVector2D(size_x - 20, 20), SDK::FVector2D(10, 20), &gvalue::flash_att, 0.0f, 16000.0f);
    }

    {
        const std::wstring wstr = L"手电内半径：" + std::to_wstring((int)gvalue::flash_in_angle);
        menu_lib::text(SDK::FVector2D(pos_x + 10, 140), wstr.c_str());
        menu_lib::drag_bar("flash_in_angle", SDK::FVector2D(pos_x + 10, 170), SDK::FVector2D(size_x - 20, 20), SDK::FVector2D(10, 20), &gvalue::flash_in_angle, 0.0f, 90.0f);
    }

    {
        const std::wstring wstr = L"手电外半径：" + std::to_wstring((int)gvalue::flash_out_angle);
        menu_lib::text(SDK::FVector2D(pos_x + 10, 200), wstr.c_str());
        menu_lib::drag_bar("flash_out_angle", SDK::FVector2D(pos_x + 10, 230), SDK::FVector2D(size_x - 20, 20), SDK::FVector2D(10, 20), &gvalue::flash_out_angle, 0.0f, 90.0f);
    }
}
