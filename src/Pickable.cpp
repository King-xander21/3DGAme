#include "Pickable.h"

using namespace godot;

void Pickable::_bind_methods() {
    // You must bind these so they show up in the Godot Inspector
    ClassDB::bind_method(D_METHOD("set_item_name", "name"), &Pickable::set_item_name);
    ClassDB::bind_method(D_METHOD("get_item_name"), &Pickable::get_item_name);
    ClassDB::bind_method(D_METHOD("set_model_scene", "scene"), &Pickable::set_model_scene);
    ClassDB::bind_method(D_METHOD("get_model_scene"), &Pickable::get_model_scene);

    ADD_PROPERTY(PropertyInfo(Variant::STRING, "item_name"), "set_item_name", "get_item_name");
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "model_scene", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"), "set_model_scene", "get_model_scene");
}