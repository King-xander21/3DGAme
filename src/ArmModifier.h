#ifndef ARM_MODIFIER_H
#define ARM_MODIFIER_H

#include <godot_cpp/classes/skeleton_modifier3d.hpp>
#include <godot_cpp/classes/skeleton3d.hpp>

namespace godot {

class ArmModifier : public SkeletonModifier3D {
	GDCLASS(ArmModifier, SkeletonModifier3D)

private:
	float cam_pitch = 0.0f;
	int left_shoulder_idx = -1;
	int right_shoulder_idx = -1;
	int right_upper_arm_idx = -1;
	int head_idx = -1;

protected:
	static void _bind_methods();

public:
	// We will call this from Player.cpp to pass the pitch
	void set_cam_pitch(float p_pitch) { cam_pitch = p_pitch; }

	// This is the magic function that runs AFTER the AnimationTree
	virtual void _process_modification() override;
};

}

#endif