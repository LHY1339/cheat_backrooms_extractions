#include "cheat_save.h"

#include "global/gvalue.h"
#include "module/mem_to_file/mem_to_file.h"

cheat_save* cheat_save::get()
{
    static cheat_save inst;
    return &inst;
}

void cheat_save::init()
{
    REGISTER_SAVE(gvalue::esp_player.enable, bool)
    REGISTER_SAVE(gvalue::esp_player.box, bool)
    REGISTER_SAVE(gvalue::esp_player.name, bool)
    REGISTER_SAVE(gvalue::esp_player.distance, bool)
    REGISTER_SAVE(gvalue::esp_player.status, bool)
    REGISTER_SAVE(gvalue::esp_player.line, bool)
    REGISTER_SAVE(gvalue::esp_player.extent, bool)
    REGISTER_SAVE(gvalue::esp_player.nav, bool)

    REGISTER_SAVE(gvalue::esp_entity.enable, bool)
    REGISTER_SAVE(gvalue::esp_entity.box, bool)
    REGISTER_SAVE(gvalue::esp_entity.name, bool)
    REGISTER_SAVE(gvalue::esp_entity.distance, bool)
    REGISTER_SAVE(gvalue::esp_entity.status, bool)
    REGISTER_SAVE(gvalue::esp_entity.line, bool)
    REGISTER_SAVE(gvalue::esp_entity.extent, bool)
    REGISTER_SAVE(gvalue::esp_entity.nav, bool)

    REGISTER_SAVE(gvalue::esp_interact.enable, bool)
    REGISTER_SAVE(gvalue::esp_interact.box, bool)
    REGISTER_SAVE(gvalue::esp_interact.name, bool)
    REGISTER_SAVE(gvalue::esp_interact.distance, bool)
    REGISTER_SAVE(gvalue::esp_interact.status, bool)
    REGISTER_SAVE(gvalue::esp_interact.line, bool)
    REGISTER_SAVE(gvalue::esp_interact.extent, bool)
    REGISTER_SAVE(gvalue::esp_interact.nav, bool)

    REGISTER_SAVE(gvalue::esp_pickup.enable, bool)
    REGISTER_SAVE(gvalue::esp_pickup.box, bool)
    REGISTER_SAVE(gvalue::esp_pickup.name, bool)
    REGISTER_SAVE(gvalue::esp_pickup.distance, bool)
    REGISTER_SAVE(gvalue::esp_pickup.status, bool)
    REGISTER_SAVE(gvalue::esp_pickup.line, bool)
    REGISTER_SAVE(gvalue::esp_pickup.extent, bool)
    REGISTER_SAVE(gvalue::esp_pickup.nav, bool)

    REGISTER_SAVE(gvalue::esp_end.enable, bool)
    REGISTER_SAVE(gvalue::esp_end.box, bool)
    REGISTER_SAVE(gvalue::esp_end.name, bool)
    REGISTER_SAVE(gvalue::esp_end.distance, bool)
    REGISTER_SAVE(gvalue::esp_end.status, bool)
    REGISTER_SAVE(gvalue::esp_end.line, bool)
    REGISTER_SAVE(gvalue::esp_end.extent, bool)
    REGISTER_SAVE(gvalue::esp_end.nav, bool)

    REGISTER_SAVE(gvalue::esp_signal.enable, bool)
    REGISTER_SAVE(gvalue::esp_signal.box, bool)
    REGISTER_SAVE(gvalue::esp_signal.name, bool)
    REGISTER_SAVE(gvalue::esp_signal.distance, bool)
    REGISTER_SAVE(gvalue::esp_signal.status, bool)
    REGISTER_SAVE(gvalue::esp_signal.line, bool)
    REGISTER_SAVE(gvalue::esp_signal.extent, bool)
    REGISTER_SAVE(gvalue::esp_signal.nav, bool)

    REGISTER_SAVE(gvalue::esp_hide.enable, bool)
    REGISTER_SAVE(gvalue::esp_hide.box, bool)
    REGISTER_SAVE(gvalue::esp_hide.name, bool)
    REGISTER_SAVE(gvalue::esp_hide.distance, bool)
    REGISTER_SAVE(gvalue::esp_hide.status, bool)
    REGISTER_SAVE(gvalue::esp_hide.line, bool)
    REGISTER_SAVE(gvalue::esp_hide.extent, bool)
    REGISTER_SAVE(gvalue::esp_hide.nav, bool)

    REGISTER_SAVE(gvalue::esp_other.enable, bool)
    REGISTER_SAVE(gvalue::esp_other.box, bool)
    REGISTER_SAVE(gvalue::esp_other.name, bool)
    REGISTER_SAVE(gvalue::esp_other.distance, bool)
    REGISTER_SAVE(gvalue::esp_other.status, bool)
    REGISTER_SAVE(gvalue::esp_other.line, bool)
    REGISTER_SAVE(gvalue::esp_other.extent, bool)
    REGISTER_SAVE(gvalue::esp_other.nav, bool)

    REGISTER_SAVE(gvalue::esp_distance, float)
    REGISTER_SAVE(gvalue::nav_distance, float)
    REGISTER_SAVE(gvalue::nav_flush_time, float)
    REGISTER_SAVE(gvalue::fov, float)
    REGISTER_SAVE(gvalue::flash_in_angle, float)
    REGISTER_SAVE(gvalue::flash_out_angle, float)
    REGISTER_SAVE(gvalue::flash_lit, float)
    REGISTER_SAVE(gvalue::flash_att, float)

    REGISTER_SAVE(gvalue::inf_energy, bool)
    REGISTER_SAVE(gvalue::inf_sanity, bool)
}

void cheat_save::save()
{
    mem_to_file::get()->save("C:/LHY1339/backrooms_extractions/config.cheat");
}

void cheat_save::load()
{
    mem_to_file::get()->load("C:/LHY1339/backrooms_extractions/config.cheat");
}
