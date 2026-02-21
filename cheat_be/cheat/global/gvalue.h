#pragma once
#include <Windows.h>

namespace SDK
{
    class UWorld;
    class APlayerController;
    class UCanvas;
    class UEngine;
}

struct s_mouse
{
    int x = 0;
    int y = 0;
    bool left = false;
};

struct s_esp
{
    bool enable = true;
    bool box = true;
    bool name = true;
    bool distance = true;
    bool status = true;
    bool line = false;
    bool extent = false;
    bool nav = false;
};

namespace gvalue
{
    inline HINSTANCE dll_inst;

    inline SDK::UWorld* world;
    inline SDK::APlayerController* controller;
    inline SDK::UCanvas* canvas;
    inline SDK::UEngine* engine;
    inline float delta_time = 0.0f;

    inline bool menu_open = true;
    inline bool is_exit = false;
    inline bool is_clean = false;
    inline bool debug_mode = false;
    inline s_mouse mouse = {};

    inline s_esp esp_player = {};
    inline s_esp esp_entity = {};
    inline s_esp esp_interact = {};
    inline s_esp esp_pickup = {};
    inline s_esp esp_end = {};
    inline s_esp esp_signal = {};
    inline s_esp esp_hide = {};
    inline s_esp esp_other = {};
    inline float esp_distance = 100;
    inline float nav_distance = 100;
    inline float nav_flush_time = 1.0f;
    inline float fov = 120.0f;
    inline float flash_in_angle = 30.0f;
    inline float flash_out_angle = 45.0f;
    inline float flash_lit = 3.0f;
    inline float flash_att = 1000.0f;

    inline bool inf_energy = true;
    inline bool inf_sanity = true;
}
