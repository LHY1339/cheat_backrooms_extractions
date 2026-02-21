#pragma once

class menu_left
{
public:
    static menu_left* get();
    void main();

private:
    float current_y = 10.0f;
};
