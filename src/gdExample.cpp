#include "gdExample.h"
#include <godot_cpp/core/class_db.hpp>
#include <cmath>  // for sin, cos

using namespace godot;

// Register methods and properties that Godot should know about
void GDExample::_bind_methods() {
    // We'll add methods/properties here later if needed
}

GDExample::GDExample() {
    // Constructor - initialize variables
    time_passed = 0.0;
}

GDExample::~GDExample() {
    // Destructor - cleanup if needed
}

// Called every frame - 'delta' is the time elapsed since the previous frame
void GDExample::_process(double delta) {
    time_passed += delta;

    // Example: Move sprite in a figure-8 pattern
    Vector2 new_position = Vector2(
        10.0 + (10.0 * sin(time_passed * 2.0)),
        10.0 + (10.0 * cos(time_passed * 1.5))
    );

    set_position(new_position);
}