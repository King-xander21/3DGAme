#ifndef BULLET_H
#define BULLET_H

#include <godot_cpp/classes/area3d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/box_shape3d.hpp>
#include <godot_cpp/classes/engine.hpp>

namespace godot {

class Bullet : public Area3D {
    GDCLASS(Bullet, Area3D)

private:
    float speed = 50.0f;
    float damage = 12.0f;
    float max_lifetime = 2.0f;
    float max_distance = 500.0f;

    Vector3 direction = Vector3(0, 0, -1);
    Vector3 spawn_position = Vector3();
    float lifetime = 0.0f;
    float traveled = 0.0f;
    bool has_hit = false;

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
};

}

#endif