#pragma once

class cheat_save
{
public:
    static cheat_save* get();

    void init();
    void save();
    void load();
};
