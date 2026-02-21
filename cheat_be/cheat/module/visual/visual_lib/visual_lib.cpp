#include "visual_lib.h"

#include <third_party/sdk/SDK/NavigationSystem_classes.hpp>

#include "global/gvalue.h"
#include "library/render/render.h"
#include "module/navigation/navigation.h"
#include "third_party/sdk/SDK/Engine_classes.hpp"

void visual_lib::init()
{
}

void visual_lib::get_extent(SDK::USceneComponent* comp, std::vector<SDK::FVector2D>& out)
{
    if (!comp)
    {
        return;
    }

    struct line_01
    {
        SDK::FVector2D p1;
        SDK::FVector2D p2;
    };

    SDK::FVector origin, extent;
    float radius;
    SDK::UKismetSystemLibrary::GetComponentBounds(comp, &origin, &extent, &radius);
    const SDK::FVector point[] =
    {
        origin + SDK::FVector(extent.X, extent.Y, extent.Z), //0
        origin + SDK::FVector(-extent.X, -extent.Y, -extent.Z), //1
        origin + SDK::FVector(extent.X, -extent.Y, extent.Z), //2
        origin + SDK::FVector(extent.X, extent.Y, -extent.Z), //3
        origin + SDK::FVector(extent.X, -extent.Y, -extent.Z), //4
        origin + SDK::FVector(-extent.X, extent.Y, extent.Z), //5
        origin + SDK::FVector(-extent.X, extent.Y, -extent.Z), //6
        origin + SDK::FVector(-extent.X, -extent.Y, extent.Z) //7
    };

    out.reserve(8);
    for (int i = 0; i < 8; i++)
    {
        SDK::FVector2D ori_2d;
        bool in_view = gvalue::controller->ProjectWorldLocationToScreen(point[i], &ori_2d, true);
        if (!in_view)
        {
            ori_2d = SDK::FVector2D(-114514, -114514);
        }
        out[i] = ori_2d;
    }
}

void visual_lib::get_extent(SDK::AActor* actor, std::vector<SDK::FVector2D>& out)
{
    if (!actor)
    {
        return;
    }

    struct line_01
    {
        SDK::FVector2D p1;
        SDK::FVector2D p2;
    };

    SDK::FVector origin, extent;
    actor->GetActorBounds(false, &origin, &extent, false);
    const SDK::FVector point[] =
    {
        origin + SDK::FVector(extent.X, extent.Y, extent.Z), //0
        origin + SDK::FVector(-extent.X, -extent.Y, -extent.Z), //1
        origin + SDK::FVector(extent.X, -extent.Y, extent.Z), //2
        origin + SDK::FVector(extent.X, extent.Y, -extent.Z), //3
        origin + SDK::FVector(extent.X, -extent.Y, -extent.Z), //4
        origin + SDK::FVector(-extent.X, extent.Y, extent.Z), //5
        origin + SDK::FVector(-extent.X, extent.Y, -extent.Z), //6
        origin + SDK::FVector(-extent.X, -extent.Y, extent.Z) //7
    };

    out.reserve(8);
    for (int i = 0; i < 8; i++)
    {
        SDK::FVector2D ori_2d;
        bool in_view = gvalue::controller->ProjectWorldLocationToScreen(point[i], &ori_2d, true);
        if (!in_view)
        {
            ori_2d = SDK::FVector2D(-114514, -114514);
        }
        out[i] = ori_2d;
    }
}

bool visual_lib::get_box(const std::vector<SDK::FVector2D>& in_point, SDK::FVector2D& min, SDK::FVector2D& max)
{
    for (int i = 0; i < 8; i++)
    {
        SDK::FVector2D ori_2d = in_point[i];
        if (ori_2d == SDK::FVector2D(-114514, -114514))
        {
            return false;
        }

        if (i == 0)
        {
            min.X = ori_2d.X;
            min.Y = ori_2d.Y;
            max.X = ori_2d.X;
            max.Y = ori_2d.Y;
            continue;
        }
        min.X = ori_2d.X < min.X ? ori_2d.X : min.X;
        min.Y = ori_2d.Y < min.Y ? ori_2d.Y : min.Y;
        max.X = ori_2d.X > max.X ? ori_2d.X : max.X;
        max.Y = ori_2d.Y > max.Y ? ori_2d.Y : max.Y;
    }
    return true;
}

