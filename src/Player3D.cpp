#include "Player3D.h"
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/animation_tree.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/classes/animation_player.hpp>
#include <godot_cpp/classes/bone_attachment3d.hpp>
//#include <godot_cpp/utility_functions.hpp>

void Player::_bind_methods() {
	ClassDB::bind_method(D_METHOD("on_animation_finished", "anim_name"), &Player::on_animation_finished);
	ClassDB::bind_method(D_METHOD("_on_area_entered", "other_area"), &Player::_on_area_entered);
	ClassDB::bind_method(D_METHOD("_on_area_exited", "other_area"), &Player::_on_area_exited);
	
	ClassDB::bind_method(D_METHOD("set_bullet_scene", "scene"), &Player::set_bullet_scene);
	ClassDB::bind_method(D_METHOD("get_bullet_scene"), &Player::get_bullet_scene);
	
	ClassDB::bind_method(D_METHOD("enable_sword_damage"), &Player::enable_sword_damage);
	ClassDB::bind_method(D_METHOD("disable_sword_damage"), &Player::disable_sword_damage);

	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "bullet_scene", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"), "set_bullet_scene", "get_bullet_scene");
}

void Player::_on_area_entered(Area3D* other_area) {
	PickableNode* pickable = Object::cast_to<PickableNode>(other_area->get_parent());
	GunPickable* gunpickable = Object::cast_to<GunPickable>(other_area->get_parent());
	
	if (pickable) {
		current_pickable = pickable;
		UtilityFunctions::print("Pickable object in range!");
	}
	else if(gunpickable) {
		current_gun_pickable = gunpickable;
		UtilityFunctions::print("Gun Pickable object in range!");
	}
}

void Player::enable_sword_damage() {
	if (current_pickable) {
		current_pickable->enable_damage();
	}
}

void Player::disable_sword_damage() {
	if (current_pickable) {
		current_pickable->disable_damage();
	}
}

void Player::_on_area_exited(Area3D* other_area) {
	PickableNode* pickable = Object::cast_to<PickableNode>(other_area->get_parent());
	GunPickable *gunpickable = Object::cast_to<GunPickable>(other_area->get_parent());
	
	if (pickable && current_pickable == pickable) {
		current_pickable = nullptr;
		UtilityFunctions::print("Pickable object out of range.");
	}
	else if (gunpickable && current_gun_pickable == gunpickable) {
		current_gun_pickable = nullptr;
		UtilityFunctions::print("Gun Pickable object out of range.");
	}
}

void Player::_ready() {
	// Try to find crosshair — ADJUST THIS PATH to match your scene tree
	crosshair = get_node<Crosshair>("Visuals/Animation2/GeneralSkeleton/BoneAttachment3D/CanvasLayer/Crosshair");
	if (!crosshair) {
		UtilityFunctions::print("Warning: Crosshair not found at expected path. Check your scene tree.");
	}
	
	PickupArea = get_node<Area3D>("PickupArea");
	PickupArea->connect("area_entered", Callable(this, "_on_area_entered"));
	PickupArea->connect("area_exited", Callable(this, "_on_area_exited"));
	
	arm_modifier = get_node<ArmModifier>("Visuals/Animation2/GeneralSkeleton/ArmModifier");

	if (!Engine::get_singleton()->is_editor_hint()) {
		Input::get_singleton()->set_mouse_mode(Input::MOUSE_MODE_CAPTURED);
	}

	Camera_Mount = get_node<Node3D>("Camera_handle");
	anim_tree = get_node<AnimationTree>("AnimationTree");
	speed = 3.0f;
	camera = get_node<Camera3D>("Camera_handle/Camera3D");
	animationPlayer = get_node<AnimationPlayer>("AnimationPlayer");
	
	animationPlayer->connect("animation_finished", Callable(this, "on_animation_finished"));
	
	hand_node = get_node<Node3D>("Visuals/Animation2/GeneralSkeleton/BoneAttachment3D");
	BoneAttachment3D *attatchment = get_node<BoneAttachment3D>("Visuals/Animation2/GeneralSkeleton/BoneAttachment3D");
	if (!hand_node) {
		UtilityFunctions::print("Warning: BoneAttachment3D not found at path!");
	}
	
	if (attatchment) {
		attatchment->set_bone_name("RightIndexProximal");
		hand_node = attatchment;
	} else {
		UtilityFunctions::print("Warning: BoneAttachment3D not found!");
	}
}

