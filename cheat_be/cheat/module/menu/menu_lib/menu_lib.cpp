#include "menu_lib.h"

#include "global/gvalue.h"
#include "library/gui/gui.h"
#include "library/render/render.h"

#include "third_party/sdk/SDK/Engine_classes.hpp"

void menu_lib::set_font(const int& size)
{
    gvalue::engine->TinyFont->LegacyFontSize = size;
}

SDK::FVector2D menu_lib::attach(const float& ref_x, const float& ref_y)
{
    return SDK::FVector2D(menu_pos.X + ref_x, menu_pos.Y + ref_y);
}

bool menu_lib::button_color(const std::string& name, const SDK::FVector2D& pos, const SDK::FVector2D& size, bool is_attach)
{
    return gui::button_color(
        name,
        is_attach ? attach(pos.X, pos.Y) : pos,
        SDK::FVector2D(size.X, size.Y),
        normal_col,
        hover_col,
        press_col
    );
}

bool menu_lib::button_text(const std::string& name, const SDK::FVector2D& pos, const SDK::FVector2D& size, const SDK::FString& str, bool is_attach)
{
    return gui::button_text(
        name,
        is_attach ? attach(pos.X, pos.Y) : pos,
        SDK::FVector2D(size.X, size.Y),
        str,
        gvalue::engine->TinyFont,
        text_col,
        text_col,
        text_col
    );
}

bool menu_lib::button_color_text(const std::string& name, const SDK::FVector2D& pos, const SDK::FVector2D& size, const SDK::FString& str, bool is_attach)
{
    return gui::button_color_text(
        name,
        is_attach ? attach(pos.X, pos.Y) : pos,
        SDK::FVector2D(size.X, size.Y),
        str,
        gvalue::engine->TinyFont,
        text_col,
        normal_col,
        hover_col,
        press_col
    );
}

void menu_lib::check_box(const std::string& name, const SDK::FVector2D& pos, const SDK::FVector2D& size, const SDK::FVector2D& check_size, bool* ptr, bool is_attach)
{
    gui::check_box(
        name,
        is_attach ? attach(pos.X, pos.Y) : pos,
        SDK::FVector2D(size.X, size.Y),
        SDK::FVector2D(check_size.X, check_size.Y),
        check_col,
        normal_col,
        hover_col,
        press_col,
        ptr
    );
}

void menu_lib::drag_bar(const std::string& name, const SDK::FVector2D& pos, const SDK::FVector2D& size, const SDK::FVector2D& bar_size, float* ptr, const float& min, const float& max, bool is_attach)
{
    gui::drag_bar(
        name,
        is_attach ? attach(pos.X, pos.Y) : pos,
        SDK::FVector2D(size.X, size.Y),
        SDK::FVector2D(bar_size.X, bar_size.Y),
        bar_col,
        normal_col,
        hover_col,
        press_col,
        ptr,
        min,
        max
    );
}

void menu_lib::text(const SDK::FVector2D& pos, const SDK::FString& str, const bool& mid_x, const bool& mid_y, bool is_attach)
{
    render::draw_text(
        gvalue::engine->TinyFont,
        str,
        is_attach ? attach(pos.X, pos.Y) : pos,
        SDK::FVector2D(1.0f, 1.0f),
        text_col,
        1.0f,
        SDK::FLinearColor(0.0f, 0.0f, 0.0f, 0.0f),
        SDK::FVector2D(0.0f, 0.0f),
        mid_x,
        mid_y,
        false,
        SDK::FLinearColor(0.0f, 0.0f, 0.0f, 0.0f)
    );
}

void menu_lib::pice(const SDK::FVector2D& pos, const SDK::FVector2D& size)
{
    render::fill_box(
        attach(pos.X, pos.Y),
        size,
        pice_col
    );
}
