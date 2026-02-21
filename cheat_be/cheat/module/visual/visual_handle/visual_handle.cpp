#include "visual_handle.h"

#include <third_party/sdk/SDK/BP_MasterCharacter_classes.hpp>
#include <third_party/sdk/SDK/Engine_classes.hpp>
#include "third_party/sdk/SDK/BP_Item_classes.hpp"
#include "third_party/sdk/level_class.h"
#include "third_party/sdk/SDK/BP_SHadowMan_classes.hpp"


#include "global/gvalue.h"
#include "library/kismet/kismet.h"
#include "module/visual/visual_lib/visual_lib.h"

visual_handle* visual_handle::get()
{
    static visual_handle inst;
    return &inst;
}

void visual_handle::init()
{
#define REG_MAP(_class_,_fn_) handle_map[#_class_] = (fn_visual_handle)_fn_;

    //player
    handle_map["BP_MasterCharacter_C"] = {(fn_visual_handle)fn_player, 0};

    //entity
    handle_map["Monster_NBC_SkinStealer_C"] = {(fn_visual_handle)fn_entity, 0};
    handle_map["Monster_NBC_Wretches_C"] = {(fn_visual_handle)fn_entity, 1};
    handle_map["BP_Smilers_C"] = {(fn_visual_handle)fn_entity, 2};
    handle_map["Monster_NBC_Hounds_C"] = {(fn_visual_handle)fn_entity, 3};
    handle_map["Monster_NBC_Partygoer_C"] = {(fn_visual_handle)fn_entity, 4};
    handle_map["BP_Entity_balloon_C"] = {(fn_visual_handle)fn_entity, 5};

    //interact
    handle_map["BP_VIP_C"] = {(fn_visual_handle)fn_interact, 0};
    handle_map["BP_Computer_C"] = {(fn_visual_handle)fn_interact, 1};
    handle_map["BP_WaterMachine_C"] = {(fn_visual_handle)fn_interact, 2};
    handle_map["BP_Generator_C"] = {(fn_visual_handle)fn_interact, 3};
    handle_map["BP_Television_C"] = {(fn_visual_handle)fn_interact, 4};
    handle_map["BP_SHadowMan_C"] = {(fn_visual_handle)fn_interact, 5};
    handle_map["BP_Circle_C"] = {(fn_visual_handle)fn_interact, 6};
    handle_map["BP_CakeStand_C"] = {(fn_visual_handle)fn_interact, 7};
    handle_map["BP_MusicBox_01_C"] = {(fn_visual_handle)fn_interact, 8};
    handle_map["BP_MusicBox_02_C"] = {(fn_visual_handle)fn_interact, 8};
    handle_map["BP_MusicBox_03_C"] = {(fn_visual_handle)fn_interact, 8};
    handle_map["BP_MusicBox_04_C"] = {(fn_visual_handle)fn_interact, 8};
    handle_map["BP_MusicBox_05_C"] = {(fn_visual_handle)fn_interact, 8};
    handle_map["BP_KeyPadSuburbs_C"] = {(fn_visual_handle)fn_interact, 9};

    //pickup
    handle_map["BP_FloppyDiskBlue_C"] = {(fn_visual_handle)fn_pickup, 0};
    handle_map["BP_FloppyDiskRed_C"] = {(fn_visual_handle)fn_pickup, 1};
    handle_map["BP_FloppyDiskGreen_C"] = {(fn_visual_handle)fn_pickup, 2};
    handle_map["BP_BoltCutter_C"] = {(fn_visual_handle)fn_pickup, 3};
    handle_map["BP_Planks_C"] = {(fn_visual_handle)fn_pickup, 4};
    handle_map["BP_DoorKeyBlue_C"] = {(fn_visual_handle)fn_pickup, 5};
    handle_map["BP_DoorKeyGreen_C"] = {(fn_visual_handle)fn_pickup, 6};
    handle_map["BP_Vhs_C"] = {(fn_visual_handle)fn_pickup, 7};
    handle_map["BP_CandleStick_Big_C"] = {(fn_visual_handle)fn_pickup, 8};
    handle_map["BP_Cake_C"] = {(fn_visual_handle)fn_pickup, 9};
    handle_map["BP_Coins_C"] = {(fn_visual_handle)fn_pickup, 10};
    handle_map["BP_Milk_C"] = {(fn_visual_handle)fn_pickup, 11};
    
    //end
    handle_map["BP_QuantumRoomPortal_C"] = {(fn_visual_handle)fn_end, 0};
    handle_map["BP_Glowstick_Exit_C"] = {(fn_visual_handle)fn_end, 1};

    //signal
    handle_map["BP_SignalEmitter_C"] = {(fn_visual_handle)fn_signal, 0};

    //hide
    handle_map["BP_Car_A_C"] = {(fn_visual_handle)fn_hide, 0};
    handle_map["BP_Car_B_C"] = {(fn_visual_handle)fn_hide, 0};
    handle_map["BP_Car_C_C"] = {(fn_visual_handle)fn_hide, 0};
    handle_map["BP_FurnitureHide_C"] = {(fn_visual_handle)fn_hide, 1};
    handle_map["BP_Locker_C"] = {(fn_visual_handle)fn_hide, 1};
    handle_map["BP_WallDestroyed_C"] = {(fn_visual_handle)fn_hide, 2};
    handle_map["BP_BallPool_C"] = {(fn_visual_handle)fn_hide, 3};

    //other
    handle_map["BP_Glowstick_C"] = {(fn_visual_handle)fn_other, 0};
    handle_map["BP_GlowStick_Blue_C"] = {(fn_visual_handle)fn_other, 0};
    handle_map["BP_Fridge_C"] = {(fn_visual_handle)fn_other, 1};
    handle_map["BP_ElevatorDouble_C"] = {(fn_visual_handle)fn_other, 2};

#undef REG_MAP
}

