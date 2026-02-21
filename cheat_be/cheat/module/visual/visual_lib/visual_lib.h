#pragma once
#include <string>
#include <unordered_map>
#include <vector>

struct s_esp;

namespace SDK
{
    struct FVector2D;
    struct FLinearColor;
    class USceneComponent;
    class AActor;
}

class visual_lib
{
public:
    static void init();

    static void get_extent(
        SDK::USceneComponent* comp,
        std::vector<SDK::FVector2D>& out
    );

    static void get_extent(
        SDK::AActor* actor,
        std::vector<SDK::FVector2D>& out
    );

    static bool get_box(
        const std::vector<SDK::FVector2D>& in_point,
        SDK::FVector2D& min,
        SDK::FVector2D& max
    );

    static void draw_extent(
        const std::vector<SDK::FVector2D>& in_point,
        const SDK::FLinearColor& color
    );

    static void draw_base(
        SDK::USceneComponent* comp,
        const SDK::FLinearColor& color,
        const std::wstring& name,
        const s_esp& esp,
        const bool& use_actor_extent = false,
        SDK::AActor* actor = nullptr
    );

    static void draw_test(
        const SDK::AActor* actor
    );
};
