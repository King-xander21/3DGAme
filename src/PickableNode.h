#ifndef PICKABLE_NODE_H
#define PICKABLE_NODE_H

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/area3d.hpp>

namespace godot {
	class PickableNode : public Node3D {
		GDCLASS(PickableNode, Node3D)
	private:
		Ref<PackedScene> model_scene;
		Node3D* spawned_instance = nullptr;
		bool picked_up = false; 
		Area3D* damage_area = nullptr;
		bool damage_enabled = false;
		 
	protected:
		static void _bind_methods();

	public:
		void _ready() override; 
		void spawn_model();
		void setup_damage_area();
		void _physics_process(double delta) override;

		void set_model_scene(const Ref<PackedScene> p_scene) { model_scene = p_scene; }
		Ref<PackedScene> get_model_scene() const { return model_scene; }
		void set_picked_up(bool p_state) { picked_up = p_state; }
		
		void enable_damage();
		void disable_damage();
		void _on_damage_body_entered(Node3D* body);
		
		Area3D* PickbleArea = nullptr;
	};
}
#endif