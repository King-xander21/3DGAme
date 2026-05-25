#include "ArmModifier.h"
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void ArmModifier::_bind_methods() {}

void ArmModifier::_process_modification() {
	Skeleton3D *skeleton = get_skeleton();
	if (!skeleton) return;

	// Cache bone indices if we haven't yet
	if (left_shoulder_idx == -1) left_shoulder_idx = skeleton->find_bone("LeftShoulder");
	if (right_shoulder_idx == -1) right_shoulder_idx = skeleton->find_bone("RightShoulder");
	if (right_upper_arm_idx == -1) right_upper_arm_idx = skeleton->find_bone("RightUpperArm");
	if (head_idx == -1) head_idx = skeleton->find_bone("Head");
	// if (left_shoulder_idx != -1 /*&& right_shoulder_idx != -1*/) {
	// 	//UtilityFunctions::print("left_shoulder index: ", left_shoulder_idx);
		
	// 	// UtilityFunctions::print("right_shoulder index: ", right_shoulder_idx);
	// 	// Create the pitch rotation
	// 	// Check if you need Vector3(1,0,0) or (0,0,1) based on your model roll
	// 	Quaternion arm_rot = Quaternion(Vector3(0, 1, 0), cam_pitch);

	// 	// Get the current rotation from the animation (walk/idle)
	// 	Quaternion left_current = skeleton->get_bone_pose_rotation(left_shoulder_idx);
	// 	UtilityFunctions::print("left current ", left_current);
	// 	//Quaternion right_current = skeleton->get_bone_pose_rotation(right_shoulder_idx);

	// 	// Multiply them to LAYER the aim on top of the walk
	// 	skeleton->set_bone_pose_rotation(left_shoulder_idx, left_current * arm_rot);
	// 	UtilityFunctions::print("arm rotation ", arm_rot);
	// 	//skeleton->set_bone_pose_rotation(right_shoulder_idx, right_current * arm_rot);
	// }
	
	if (left_shoulder_idx != -1 && right_shoulder_idx != 1)
	{
		Quaternion arm_rot = Quaternion(Vector3(0,1,0), cam_pitch);
		Quaternion left_arm_rot = Quaternion(Vector3(0,1,0), -cam_pitch);
		Quaternion head_rot = Quaternion(Vector3(1,0,0), -cam_pitch);
		// UtilityFunctions::print("right upper arm index: ", right_upper_arm_idx);
		Quaternion left_arm_current = skeleton->get_bone_pose_rotation(left_shoulder_idx);
		Quaternion right_arm_current = skeleton->get_bone_pose_rotation(right_shoulder_idx);
		Quaternion head_current = skeleton->get_bone_pose_rotation(head_idx);
		skeleton->set_bone_pose_rotation(left_shoulder_idx, left_arm_current * left_arm_rot);
		skeleton->set_bone_pose_rotation(right_shoulder_idx, right_arm_current * arm_rot);
		skeleton->set_bone_pose_rotation(head_idx, head_current * head_rot);
	}
}