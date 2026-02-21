#pragma once
#include <third_party/sdk/SDK/CoreUObject_structs.hpp>

struct nav_point
{
    std::vector<SDK::FVector> points;
    SDK::FLinearColor color;
};

class navigation
{
public:
    static navigation* get();
    
    void main();
    void calculate(const SDK::FVector& start, const SDK::FVector& end, const SDK::FLinearColor& color);

private:
    void render();

public:
    std::vector<nav_point> point_buffer;

private:
    float delay_time = 0.0f;
    bool can_calculate = false;
};
