#ifndef GUN_PICKABLE_H
#define GUN_PICKABLE_H

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/area3d.hpp>

namespace godot {
	class GunPickable : public Node3D {
		GDCLASS(GunPickable, Node3D)
	private:
		Ref<PackedScene> model_scene; // Directly hold the .tscn
		Node3D* spawned_instance = nullptr;
		bool picked_up = false; 
		
	protected:
		static void _bind_methods();

	public:
		void _ready() override; 
		void spawn_model();
		void _physics_process(double delta) override;
		//void _on_area_entered(Area3D* other_area);

		// Updated Getters/Setters
		void set_model_scene(const Ref<PackedScene> p_scene) { model_scene = p_scene; }
		Ref<PackedScene> get_model_scene() const { return model_scene; }
		void set_picked_up(bool p_state)
		{
			picked_up = p_state;
		}
		
		Area3D* PickbleArea = nullptr;
	};
}
#endif