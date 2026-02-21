#pragma once

namespace SDK
{
    class UFunction;
    class UObject;
    class ABP_MasterCharacter_C;
}

class player
{
public:
    static player* get();

    void init();
    void main();
    bool process_event_call(SDK::UObject* obj, SDK::UFunction* func, void* param);

    void add_money(double amount);
    void set_money(double amount);
    void add_token(double amount);
    void set_token(double amount);
    void add_xp(double amount);
    void set_xp(double amount);

    void set_fov(const float& new_fov);
    void set_flash_light(const float& in_angle, const float& out_angle, const float& lit,const float& att);

private:
    bool get_player();
    void set_inf_energy();
    void set_inf_sanity();

private:
    SDK::ABP_MasterCharacter_C* player_charcter = nullptr;
};