void visual_handle::call(SDK::AActor* actor)
{
    if (actor->IsA(SDK::AStaticMeshActor::StaticClass()))
    {
        return;
    }

    const int dist = (int)(SDK::UKismetMathLibrary::Vector_Distance(gvalue::controller->PlayerCameraManager->GetCameraLocation(), actor->K2_GetActorLocation()) / 100.0f);
    if (dist > gvalue::esp_distance)
    {
        return;
    }

    auto it = handle_map.find(actor->Class->Name.ToString());
    if (it == handle_map.end())
    {
        if (gvalue::debug_mode)
        {
            visual_lib::draw_test(actor);
            printf("%s\n", actor->Class->Name.ToString().c_str());
        }
        return;
    }
    it->second.func(actor, it->second.index);
}

void visual_handle::fn_player(SDK::AActor* actor, const int& index)
{
    if (actor == gvalue::controller->Pawn)
    {
        return;
    }
    visual_lib::draw_base(
        actor->RootComponent,
        SDK::FLinearColor(0, 1, 0, 1),
        L"玩家",
        gvalue::esp_player
    );
}

void visual_handle::fn_entity(SDK::AActor* actor, const int& index)
{
    std::wstring name = L"";
    SDK::FLinearColor color = SDK::FLinearColor(1, 0, 0, 1);
    bool use_actor = false;
    switch (index)
    {
    case 0:
        name = L"窃皮者";
        break;
    case 1:
        name = L"悲尸";
        break;
    case 2:
        name = L"笑魇";
        use_actor = true;
        break;
    case 3:
        name = L"猎犬";
        break;
    case 4:
        name = L"派对客";
        break;
    case 5:
        name = L"自爆气球";
        color.R = 0.5f;
        break;
    }
    visual_lib::draw_base(
        actor->RootComponent,
        color,
        name,
        gvalue::esp_entity,
        use_actor,
        actor
    );
}

