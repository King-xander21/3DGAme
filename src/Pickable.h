#ifndef PICKABLE_H
#define PICKABLE_H

#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/classes/packed_scene.hpp>


namespace godot 
{
	class Pickable: public Resource {
        GDCLASS(Pickable, Resource)

    private:
        String item_name;
        Ref<PackedScene> model_scene; // The 3D model to spawn
        bool is_two_handed = false;

    protected:
        static void _bind_methods();

    public:
        // Getters and Setters for the Editor
        void set_item_name(const String p_name) { item_name = p_name; }
        String get_item_name() const { return item_name; }
        
        void set_model_scene(const Ref<PackedScene> p_scene) { model_scene = p_scene; }
        Ref<PackedScene> get_model_scene() const { return model_scene; }
    };
}

#endif