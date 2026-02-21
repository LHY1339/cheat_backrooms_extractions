#pragma once
#include <string>

#include "third_party/sdk/SDK/Engine_classes.hpp"

enum class menu_page
{
    p_visual,
    p_player,
    p_misc,
};

class menu_lib
{
public:
    static void set_font(const int& size);
    static SDK::FVector2D attach(const float& ref_x, const float& ref_y);
    static bool button_color(const std::string& name, const SDK::FVector2D& pos, const SDK::FVector2D& size, bool is_attach = true);
    static bool button_text(const std::string& name, const SDK::FVector2D& pos, const SDK::FVector2D& size, const SDK::FString& str, bool is_attach = true);
    static bool button_color_text(const std::string& name, const SDK::FVector2D& pos, const SDK::FVector2D& size, const SDK::FString& str, bool is_attach = true);
    static void check_box(const std::string& name, const SDK::FVector2D& pos, const SDK::FVector2D& size, const SDK::FVector2D& check_size, bool* ptr, bool is_attach = true);
    static void drag_bar(const std::string& name, const SDK::FVector2D& pos, const SDK::FVector2D& size, const SDK::FVector2D& bar_size, float* ptr, const float& min, const float& max, bool is_attach = true);
    static void text(const SDK::FVector2D& pos, const SDK::FString& str, const bool& mid_x = false, const bool& mid_y = false, bool is_attach = true);
    static void pice(const SDK::FVector2D& pos, const SDK::FVector2D& size);

public:
    inline static SDK::FVector2D menu_pos = SDK::FVector2D(100.0f, 100.0f);
    inline static SDK::FVector2D menu_size = SDK::FVector2D(600.0f, 400.0f);
    inline static SDK::FVector2D drag_pos = SDK::FVector2D(0.0f, 0.0f);
    inline static bool is_drag = false;

    inline static menu_page page = menu_page::p_visual;

    inline static const SDK::FLinearColor normal_col = SDK::FLinearColor(0.05f, 0.00f, 0.10f, 1.0f);
    inline static const SDK::FLinearColor hover_col = SDK::FLinearColor(0.12f, 0.02f, 0.25f, 1.0f);
    inline static const SDK::FLinearColor press_col = SDK::FLinearColor(0.25f, 0.00f, 0.40f, 1.0f);
    inline static const SDK::FLinearColor check_col = SDK::FLinearColor(0.00f, 0.70f, 0.90f, 1.0f);
    inline static const SDK::FLinearColor bar_col = SDK::FLinearColor(0.00f, 0.55f, 0.85f, 1.0f);
    inline static const SDK::FLinearColor text_col = SDK::FLinearColor(0.90f, 0.80f, 1.00f, 1.0f);
    inline static const SDK::FLinearColor back_col = SDK::FLinearColor(0.01f, 0.00f, 0.02f, 1.0f);
    inline static const SDK::FLinearColor outline_col = SDK::FLinearColor(0.40f, 0.00f, 0.80f, 1.0f);
    inline static const SDK::FLinearColor pice_col = SDK::FLinearColor(0.02f, 0.00f, 0.04f, 1.0f);
    inline static const SDK::FLinearColor cursor_col = SDK::FLinearColor(0.00f, 0.90f, 0.80f, 1.0f);
};
