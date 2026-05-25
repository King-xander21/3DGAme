#include "register_types.h"

#include "gdExample.h"
//#include "Animation.h"
//#include "Projectile.h"
#include "Player3D.h"
#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>
#include "ArmModifier.h"
#include "Pickable.h"
#include "PickableNode.h"
#include "GunPickable.h"
#include "Crosshair.h"
#include "Bullet.h"
#include "Enemy.h"
#include "EnemyProjectile.h"

//#include "Enemy.h"

using namespace godot;

// Called when the extension is initialized at a specific level
void initialize_example_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}

	// Register your class with Godot
	ClassDB::register_class<GDExample>();
	ClassDB::register_class<Player>();
	ClassDB::register_class<ArmModifier>();
	ClassDB::register_class<Pickable>();	
	ClassDB::register_class<PickableNode>();
	ClassDB::register_class<GunPickable>();
	ClassDB::register_class<Crosshair>();
	ClassDB::register_class<Bullet>();
	ClassDB::register_class<Enemy>();
	ClassDB::register_class<EnemyProjectile>();
	// ClassDB::register_class<GDPlayer2d>();
	// ClassDB::register_class<Projectile2D>();
	// ClassDB::register_class<Enemy>();
}

// Called when the extension is uninitialized
void uninitialize_example_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
}

// The entry point that Godot calls to initialize the extension
extern "C" {
GDExtensionBool GDE_EXPORT example_library_init(
	GDExtensionInterfaceGetProcAddress p_get_proc_address,
	GDExtensionClassLibraryPtr p_library,
	GDExtensionInitialization *r_initialization
) {
	// Create initialization object
	godot::GDExtensionBinding::InitObject init_obj(
		p_get_proc_address, 
		p_library, 
		r_initialization
	);

	// Register your initialization/deinitialization callbacks
	init_obj.register_initializer(initialize_example_module);
	init_obj.register_terminator(uninitialize_example_module);
	
	// Set minimum initialization level
	init_obj.set_minimum_library_initialization_level(
		MODULE_INITIALIZATION_LEVEL_SCENE
	);

	return init_obj.init();
}
}