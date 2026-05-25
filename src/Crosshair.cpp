#include "Crosshair.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/vector2.hpp>

using namespace godot;

void Crosshair::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_length", "length"), &Crosshair::set_length);
	ClassDB::bind_method(D_METHOD("get_length"), &Crosshair::get_length);
	ClassDB::bind_method(D_METHOD("set_thickness", "thickness"), &Crosshair::set_thickness);
	ClassDB::bind_method(D_METHOD("get_thickness"), &Crosshair::get_thickness);
	ClassDB::bind_method(D_METHOD("set_gap", "gap"), &Crosshair::set_gap);
	ClassDB::bind_method(D_METHOD("get_gap"), &Crosshair::get_gap);
	ClassDB::bind_method(D_METHOD("set_color", "color"), &Crosshair::set_color);
	ClassDB::bind_method(D_METHOD("get_color"), &Crosshair::get_color);
	
	ClassDB::bind_method(D_METHOD("get_aim"), &Crosshair::get_aim);
	ClassDB::bind_method(D_METHOD("set_aim", "value"), &Crosshair::set_aim);
	
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "length"), "set_length", "get_length");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "thickness"), "set_thickness", "get_thickness");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "gap"), "set_gap", "get_gap");
	ADD_PROPERTY(PropertyInfo(Variant::COLOR, "color"), "set_color", "get_color");
}

void Crosshair::_ready() {
	// Anchor to center of screen
	set_anchors_preset(PRESET_CENTER);
	set_custom_minimum_size(Vector2(64, 64));
}

void Crosshair::_draw() {
	Vector2 center = get_size() / 2.0f;

	if (aiming)
	{
		// Horizontal left
	draw_line(
		Vector2(center.x - gap - length, center.y),
		Vector2(center.x - gap, center.y),
		color,
		thickness
	);
	// Horizontal right
	draw_line(
		Vector2(center.x + gap, center.y),
		Vector2(center.x + gap + length, center.y),
		color,
		thickness
	);
	// Vertical top
	draw_line(
		Vector2(center.x, center.y - gap - length),
		Vector2(center.x, center.y - gap),
		color,
		thickness
	);
	// Vertical bottom
	draw_line(
		Vector2(center.x, center.y + gap),
		Vector2(center.x, center.y + gap + length),
		color,
		thickness
	);
	}
	
}

void Crosshair::set_length(float p_length) 
{
	 length = p_length; queue_redraw(); 
}
float Crosshair::get_length() const 
{
	 return length; 
}
void Crosshair::set_thickness(float p_thickness) 
{
	 thickness = p_thickness; queue_redraw();
}
float Crosshair::get_thickness() const 
{
	 return thickness;
}
void Crosshair::set_gap(float p_gap)
{
	 gap = p_gap; queue_redraw(); 
}
float Crosshair::get_gap() const 
{
	 return gap; 
}
void Crosshair::set_color(Color p_color) 
{
	 color = p_color; queue_redraw(); 
}
Color Crosshair::get_color() const 
{
	 return color; 
}

void Crosshair::set_aim(bool value)
{
	aiming = value;
	queue_redraw();
}

bool Crosshair::get_aim()
{
	return aiming;
}