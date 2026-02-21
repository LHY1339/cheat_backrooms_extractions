#pragma once
#include <unordered_map>
#include <string>

namespace SDK
{
    class AActor;
}

using fn_visual_handle = void(*)(SDK::AActor* actor, const int& index);

struct visual_handle_struct
{
    fn_visual_handle func;
    int index;
};

class visual_handle
{
public:
    static visual_handle* get();

    void init();
    void call(SDK::AActor* actor);

private:
    static void fn_player(SDK::AActor* actor, const int& index);
    static void fn_entity(SDK::AActor* actor, const int& index);
    static void fn_interact(SDK::AActor* actor, const int& index);
    static void fn_pickup(SDK::AActor* actor, const int& index);
    static void fn_end(SDK::AActor* actor, const int& index);
    static void fn_signal(SDK::AActor* actor, const int& index);
    static void fn_hide(SDK::AActor* actor, const int& index);
    static void fn_other(SDK::AActor* actor, const int& index);

public:
    std::unordered_map<std::string, visual_handle_struct> handle_map;
};
