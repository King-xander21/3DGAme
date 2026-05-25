#include "Bullet.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>
//#include <godot_cpp/utility_functions.hpp>
#include <godot_cpp/classes/rigid_body3d.hpp>



using namespace godot;

void Bullet::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_speed", "speed"), &Bullet::set_speed);
	ClassDB::bind_method(D_METHOD("get_speed"), &Bullet::get_speed);
	ClassDB::bind_method(D_METHOD("set_damage", "damage"), &Bullet::set_damage);
	ClassDB::bind_method(D_METHOD("get_damage"), &Bullet::get_damage);
	ClassDB::bind_method(D_METHOD("set_direction", "direction"), &Bullet::set_direction);
	ClassDB::bind_method(D_METHOD("get_direction"), &Bullet::get_direction);
	ClassDB::bind_method(D_METHOD("on_body_entered", "body"), &Bullet::on_body_entered);

	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "speed"), "set_speed", "get_speed");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "damage"), "set_damage", "get_damage");

	ADD_SIGNAL(MethodInfo("hit_target", PropertyInfo(Variant::OBJECT, "target"), PropertyInfo(Variant::FLOAT, "damage")));
}

void Bullet::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) return;

	if (is_inside_tree()) {
		spawn_position = get_global_position();
	}

	// Auto-create a collision shape if one isn't in the scene
	if (!get_node_or_null("CollisionShape3D")) {
		CollisionShape3D *col = memnew(CollisionShape3D);
		BoxShape3D *shape = memnew(BoxShape3D);
		shape->set_size(Vector3(0.05f, 0.05f, 0.2f));
		col->set_shape(shape);
		col->set_name("CollisionShape3D");
		add_child(col);
	}

	set_monitoring(true);
	connect("body_entered", Callable(this, "on_body_entered"));
	
	if (is_inside_tree()) {
		look_at(get_global_position() + direction, Vector3(0, 1, 0));
		rotate_y(Math::deg_to_rad(90.0f));
	}
}

void Bullet::_physics_process(double delta) {
	if (Engine::get_singleton()->is_editor_hint()) return;

	float step = speed * (float)delta;
	Vector3 motion = direction.normalized() * step;

	set_global_position(get_global_position() + motion);

	lifetime += (float)delta;
	traveled += step;

	// Cleanup if too old or too far
	if (lifetime >= max_lifetime || traveled >= max_distance) {
		queue_free();
	}
}

void Bullet::on_body_entered(Node3D *body) {
	if (has_hit) return;
	if (!body) return;

	// Ignore the player
	if (body->get_name() == StringName("Player")) return;

	has_hit = true;

	// Call damage method if it exists
	if (body->has_method("take_damage")) {
		body->call("take_damage", damage);
	}

	// APPLY PHYSICS IMPULSE TO RIGIDBODIES
	RigidBody3D *rigid = Object::cast_to<RigidBody3D>(body);
	if (rigid) {
		Vector3 impulse = direction.normalized() * damage * 2.0f; // tweak multiplier
		Vector3 hit_point = get_global_position();
		rigid->apply_impulse(impulse, hit_point - rigid->get_global_position());
	}

	emit_signal("hit_target", body, damage);
	queue_free();
}

void Bullet::set_speed(float p_speed) { speed = p_speed; }
float Bullet::get_speed() const { return speed; }
void Bullet::set_damage(float p_damage) { damage = p_damage; }
float Bullet::get_damage() const { return damage; }
void Bullet::set_direction(Vector3 p_dir) {
	direction = p_dir.normalized();
	// set_rotation_degrees(Vector3(0.0f, 180.0f, 0.0f));
	if (is_inside_tree()) {
		look_at(get_global_position() + direction, Vector3(0, 1, 0));
		rotate_y(Math::deg_to_rad(90.0f));
	}
}
Vector3 Bullet::get_direction() const { return direction; }