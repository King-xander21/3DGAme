#ifndef ENEMY_H
#define ENEMY_H

#include <godot_cpp/classes/character_body3d.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/engine.hpp>

namespace godot {

class Enemy : public CharacterBody3D {
    GDCLASS(Enemy, CharacterBody3D)

private:
    float health = 425.0f;      // 17 shots * 25 default bullet damage
    float max_health = 425.0f;
    float speed = 2.0f;
    float fire_rate = 1.5f;
    float fire_cooldown = 0.0f;
    float detection_range = 30.0f;
    float stop_distance = 8.0f;
    
    Node3D *player = nullptr;
    Ref<PackedScene> projectile_scene;
    Vector3 muzzle_offset = Vector3(0, 1.5f, 1.0f);

protected:
    static void _bind_methods();

public:
    void _ready() override;
    void _physics_process(double delta) override;
    
    void take_damage(float amount);
    void fire();
    
    void set_projectile_scene(Ref<PackedScene> p_scene);
    Ref<PackedScene> get_projectile_scene() const;
    void set_health(float p_health);
    float get_health() const;
};

}

#endif