void visual_handle::fn_interact(SDK::AActor* actor, const int& index)
{
    std::wstring name = L"";
    SDK::FLinearColor color = SDK::FLinearColor(1, 1, 0, 1);
    bool use_actor = true;
    switch (index)
    {
    case 0:
        name = L"伤员（VIP）";
        color.B = 0.0f;
        break;
    case 1:
        {
            SDK::ABP_Computer_C* comp = static_cast<SDK::ABP_Computer_C*>(actor);
            switch (comp->FloppyType)
            {
            case -1:
                {
                    return;
                }
            case 0:
                name = L"电脑：绿";
                break;
            case 1:
                name = L"电脑：红";
                break;
            case 2:
                name = L"电脑：蓝";
                break;
            }
        }
        break;
    case 2:
        name = L"供水回路";
        use_actor = false;
        break;
    case 3:
        name = L"发电机";
        use_actor = false;
        break;
    case 4:
        name = L"电视机";
        break;
    case 5:
        {
            SDK::ABP_SHadowMan_C* man = static_cast<SDK::ABP_SHadowMan_C*>(actor);
            name = L"影子：" + std::to_wstring(man->RandomShadow) + L"个";
            use_actor = false;
        }
        break;
    case 6:
        name = L"符文";
        use_actor = false;
        break;
    case 7:
        name = L"盘子";
        break;
    case 8:
        name = L"音乐箱";
        break;
    case 9:
        {
            name = L"密码面板：";
            SDK::ABP_KeyPadSuburbs_C* pad = static_cast<SDK::ABP_KeyPadSuburbs_C*>(actor);
            switch (pad->ColorID)
            {
            case 0:
                name += L"黄";
                break;
            case 1:
                name += L"蓝";
                break;
            case 2:
                name += L"绿";
                break;
            case 3:
                name += L"红";
                break;
            }
        }
        break;
    }

    visual_lib::draw_base(
        actor->RootComponent,
        color,
        name,
        gvalue::esp_interact,
        use_actor,
        actor
    );
}

void visual_handle::fn_pickup(SDK::AActor* actor, const int& index)
{
    std::wstring name = L"";
    SDK::FLinearColor color = SDK::FLinearColor(0, 1, 1, 1);
    bool use_actor = true;
    switch (index)
    {
    case 0:
        name = L"软盘：蓝色";
        break;
    case 1:
        name = L"软盘：红色";
        break;
    case 2:
        name = L"软盘：绿色";
        break;
    case 3:
        name = L"断线钳";
        break;
    case 4:
        name = L"木板";
        use_actor = false;
        break;
    case 5:
        name = L"钥匙：蓝色";
        break;
    case 6:
        name = L"钥匙：绿色";
        break;
    case 7:
        name = L"录像带";
        break;
    case 8:
        name = L"火炬";
        use_actor = false;
        break;
    case 9:
        name = L"隐形蛋糕";
        break;
    case 10:
        name = L"硬币";
        use_actor = false;
        break;
    case 11:
        name = L"杏仁水";
        use_actor = false;
        break;
    }
    visual_lib::draw_base(
        actor->RootComponent,
        color,
        name,
        gvalue::esp_pickup,
        use_actor,
        actor
    );
}

void visual_handle::fn_end(SDK::AActor* actor, const int& index)
{
    std::wstring name = L"结束：";
    SDK::FLinearColor color = SDK::FLinearColor(1, 1, 1, 1);
    switch (index)
    {
    case 0:
        name += L"传送门";
        break;
    case 1:
        name += L"荧光棒";
        break;
    }
    visual_lib::draw_base(
        actor->RootComponent,
        color,
        name,
        gvalue::esp_end,
        true,
        actor
    );
}

void visual_handle::fn_signal(SDK::AActor* actor, const int& index)
{
    std::wstring name = L"";
    SDK::FLinearColor color = SDK::FLinearColor(0.5f, 0.5f, 1.0f, 1);
    switch (index)
    {
    case 0:
        name += L"信号发射区";
        break;
    }
    visual_lib::draw_base(
        actor->RootComponent,
        color,
        name,
        gvalue::esp_signal,
        true,
        actor
    );
}

void visual_handle::fn_hide(SDK::AActor* actor, const int& index)
{
    std::wstring name = L"躲藏点：";
    SDK::FLinearColor color = SDK::FLinearColor(1.0f, 0.5f, 1.0f, 1);
    switch (index)
    {
    case 0:
        name += L"车辆";
        break;
    case 1:
        name += L"柜子";
        break;
    case 2:
        name += L"墙壁";
        break;
    case 3:
        name += L"球池";
        break;
    }
    visual_lib::draw_base(
        actor->RootComponent,
        color,
        name,
        gvalue::esp_hide,
        true,
        actor
    );
}

void visual_handle::fn_other(SDK::AActor* actor, const int& index)
{
    std::wstring name = L"";
    SDK::FLinearColor color = SDK::FLinearColor(0.5f, 0.5f, 0.5f, 1);
    switch (index)
    {
    case 0:
        name = L"荧光棒";
        break;
    case 1:
        name = L"售货机";
        break;
    case 2:
        name = L"电梯";
        break;
    }
    visual_lib::draw_base(
        actor->RootComponent,
        color,
        name,
        gvalue::esp_other,
        true,
        actor
    );
}