void visual_lib::draw_extent(const std::vector<SDK::FVector2D>& in_point, const SDK::FLinearColor& color)
{
    struct local_line
    {
        SDK::FVector2D p1;
        SDK::FVector2D p2;
    };

    const local_line line[12] =
    {
        {in_point[0], in_point[2]},
        {in_point[0], in_point[3]},
        {in_point[0], in_point[5]},

        {in_point[1], in_point[4]},
        {in_point[1], in_point[6]},
        {in_point[1], in_point[7]},

        {in_point[2], in_point[4]},
        {in_point[2], in_point[7]},

        {in_point[3], in_point[4]},
        {in_point[3], in_point[6]},

        {in_point[5], in_point[6]},
        {in_point[5], in_point[7]}
    };

    for (int i = 0; i < 12; i++)
    {
        if (line[i].p1 == SDK::FVector2D(-114514, -114514) ||
            line[i].p2 == SDK::FVector2D(-114514, -114514))
        {
            continue;
        }
        render::draw_line(
            line[i].p1,
            line[i].p2,
            1.0f,
            color
        );
    }
}

void visual_lib::draw_base(SDK::USceneComponent* comp, const SDK::FLinearColor& color, const std::wstring& name, const s_esp& esp, const bool& use_actor_extent, SDK::AActor* actor)
{
    if (!esp.enable)
    {
        return;
    }

    std::vector<SDK::FVector2D> extent_point;
    if (use_actor_extent)
    {
        get_extent(actor, extent_point);
    }
    else
    {
        get_extent(comp, extent_point);
    }

    if (esp.extent)
    {
        draw_extent(extent_point, color);
    }

    const int dist = (int)(SDK::UKismetMathLibrary::Vector_Distance(
            gvalue::controller->PlayerCameraManager->GetCameraLocation(),
            use_actor_extent ? actor->K2_GetActorLocation() : comp->K2_GetComponentLocation()
        ) / 100.0f
    );
    
    SDK::FVector2D min, max;
    const bool in_view = get_box(extent_point, min, max);
    if (in_view)
    {
        if (esp.box)
        {
            render::draw_box(
                min,
                SDK::FVector2D(max.X - min.X, max.Y - min.Y),
                1.0f,
                color
            );
        }

        if (esp.line)
        {
            render::draw_line(
                SDK::FVector2D(gvalue::canvas->SizeX / 2, 0.0f),
                SDK::FVector2D(max.X - (max.X - min.X) / 2, min.Y),
                1.0f,
                color
            );
        }

        std::wstring draw_str;
        if (esp.name)
        {
            draw_str += name + L"\n";
        }

        if (esp.distance)
        {
            draw_str += std::to_wstring(dist) + L"米\n";
        }

        render::draw_text(
            gvalue::engine->MediumFont,
            draw_str.c_str(),
            SDK::FVector2D(max.X + 5.0f, min.Y),
            SDK::FVector2D(1.0f, 1.0f),
            color,
            1.0f,
            SDK::FLinearColor(0.0f, 0.0f, 0.0f, 0.0f),
            SDK::FVector2D(0.0f, 0.0f),
            false,
            false,
            false,
            SDK::FLinearColor(0.0f, 0.0f, 0.0f, 0.0f)
        );
    }

    if (esp.nav && dist<gvalue::nav_distance)
    {
        navigation::get()->calculate(gvalue::controller->Pawn->K2_GetActorLocation(), actor->K2_GetActorLocation(), color);
    }
}

void visual_lib::draw_test(const SDK::AActor* actor)
{
    SDK::FVector2D pos_2d;
    bool in_view = gvalue::controller->ProjectWorldLocationToScreen(actor->K2_GetActorLocation(), &pos_2d, true);
    if (!in_view)
    {
        return;
    }

    render::draw_text(
        gvalue::engine->LargeFont,
        SDK::UKismetStringLibrary::Conv_NameToString(actor->Class->Name),
        pos_2d,
        SDK::FVector2D(1, 1),
        SDK::FLinearColor(1, 1, 1, 1),
        1.0f,
        SDK::FLinearColor(0, 0, 0, 0),
        SDK::FVector2D(0, 0),
        true,
        true,
        false,
        SDK::FLinearColor(0, 0, 0, 0)
    );
}
