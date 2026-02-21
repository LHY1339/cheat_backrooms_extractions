#pragma once
#include <Windows.h>

namespace SDK
{
    class UFunction;
    class UObject;
    class UCanvas;
}

using fn_post_render = void(__thiscall*)(void*, void*);
using fn_process_event = void(__thiscall*)(void*, void*, void*);
using fn_wnd_proc = WNDPROC;

class cheat_hook
{
public:
    static cheat_hook* get();
    void init();
    void exit();

private:
    void pre_init();
    void post_render();
    void wnd_proc();
    void process_event();
    void game_func();

    static void hk_post_render(void* thisptr, SDK::UCanvas* canvas);
    static LRESULT CALLBACK hk_wnd_proc(HWND hwnd, UINT u_msg, WPARAM w_param, LPARAM l_param);
    static void __thiscall hk_process_event(SDK::UObject* obj, SDK::UFunction* func, void* param);

private:
    void** vtb = nullptr;
    inline static fn_post_render def_post_render = nullptr;
    inline static fn_wnd_proc def_wnd_proc = nullptr;
    inline static fn_process_event def_process_event = nullptr;
};
