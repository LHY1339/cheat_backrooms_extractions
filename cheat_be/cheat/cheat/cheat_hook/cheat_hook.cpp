#include "cheat_hook.h"

#include <cinttypes>

#include "cheat/cheat.h"
#include "global/gconst.h"
#include "global/gvalue.h"
#include "library/kismet/kismet.h"
#include "third_party/minhook/include/MinHook.h"

#include "third_party/sdk/SDK/Engine_classes.hpp"
#include "third_party/sdk/SDK/AC_Vitals_classes.hpp"

uintptr_t target_addr;

cheat_hook* cheat_hook::get()
{
    static cheat_hook inst;
    return &inst;
}

void cheat_hook::init()
{
    pre_init();
    post_render();
    wnd_proc();
    process_event();
    game_func();
}

void cheat_hook::exit()
{
    MH_DisableHook((LPVOID)target_addr);
    MH_RemoveHook((LPVOID)target_addr);
    SetWindowLongPtrA(FindWindow(L"UnrealWindow", nullptr), GWLP_WNDPROC, (LONG_PTR)def_wnd_proc);
    vtb[gconst::post_render_index] = def_post_render;
    gvalue::is_clean = true;
}

void cheat_hook::pre_init()
{
    do
    {
        Sleep(100);
        gvalue::world = SDK::UWorld::GetWorld();
    }
    while (!gvalue::world);
    MH_Initialize();
}

void cheat_hook::post_render()
{
    vtb = *(void***)gvalue::world->OwningGameInstance->LocalPlayers[0]->ViewportClient;
    DWORD protect = 0;
    VirtualProtect(&vtb[gconst::post_render_index], 8, PAGE_EXECUTE_READWRITE, &protect);

    def_post_render = (fn_post_render)(vtb[gconst::post_render_index]);
    vtb[gconst::post_render_index] = &hk_post_render;
}

void cheat_hook::wnd_proc()
{
    def_wnd_proc = (WNDPROC)SetWindowLongPtrA(kismet::get_window(), GWLP_WNDPROC, (LONG_PTR)hk_wnd_proc);
}

void cheat_hook::process_event()
{
    SDK::UFunction* func = SDK::UAC_Vitals_C::StaticClass()->GetFunction("AC_Vitals_C", "SetEnergy");
    target_addr = (uintptr_t)func->ExecFunction;
    std::cout << "process_event : 0x" << std::hex << target_addr - (uintptr_t)GetModuleHandle(nullptr) << std::endl;

    MH_CreateHook((LPVOID)target_addr, &hk_process_event, reinterpret_cast<LPVOID*>(&def_process_event));
    MH_EnableHook((LPVOID)target_addr);
}

void cheat_hook::game_func()
{
}

void cheat_hook::hk_post_render(void* thisptr, SDK::UCanvas* canvas)
{
    __try
    {
        def_post_render(thisptr, canvas);

        gvalue::world = SDK::UWorld::GetWorld();
        gvalue::controller = SDK::UGameplayStatics::GetPlayerController(gvalue::world, 0);
        gvalue::canvas = canvas;
        gvalue::engine = SDK::UEngine::GetEngine();
        gvalue::delta_time = SDK::UGameplayStatics::GetWorldDeltaSeconds(gvalue::world);

        cheat::get()->post_render_call();

        if (gvalue::is_exit)
        {
            get()->exit();
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        printf("hk_post_render error code : %d\n", GetExceptionCode());
    }
}

LRESULT cheat_hook::hk_wnd_proc(HWND hwnd, UINT u_msg, WPARAM w_param, LPARAM l_param)
{
    switch (u_msg)
    {
    case WM_KEYDOWN:
        {
            if (w_param == VK_INSERT || w_param == VK_F1)
            {
                gvalue::menu_open = !gvalue::menu_open;
                break;
            }
            if (w_param == VK_F3)
            {
                gvalue::debug_mode = !gvalue::debug_mode;
                break;
            }
            if (w_param == VK_DELETE)
            {
                gvalue::is_exit = true;
                break;
            }
            break;
        }
    case WM_MOUSEMOVE:
        {
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(hwnd, &pt);
            gvalue::mouse.x = pt.x;
            gvalue::mouse.y = pt.y;
            break;
        }
    case WM_LBUTTONDBLCLK:
    case WM_LBUTTONDOWN:
        {
            gvalue::mouse.left = true;
            break;
        }
    case WM_LBUTTONUP:
        {
            gvalue::mouse.left = false;
            break;
        }
    }

    if (gvalue::menu_open)
    {
        switch (u_msg)
        {
        case WM_INPUT:
        case WM_MOUSEMOVE:
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_LBUTTONDBLCLK:
        case WM_RBUTTONDOWN:
        case WM_RBUTTONUP:
        case WM_RBUTTONDBLCLK:
        case WM_MOUSEWHEEL:
            return TRUE;
        }
    }
    return CallWindowProcA(def_wnd_proc, hwnd, u_msg, w_param, l_param);
}

void cheat_hook::hk_process_event(SDK::UObject* obj, SDK::UFunction* func, void* param)
{
    if ( cheat::get()->process_event_call(obj, func, param))
    {
        def_process_event(obj, func, param);
    }
}
