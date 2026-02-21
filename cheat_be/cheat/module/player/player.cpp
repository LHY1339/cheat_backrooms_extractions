#include "player.h"

#include <cinttypes>
#include <third_party/sdk/SDK/BP_MasterCharacter_classes.hpp>
#include <third_party/sdk/SDK/Engine_classes.hpp>
#include "third_party/sdk/SDK/AC_Vitals_classes.hpp"
#include "third_party/sdk/SDK/GS_Game_classes.hpp"
#include "third_party/sdk/SDK/Save_GameInfo_classes.hpp"
#include "third_party/sdk/SDK/GI_Game_classes.hpp"

#include "global/gvalue.h"

player* player::get()
{
    static player inst;
    return &inst;
}

void player::init()
{
}

void player::main()
{
    if (!get_player())
    {
        return;
    }
    set_inf_energy();
    set_inf_sanity();
}

bool player::process_event_call(SDK::UObject* obj, SDK::UFunction* func, void* param)
{
    if (obj->GetName() == "AC_Vitals")
    {
        if (gvalue::inf_energy)
        {
            if ((uintptr_t)func == 0xf7f690)
            {
                return false;
            }
        }
        if (gvalue::inf_sanity)
        {
            if ((uintptr_t)func == 0xf7e4b0)
            {
                return false;
            }
        }
        //printf("%s : 0x%" PRIxPTR "\n", obj->Class->GetName().c_str(), (uintptr_t)func);
    }

    return true;
}

void player::add_money(double amount)
{
    SDK::UGI_Game_C* gi = static_cast<SDK::UGI_Game_C*>(gvalue::world->OwningGameInstance);
    if (gi)
    {
        gi->GameInfo->Money += (int)amount;
    }
}

void player::set_money(double amount)
{
    SDK::UGI_Game_C* gi = static_cast<SDK::UGI_Game_C*>(gvalue::world->OwningGameInstance);
    if (gi)
    {
        gi->GameInfo->Money = (int)amount;
    }
}

void player::add_token(double amount)
{
    SDK::UGI_Game_C* gi = static_cast<SDK::UGI_Game_C*>(gvalue::world->OwningGameInstance);
    if (gi)
    {
        gi->GameInfo->Tokens += (int)amount;
    }
}

void player::set_token(double amount)
{
    SDK::UGI_Game_C* gi = static_cast<SDK::UGI_Game_C*>(gvalue::world->OwningGameInstance);
    if (gi)
    {
        gi->GameInfo->Tokens = (int)amount;
    }
}

void player::add_xp(double amount)
{
    SDK::UGI_Game_C* gi = static_cast<SDK::UGI_Game_C*>(gvalue::world->OwningGameInstance);
    if (gi)
    {
        gi->GameInfo->XP += (int)amount;
    }
}

void player::set_xp(double amount)
{
    SDK::UGI_Game_C* gi = static_cast<SDK::UGI_Game_C*>(gvalue::world->OwningGameInstance);
    if (gi)
    {
        gi->GameInfo->XP = (int)amount;
    }
}

void player::set_fov(const float& new_fov)
{
    if (player_charcter)
    {
        player_charcter->FirstPersonFOV = new_fov;
    }
}

void player::set_flash_light(const float& in_angle, const float& out_angle, const float& lit, const float& att)
{
    if (player_charcter)
    {
        if (player_charcter->isLighted)
        {
            player_charcter->Flashlight->SetInnerConeAngle((int)in_angle);
            player_charcter->Flashlight->SetOuterConeAngle((int)out_angle);
            player_charcter->Flashlight->SetIntensity((int)lit);
            player_charcter->Flashlight->SetAttenuationRadius((int)att);
        }
    }
}

bool player::get_player()
{
    if (gvalue::controller && gvalue::controller->Pawn && gvalue::controller->Pawn->IsA(SDK::ABP_MasterCharacter_C::StaticClass()))
    {
        player_charcter = static_cast<SDK::ABP_MasterCharacter_C*>(gvalue::controller->Pawn);
        return true;
    }
    player_charcter = nullptr;
    return false;
}

void player::set_inf_energy()
{
    if (gvalue::inf_energy)
    {
        player_charcter->AC_Vitals->Energy = 100.0f;
    }
}

void player::set_inf_sanity()
{
    if (gvalue::inf_sanity)
    {
        player_charcter->AC_Vitals->Mental = 100.0f;
    }
}
