#include "visual.h"

#include "global/gvalue.h"
#include "library/render/render.h"
#include "module/player/player.h"

#include "third_party/sdk/UnrealContainers.hpp"
#include "third_party/sdk/SDK/CoreUObject_classes.hpp"
#include "third_party/sdk/SDK/Engine_classes.hpp"
#include "third_party/sdk/SDK/BP_MasterCharacter_classes.hpp"
#include "visual_handle/visual_handle.h"
#include "visual_lib/visual_lib.h"

visual* visual::get()
{
    static visual inst;
    return &inst;
}

void visual::init()
{
    visual_lib::init();
    visual_handle::get()->init();
}

void visual::main()
{
    fov();
    flash_light();

    for (SDK::ULevel* level : gvalue::world->Levels)
    {
        for (SDK::AActor* actor : level->Actors)
        {
            if (!actor || !actor->RootComponent)
            {
                continue;
            }
            visual_handle::get()->call(actor);
        }
    }
}

void visual::fov()
{
    player::get()->set_fov((int)gvalue::fov);
}

void visual::flash_light()
{
    player::get()->set_flash_light(
        gvalue::flash_in_angle,
        gvalue::flash_out_angle,
        gvalue::flash_lit,
        gvalue::flash_att
    );
}
