#pragma once

#include <vector>

#include "note_line.hpp"
#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/array.hpp>

class ChartMeasure : public godot::RefCounted {
	GDCLASS(ChartMeasure, godot::RefCounted)
private:
	std::vector<godot::Ref<NoteLine>> _note_lines;

protected:
	static void _bind_methods();

public:
	godot::Array get_note_lines() const;
	const std::vector<godot::Ref<NoteLine>> &note_lines() const {
		return _note_lines;
	}
	int64_t get_size() const;
	auto size() const {
		return _note_lines.size();
	}

	void add_note_line(godot::String line);
	void add_bpm_change(float line_ind, float bpm);
};
