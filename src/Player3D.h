#ifndef PLAYER3D_H
#define PLAYER3D_H

#include <godot_cpp/classes/character_body3d.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/input_event_mouse_motion.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/animation_tree.hpp>
#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/classes/animation_player.hpp>
#include <godot_cpp/classes/skeleton3d.hpp>
#include <godot_cpp/classes/area3d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include "ArmModifier.h"
#include "PickableNode.h"
#include "GunPickable.h"
#include "Crosshair.h"
#include "Bullet.h"

using namespace godot;

class Player : public CharacterBody3D {
	GDCLASS(Player, CharacterBody3D);

private:
	Node3D *Camera_Mount = nullptr;
	float mouse_sensitivity = 0.003f;
	float speed = 0.0f;
	AnimationTree *anim_tree = nullptr;
	Vector2 current_blend_val = Vector2(0.0f, 0.0f);
	Vector2 target_blend = Vector2(0.0f, 0.0f);
	bool was_in_air = false;
	float land_anim_timer = 0.0f;
	float slide_timer = 0.0f;
	bool is_running = false;
	bool is_sliding = false;
	bool is_attacking = false; 
	float attack_timer = 0.0f; 
	int combo_count = 0;
	float anim_idle_timer = 0.0f;
	float target_aim_weight = 0.0f;
	float current_aim_weight = 0.0f;
	bool is_aiming = false;
	bool is_gun_equipped = false;

	Camera3D *camera = nullptr;
	Vector3 Cam_Pos = Vector3(0.0f, 0.0f, 0.0f);
	float FOV = 75.0f;
	Vector3 cam_handle_rotation = Vector3(0.0f, 180.0f, 0.0f);
	Vector3 cam_rotation = Vector3(0.0f, 0.0f, 0.0f);
	Vector3 cam_aim_pos = Vector3(0.309f, 0.116f, 0.545f);
	Vector3 cam_def_pos = Vector3(0.0f, 0.0f, 1.605f);
	Vector3 cam_aim_rot = Vector3(0.0f, -12.2f, 0.0f);
	Vector3 cam_def_rot = Vector3(0.0f, 0.0f, 0.0f);

	AnimationPlayer *animationPlayer = nullptr;
	Skeleton3D *skeleton = nullptr;
	ArmModifier *arm_modifier;
	Area3D *PickupArea = nullptr;
	PickableNode* current_pickable = nullptr;
	GunPickable *current_gun_pickable = nullptr;
	GunPickable *equiped_gun = nullptr; 
	Node3D *hand_node = nullptr;
	
	Crosshair *crosshair = nullptr;
	int left_shoulder_idx = -1;
	int right_shoulder_idx = -1;

	float aim_pitch = 0.0f;
	
	Ref<PackedScene> bullet_scene;

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _input(const Ref<InputEvent> &event) override;
	void _physics_process(double delta) override;
	void _on_area_entered(Area3D* other_area);
	void _on_area_exited(Area3D* other_area);
	void check_for_pickup();
	void fire_bullet();
	void on_animation_finished(String anim_name);
	void enable_sword_damage();
	void disable_sword_damage();
	
	void set_bullet_scene(Ref<PackedScene> p_scene);
	Ref<PackedScene> get_bullet_scene() const;
};

#endif