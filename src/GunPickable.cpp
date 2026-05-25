//#include "GunPickable.h"
#include "GunPickable.h"
#include <godot_cpp/classes/engine.hpp>

using namespace godot;

void GunPickable::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_model_scene", "scene"), &GunPickable::set_model_scene);
	ClassDB::bind_method(D_METHOD("get_model_scene"), &GunPickable::get_model_scene);
	//ClassDB::bind_method(D_METHOD("_on_area_entered", "other_area"), &PickableNode::_on_area_entered);
	
	// This makes a slot in the Inspector that accepts .tscn files
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "model_scene", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"), "set_model_scene", "get_model_scene");
}

// void PickableNode::_on_area_entered(Area3D* other_area) {
// 	UtilityFunctions::print("Something entered the zone!");
// }

void GunPickable::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) return;
	spawn_model();
	
	// PickbleArea = get_node<Area3D>("Area3D");
	// PickbleArea->connect("area_entered", Callable(this, "_on_area_entered"));
}

void GunPickable::spawn_model() {
	if (model_scene.is_null()) return;

	// Instantiate directly from the property
	Node* instance = model_scene->instantiate();
	
	if (instance) {
		add_child(instance);
		spawned_instance = Object::cast_to<Node3D>(instance);
	}
}

void GunPickable::_physics_process(double delta) {
	if (Engine::get_singleton()->is_editor_hint()) return;

	// if (!picked_up)
	// {
	// 	if (spawned_instance) {
	// 		Vector3 rot = spawned_instance->get_rotation();
	// 		rot.y += 1.0f * delta; 
	// 		spawned_instance->set_rotation(rot);
	// 	}	
	// }
	
}	