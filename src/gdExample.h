#ifndef GDEXAMPLE_H
#define GDEXAMPLE_H

#include <godot_cpp/classes/sprite2d.hpp>

namespace godot {

class GDExample : public Sprite2D {
    // This macro sets up the class inheritance and registration
    GDCLASS(GDExample, Sprite2D)

private:
    double time_passed;

protected:
    // Declare the static method binding function
    static void _bind_methods();

public:
    GDExample();
    ~GDExample();

    // Override the _process function (called every frame)
    void _process(double delta) override;
};

}

#endif