void Player::check_for_pickup() {
	if (!hand_node) return;

	TypedArray<Area3D> overlapping = PickupArea->get_overlapping_areas();
	
	for (int i = 0; i < overlapping.size(); i++) {
		Area3D* area = Object::cast_to<Area3D>(overlapping[i]);
		if (!area) continue;

		PickableNode* pickable = Object::cast_to<PickableNode>(area->get_parent());
		GunPickable* gunpickable = Object::cast_to<GunPickable>(area->get_parent());
		
		if (pickable) {
			pickable->reparent(hand_node, false);
			pickable->set_position(Vector3(0.201f, 0.044f, 0.046));
			pickable->set_rotation_degrees(Vector3(0.0f, 0.0f, 0.0f));
			pickable->set_scale(Vector3(0.585f, 0.585f, 0.585f));
			pickable->set_picked_up(true);
			current_pickable = pickable;
			
			area->set_deferred("monitoring", false);
			area->set_deferred("monitorable", false);
			return; 
		}
		
		if (gunpickable) {
			gunpickable->reparent(hand_node, false);
			gunpickable->set_scale(Vector3(1.0f, 1.0f, 1.0f));
			gunpickable->set_position(Vector3(0.014f, 0.031f, 0.016f));
			gunpickable->set_rotation_degrees(Vector3(-12.6f, -1.7f, -90.6f));
			gunpickable->set_picked_up(true);
			current_gun_pickable = gunpickable;
			equiped_gun = gunpickable;
			is_gun_equipped = true;
			
			area->set_deferred("monitoring", false);
			area->set_deferred("monitorable", false);
			return; 
		}
	}
}

void Player::fire_bullet() {
	if (!bullet_scene.is_valid()) {
		UtilityFunctions::print("ERROR: Bullet scene not assigned!");
		return;
	}
	
	Bullet *bullet = Object::cast_to<Bullet>(bullet_scene->instantiate());
	if (!bullet) return;
	
	Vector3 dir = -camera->get_global_transform().basis.get_column(2);
	Vector3 spawn_pos;
	
	if (equiped_gun) {
		Node3D *muzzle = equiped_gun->get_node<Node3D>("Muzzle");
		if (muzzle) {
			spawn_pos = muzzle->get_global_position();
		} else {
			spawn_pos = equiped_gun->get_global_position();
			UtilityFunctions::print("Warning: No Muzzle marker found on gun");
		}
	} else {
		spawn_pos = camera->get_global_position() + dir * 1.5f;
	}
	
	get_tree()->get_current_scene()->add_child(bullet);
	bullet->set_global_position(spawn_pos);
	bullet->set_direction(dir);
}

void Player::on_animation_finished(String anim_name) {
	if (anim_name == "main/Sword_Regular_B") {
		animationPlayer->play("main/Sword_Regular_B_Rec");
		is_attacking = false;
		attack_timer = 0.0f;
		if (anim_tree) anim_tree->set_active(true);	
	} 
	else if (anim_name == "main/Sword_Regular_B_Rec" || anim_name == "main/Sword_Regular_C" || anim_name == "main/Sword_Regular_A") {
		is_attacking = false;
		attack_timer = 0.0f;
		if (anim_tree) anim_tree->set_active(true);
	}
}

void Player::_input(const Ref<InputEvent> &event) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
 
	Ref<InputEventMouseMotion> mouse_motion = event;

	if (mouse_motion.is_valid() && Camera_Mount) {
		Vector3 rot = Camera_Mount->get_rotation();
		rot.y -= mouse_motion->get_relative().x * mouse_sensitivity;
		rot.x -= mouse_motion->get_relative().y * mouse_sensitivity;
		rot.x = Math::clamp(rot.x, Math::deg_to_rad(-40.0f), Math::deg_to_rad(40.0f));
		Camera_Mount->set_rotation(rot);
	}
}

