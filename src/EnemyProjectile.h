#ifndef ENEMY_PROJECTILE_H
#define ENEMY_PROJECTILE_H

#include <godot_cpp/classes/area3d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/box_shape3d.hpp>
#include <godot_cpp/classes/engine.hpp>

namespace godot {

class EnemyProjectile : public Area3D {
    GDCLASS(EnemyProjectile, Area3D)

private:
    float speed = 30.0f;
    float damage = 10.0f;
    float max_lifetime = 3.0f;
    Vector3 direction = Vector3(0, 0, 1);
    float lifetime = 0.0f;
    bool has_hit = false;
    StringName shooter_name;

protected:
    static void _bind_methods();

public:
    void _ready() override;
    void _physics_process(double delta) override;
    void on_body_entered(Node3D *body);

    void set_speed(float p_speed);
    float get_speed() const;
    void set_damage(float p_damage);
    float get_damage() const;
    void set_direction(Vector3 p_dir);
    Vector3 get_direction() const;
    void set_shooter_name(StringName p_name);
    StringName get_shooter_name() const;
};

}

#endif