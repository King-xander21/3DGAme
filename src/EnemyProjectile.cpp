#include "EnemyProjectile.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>
//#include <godot_cpp/utility_functions.hpp>

using namespace godot;

void EnemyProjectile::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_speed", "speed"), &EnemyProjectile::set_speed);
    ClassDB::bind_method(D_METHOD("get_speed"), &EnemyProjectile::get_speed);
    ClassDB::bind_method(D_METHOD("set_damage", "damage"), &EnemyProjectile::set_damage);
    ClassDB::bind_method(D_METHOD("get_damage"), &EnemyProjectile::get_damage);
    ClassDB::bind_method(D_METHOD("set_direction", "direction"), &EnemyProjectile::set_direction);
    ClassDB::bind_method(D_METHOD("get_direction"), &EnemyProjectile::get_direction);
    ClassDB::bind_method(D_METHOD("set_shooter_name", "shooter_name"), &EnemyProjectile::set_shooter_name);
    ClassDB::bind_method(D_METHOD("get_shooter_name"), &EnemyProjectile::get_shooter_name);
    ClassDB::bind_method(D_METHOD("on_body_entered", "body"), &EnemyProjectile::on_body_entered);

    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "speed"), "set_speed", "get_speed");
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "damage"), "set_damage", "get_damage");

    ADD_SIGNAL(MethodInfo("hit_target", PropertyInfo(Variant::OBJECT, "target"), PropertyInfo(Variant::FLOAT, "damage")));
}

void EnemyProjectile::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) return;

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
    
    if (direction != Vector3() && is_inside_tree()) {
        look_at(get_global_position() + direction, Vector3(0, 1, 0));
    }
}

void EnemyProjectile::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) return;

    float step = speed * (float)delta;
    set_global_position(get_global_position() + direction.normalized() * step);

    lifetime += (float)delta;
    if (lifetime >= max_lifetime) {
        queue_free();
    }
}

void EnemyProjectile::on_body_entered(Node3D *body) {
    if (has_hit) return;
    if (!body) return;

    // Don't hit the enemy that fired this
    if (body->get_name() == shooter_name) return;

    has_hit = true;

    if (body->has_method("take_damage")) {
        body->call("take_damage", damage);
    }

    emit_signal("hit_target", body, damage);
    queue_free();
}

void EnemyProjectile::set_speed(float p_speed) { speed = p_speed; }
float EnemyProjectile::get_speed() const { return speed; }
void EnemyProjectile::set_damage(float p_damage) { damage = p_damage; }
float EnemyProjectile::get_damage() const { return damage; }
void EnemyProjectile::set_direction(Vector3 p_dir) { 
    direction = p_dir.normalized(); 
    if (is_inside_tree()) {
        look_at(get_global_position() + direction, Vector3(0, 1, 0));
    }
}
Vector3 EnemyProjectile::get_direction() const { return direction; }
void EnemyProjectile::set_shooter_name(StringName p_name) { shooter_name = p_name; }
StringName EnemyProjectile::get_shooter_name() const { return shooter_name; }