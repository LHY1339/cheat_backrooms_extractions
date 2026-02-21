#include "navigation.h"

#include <third_party/sdk/SDK/NavigationSystem_classes.hpp>

#include "global/gvalue.h"
#include "library/render/render.h"

navigation* navigation::get()
{
    static navigation inst;
    return &inst;
}

void navigation::main()
{
    render();

    delay_time += gvalue::delta_time;
    if (delay_time >= gvalue::nav_flush_time)
    {
        can_calculate = true;
        delay_time = 0.0f;
        point_buffer.clear();
    }
    else
    {
        can_calculate = false;
    }
}

void navigation::calculate(const SDK::FVector& start, const SDK::FVector& end, const SDK::FLinearColor& color)
{
    if (!can_calculate)
    {
        return;
    }

    SDK::FVector near_nav;
    const SDK::FVector extent(200.f, 200.f, 200.f);
    const bool success = SDK::UNavigationSystemV1::K2_ProjectPointToNavigation(
        gvalue::world,
        end,
        &near_nav,
        nullptr,
        nullptr,
        extent
    );

    if (!success)
    {
        return;
    }

    const SDK::UNavigationPath* path = SDK::UNavigationSystemV1::FindPathToLocationSynchronously(
        gvalue::world,
        start,
        near_nav,
        nullptr,
        nullptr
    );

    if (path->IsValid())
    {
        std::vector<SDK::FVector> point_list;
        for (const SDK::FVector& vec : path->PathPoints)
        {
            point_list.emplace_back(vec);
        }
        nav_point new_nav = {point_list, color};
        point_buffer.emplace_back(new_nav);
    }
}

void navigation::render()
{
    for (nav_point& point : point_buffer)
    {
        if (point.points.size() <= 0)
        {
            continue;
        }
        point.points[0] = gvalue::controller->Pawn->K2_GetActorLocation();

        struct point2d
        {
            SDK::FVector2D vec;
            bool success = false;
        };

        std::vector<point2d> point2d_list;
        for (const SDK::FVector& vec : point.points)
        {
            SDK::FVector2D pos_2d;
            const bool succ = gvalue::controller->ProjectWorldLocationToScreen(vec, &pos_2d, true);
            point2d new_point2d = {pos_2d, succ};
            point2d_list.emplace_back(new_point2d);
        }

        for (int i = 0; i < point2d_list.size(); i++)
        {
            if (i == 0)
            {
                continue;
            }
            if (!point2d_list[i].success || !point2d_list[i - 1].success)
            {
                continue;
            }

            render::draw_box(
                point2d_list[i].vec - SDK::FVector2D(2.0f, 2.0f),
                SDK::FVector2D(4.0f, 4.0f),
                1.0f,
                point.color
            );

            render::draw_line(
                point2d_list[i].vec,
                point2d_list[i - 1].vec,
                1.0f,
                point.color
            );
        }
    }
}
