#ifndef CROSSHAIR_H
#define CROSSHAIR_H

#include <godot_cpp/classes/control.hpp>

namespace godot {

class Crosshair : public Control {
	GDCLASS(Crosshair, Control)

private:
	float length = 16.0f;
	float thickness = 2.0f;
	float gap = 4.0f;
	Color color = Color(1, 1, 1, 0.9);
	bool aiming = false;

protected:
	static void _bind_methods();

public:
	void _draw() override;
	void _ready() override;

	void set_length(float p_length);
	float get_length() const;
	void set_thickness(float p_thickness);
	float get_thickness() const;
	void set_gap(float p_gap);
	float get_gap() const;
	void set_color(Color p_color);
	Color get_color() const;
	
	bool get_aim();
	void set_aim(bool value);
};

}

#endif