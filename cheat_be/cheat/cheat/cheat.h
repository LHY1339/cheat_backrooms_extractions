#pragma once

#include <Windows.h>

namespace SDK
{
    class UObject;
    class UFunction;
}

class cheat
{
public:
    static cheat* get();

    void main();
    void post_render_call();
    bool process_event_call(SDK::UObject* obj, SDK::UFunction* func, void* param);

private:
    void init();
    void exit();
};
