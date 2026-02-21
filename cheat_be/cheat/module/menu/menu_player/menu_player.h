#pragma once

class menu_player
{
public:
    static menu_player* get();

    void main();

private:
    void left();
    void right();
};
