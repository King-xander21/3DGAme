#include "Enemy.h"
#include "EnemyProjectile.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/engine.hpp>
//#include <godot_cpp/utility_functions.hpp>
#include <godot_cpp/classes/node3d.hpp>

using namespace godot;

void Enemy::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_projectile_scene", "scene"), &Enemy::set_projectile_scene);
    ClassDB::bind_method(D_METHOD("get_projectile_scene"), &Enemy::get_projectile_scene);
    ClassDB::bind_method(D_METHOD("set_health", "health"), &Enemy::set_health);
    ClassDB::bind_method(D_METHOD("get_health"), &Enemy::get_health);
    ClassDB::bind_method(D_METHOD("take_damage", "amount"), &Enemy::take_damage);
    
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "projectile_scene", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"), "set_projectile_scene", "get_projectile_scene");
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "health"), "set_health", "get_health");
    
    ADD_SIGNAL(MethodInfo("died"));
}

void Enemy::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) return;
    
    SceneTree *tree = get_tree();
    if (tree) {
        player = Object::cast_to<Node3D>(tree->get_first_node_in_group("Player"));
        if (!player) {
            player = get_node<Node3D>("../Player");
        }
    }
    
    if (!player) {
        UtilityFunctions::print("Warning: Enemy could not find Player!");
    }
}

void Enemy::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) return;
    if (!player) return;
    
    Vector3 to_player = player->get_global_position() - get_global_position();
    float distance = to_player.length();
    
    // Face player (Y-axis only, stays upright)
    if (distance > 0.1f) {
        Vector3 look_pos = player->get_global_position();
        look_pos.y = get_global_position().y;
        look_at(look_pos, Vector3(0, 1, 0));
    }
    
    // Move toward player until within stop_distance
    Vector3 velocity = get_velocity();
    if (distance > stop_distance) {
        Vector3 dir = to_player.normalized();
        dir.y = 0;
        velocity.x = dir.x * speed;
        velocity.z = dir.z * speed;
    } else {
        velocity.x = 0;
        velocity.z = 0;
    }
    
    // Gravity
    if (!is_on_floor()) {
        velocity.y -= 9.8f * (float)delta;
    } else {
        velocity.y = -0.1f;
    }
    
    set_velocity(velocity);
    move_and_slide();
    
    // Fire cooldown
    if (fire_cooldown > 0.0f) {
        fire_cooldown -= (float)delta;
    }
    
    // Fire if in range
    if (distance <= detection_range && fire_cooldown <= 0.0f && distance > 1.0f) {
        fire();
        fire_cooldown = fire_rate;
    }
}

void Enemy::take_damage(float amount) {
    health -= amount;
    UtilityFunctions::print("Enemy took damage! Health: ", health);
    
    if (health <= 0.0f) {
        emit_signal("died");
        queue_free();
    }
}

void Enemy::fire() {
    if (!projectile_scene.is_valid()) {
        UtilityFunctions::print("ERROR: Enemy projectile scene not assigned!");
        return;
    }
    
    EnemyProjectile *proj = Object::cast_to<EnemyProjectile>(projectile_scene->instantiate());
    if (!proj) {
        UtilityFunctions::print("ERROR: Failed to instantiate enemy projectile!");
        return;
    }
    
    // Spawn at muzzle position in world space
    Vector3 spawn_pos = to_global(muzzle_offset);
    Vector3 dir = (player->get_global_position() - spawn_pos).normalized();
    
    proj->set_shooter_name(get_name());
    
    get_tree()->get_current_scene()->add_child(proj);
    proj->set_global_position(spawn_pos);
    proj->set_direction(dir);
}

void Enemy::set_projectile_scene(Ref<PackedScene> p_scene) { projectile_scene = p_scene; }
Ref<PackedScene> Enemy::get_projectile_scene() const { return projectile_scene; }
void Enemy::set_health(float p_health) { health = p_health; max_health = p_health; }
float Enemy::get_health() const { return health; }