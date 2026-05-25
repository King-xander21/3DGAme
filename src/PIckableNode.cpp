#include "PickableNode.h"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/area3d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/box_shape3d.hpp>
//#include <godot_cpp/utility_functions.hpp>

using namespace godot;

void PickableNode::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_model_scene", "scene"), &PickableNode::set_model_scene);
	ClassDB::bind_method(D_METHOD("get_model_scene"), &PickableNode::get_model_scene);
	ClassDB::bind_method(D_METHOD("enable_damage"), &PickableNode::enable_damage);
	ClassDB::bind_method(D_METHOD("disable_damage"), &PickableNode::disable_damage);
	ClassDB::bind_method(D_METHOD("_on_damage_body_entered", "body"), &PickableNode::_on_damage_body_entered);
	
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "model_scene", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"), "set_model_scene", "get_model_scene");
}

void PickableNode::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) return;
	spawn_model();
	setup_damage_area();
}

void PickableNode::spawn_model() {
	if (model_scene.is_null()) return;
	Node* instance = model_scene->instantiate();
	if (instance) {
		add_child(instance);
		spawned_instance = Object::cast_to<Node3D>(instance);
	}
}

void PickableNode::setup_damage_area() {
	damage_area = memnew(Area3D);
	damage_area->set_name("DamageArea");
	
	CollisionShape3D* col = memnew(CollisionShape3D);
	BoxShape3D* shape = memnew(BoxShape3D);
	// Adjust this box to match your sword's blade size
	shape->set_size(Vector3(0.2f, 0.1f, 0.8f));
	col->set_shape(shape);
	// Offset forward so the box covers the blade, not the handle
	col->set_position(Vector3(0, 0, 0.4f));
	
	damage_area->add_child(col);
	add_child(damage_area);
	
	damage_area->set_monitoring(false);
	damage_area->connect("body_entered", Callable(this, "_on_damage_body_entered"));
}

void PickableNode::enable_damage() {
	damage_enabled = true;
	if (damage_area) damage_area->set_monitoring(true);
}

void PickableNode::disable_damage() {
	damage_enabled = false;
	if (damage_area) damage_area->set_monitoring(false);
}

void PickableNode::_on_damage_body_entered(Node3D* body) {
	if (!damage_enabled) return;
	if (!body) return;
	
	// Don't hit the player holding the sword
	if (body->get_name() == StringName("Player")) return;
	
	// If it's an enemy (or anything with take_damage), hurt it
	if (body->has_method("take_damage")) {
		body->call("take_damage", 200.0f); // sword damage per hit
		// Optional: uncomment below to hit only ONE enemy per swing
		// disable_damage();
	}
}

void PickableNode::_physics_process(double delta) {
	if (Engine::get_singleton()->is_editor_hint()) return;
}