void Player::_physics_process(double delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	
	Input *input = Input::get_singleton();
	Vector3 velocity = get_velocity();

	// --- INPUT CHECKS (do these first so state is correct for everything below) ---
	if (input->is_action_just_pressed("Pickup")) {
		check_for_pickup();
	}
	
	// Aim state
	if (input->is_action_pressed("Aim")) {
		is_aiming = true;
		target_aim_weight = 1.0f;
	} else {
		is_aiming = false;
		target_aim_weight = 0.0f;
	}
	
	// Fire
	if (input->is_action_just_pressed("Combo") && is_aiming && is_gun_equipped) {
		fire_bullet();
	}
	
	// Sync crosshair immediately
	if (crosshair) {
		crosshair->set_aim(is_aiming);
	}
	
	// Detect Landing
	bool landing_this_frame = is_on_floor() && was_in_air;

	if (!is_on_floor()) {
		velocity.y -= 9.8f * (float)delta;
		was_in_air = true; 
	} else {
		velocity.y = -0.1f;

		if (land_anim_timer <= 0.0f && input->is_action_just_pressed("Jump")) {
			velocity.y = 10.0f;
			was_in_air = true;  
		}
	}

	if (slide_timer > 0.0f) {
		slide_timer -= (float)delta;
		if (slide_timer <= 0.0f) {
			is_sliding = false;
		}
	}

	if (is_on_floor() && input->is_action_just_pressed("Jump")) {
		velocity.y = 10.0f;
		was_in_air = true;

		if (is_sliding) {
			is_sliding = false;
			slide_timer = 0.0f;
		}
	}

	Vector2 input_dir = input->get_vector("Left", "Right", "Forward", "Back");
	Vector3 direction = Vector3(input_dir.x, 0, input_dir.y);

	if (Camera_Mount) {
		Basis cam_basis = Camera_Mount->get_global_transform().basis;
		Vector3 right = cam_basis.get_column(0);
		Vector3 forward = cam_basis.get_column(2);
		right.y = 0;
		forward.y = 0;
		right.normalize();
		forward.normalize();
		direction = (right * input_dir.x) + (forward * input_dir.y);
	}

	if (direction.length() > 0.001) {
		direction.normalize();
		velocity.x = direction.x * speed;
		velocity.z = direction.z * speed;

		Node3D *visuals_node = get_node<Node3D>("Visuals");
		if (visuals_node && Camera_Mount) {
			Quaternion target_quat;

			if (is_aiming) {
				Vector3 cam_rot = Camera_Mount->get_rotation();
				target_quat = Quaternion(Vector3(0,1,0), cam_rot.y + Math_PI);
			} else {
				Vector3 target_pos = get_global_position() - direction;
				Transform3D target_transform = visuals_node->get_global_transform().looking_at(target_pos, Vector3(0, 1, 0));
				target_quat = target_transform.get_basis().get_quaternion();
			}

			float rotation_speed = 10.0f;
			Quaternion current_quat = visuals_node->get_quaternion();
			Quaternion next_quat = current_quat.slerp(target_quat, rotation_speed * delta);
			visuals_node->set_quaternion(next_quat);
		}
	} else {
		velocity.x = 0;
		velocity.z = 0;
	}
	
	if (is_aiming && direction.length() <= 0.001) {
		Node3D *visuals_node = get_node<Node3D>("Visuals");
		if (visuals_node && Camera_Mount) {
			Vector3 cam_rot = Camera_Mount->get_rotation();
			Quaternion target_quat = Quaternion(Vector3(0, 1, 0), cam_rot.y + Math_PI);
			float rotation_speed = 10.0f;
			Quaternion current_quat = visuals_node->get_quaternion();
			Quaternion next_quat = current_quat.slerp(target_quat, rotation_speed * delta);
			visuals_node->set_quaternion(next_quat);
		}
	}

	// Arm modifier (pitch) — crosshair already synced above
	if (is_aiming && arm_modifier) {
		float pitch = Camera_Mount->get_rotation().x;
		arm_modifier->set_cam_pitch(pitch);
	} else if (arm_modifier) {
		arm_modifier->set_cam_pitch(0.0f);
	}

	if (is_on_floor() && is_running && input->is_action_just_pressed("Crouch") && !is_sliding) {
		is_sliding = true;
		is_running = false;
		slide_timer = 1.0f;
	}

	if (is_sliding) {
		float target_pitch = Math::deg_to_rad(20.0f); 
		Vector3 current_rot = Camera_Mount->get_rotation();
		float lerp_speed = 5.0f;
		current_rot.x = Math::lerp_angle(current_rot.x, target_pitch, lerp_speed * (float)delta);
		Camera_Mount->set_rotation(current_rot);

		float cam_target_pitch = Math::deg_to_rad(-25.0f); 
		Vector3 current_cam_rot = camera->get_rotation();
		float cam_lerp_speed = 5.0f;
		current_cam_rot.x = Math::lerp_angle(current_cam_rot.x, cam_target_pitch, cam_lerp_speed * (float)delta);
		camera->set_rotation(current_cam_rot);
	} else {
		float lerp_speed = 5.0f;
		Vector3 current_cam_rot = camera->get_rotation();
		if (current_cam_rot.x != 0.0f) {
			current_cam_rot.x = Math::lerp_angle(current_cam_rot.x, 0.0f, lerp_speed * (float)delta);
			camera->set_rotation(current_cam_rot);
		}
	}

	if (is_sliding) {
		velocity.x = direction.x * 12.0f; 
		velocity.z = direction.z * 12.0f;
	} else if (direction.length() > 0.001) {
		velocity.x = direction.x * speed;
		velocity.z = direction.z * speed;
	} else {
		velocity.x = 0;
		velocity.z = 0;
	}

	if (input->is_action_just_pressed("Combo") && is_on_floor() && !is_sliding && !is_aiming) {
		if (is_attacking) {
			combo_count++;
			if (combo_count > 2) combo_count = 0;
		} else {
			is_attacking = true; 
			combo_count = 0;
		}

		attack_timer = 0.8f;

		if(animationPlayer) {
			if (anim_tree) anim_tree->set_active(false);

			if (combo_count == 0) animationPlayer->play("main/Sword_Regular_A");
			else if (combo_count == 1) animationPlayer->play("main/Sword_Regular_B");
			else if (combo_count == 2) animationPlayer->play("main/Sword_Regular_C");
		}
	}

	if (attack_timer > 0.0f) {
		attack_timer -= (float)delta;
		if (attack_timer <= 0.0f) {
			is_attacking = false;
			combo_count = 0;
			anim_idle_timer = 0.25f;

			if (animationPlayer) {
				animationPlayer->play("main/Idle", 0.3f);
				if (anim_tree) anim_tree->set_active(true);
			}
		}
	}

	if (anim_idle_timer > 0.0f) {
		anim_idle_timer -= (float)delta;
		if (anim_idle_timer <= 0.0f) {
			if(animationPlayer) {
				animationPlayer->stop();
			}
		}
	}

	if (is_attacking) {
		velocity.x *= 0.2f;
		velocity.z *= 0.2f;
	}

	if (current_pickable) {
		Vector3 rotation = current_pickable->get_rotation();
		float rotation_speed = 2.0f;

		if (input->is_action_pressed("Up")) {
			rotation.x += rotation_speed * delta;
		}
		if (input->is_action_pressed("Left_arr")) {
			rotation.y += rotation_speed * delta;
		}
		if (input->is_action_pressed("Right_arr")) {
			rotation.z += rotation_speed * delta;
		}

		current_pickable->set_rotation(rotation);
	}
	
	if (anim_tree && anim_tree->is_active()) {
		Vector2 horizontal_vel = Vector2(velocity.x, velocity.z);
		Vector2 target_blend;

		if (is_sliding) {
			target_blend = Vector2(0.208f, 0.987f);
		}
		else if (landing_this_frame || land_anim_timer > 0.0f) {
			if (landing_this_frame) { land_anim_timer = 0.1f; was_in_air = false; }
			target_blend = Vector2(0.298f, -0.493f);
			land_anim_timer -= (float)delta;
		}
		else if (!is_on_floor()) {
			target_blend = (velocity.y > 0.0f) ? Vector2(0.0f, -0.72f) : Vector2(0.3f, 0.0f);
			was_in_air = true;
		}
		else if (horizontal_vel.length() > 0.1f) {
			if (input->is_action_pressed("Run")) {
				target_blend = Vector2(0.0f, 1.0f);
				speed = 10.0f;
				is_running = true;
			} else {
				target_blend = Vector2(-1.0f, 0.0f);
				speed = 3.0f;
				is_running = false;
			}
		}
		else {
			target_blend = Vector2(0.0f, 0.0f);
			is_running = false;
		}

		float lerp_speed = 20.0f;
		current_blend_val = current_blend_val.lerp(target_blend, lerp_speed * (float)delta);
		anim_tree->set("parameters/BlendSpace2D/blend_position", current_blend_val);

		// Camera position lerp (aim vs default)
		Vector3 target_cam_pos = is_aiming ? cam_aim_pos : cam_def_pos;
		Vector3 current_cam_pos = camera->get_position();
		float cam_lerp_speed = 5.0f;
		current_cam_pos.x = Math::lerp(current_cam_pos.x, target_cam_pos.x, cam_lerp_speed * (float)delta);
		current_cam_pos.y = Math::lerp(current_cam_pos.y, target_cam_pos.y, cam_lerp_speed * (float)delta);
		current_cam_pos.z = Math::lerp(current_cam_pos.z, target_cam_pos.z, cam_lerp_speed * (float)delta);
		camera->set_position(current_cam_pos);
		
		current_aim_weight = Math::lerp(current_aim_weight, target_aim_weight, 10.0f * (float)delta);
		anim_tree->set("parameters/Blend2/blend_amount", current_aim_weight);
	}   
	
	set_velocity(velocity);
	move_and_slide();
}

void Player::set_bullet_scene(Ref<PackedScene> p_scene) { bullet_scene = p_scene; }
Ref<PackedScene> Player::get_bullet_scene() const { return bullet_scene; }