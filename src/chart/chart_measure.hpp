#pragma once

#include <vector>

#include "bpm_change.hpp"
#include "note_line.hpp"
#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/array.hpp>

class ChartMeasure : public godot::RefCounted {
	GDCLASS(ChartMeasure, godot::RefCounted)
private:
	std::vector<godot::Ref<NoteLine>> _note_lines;
	std::vector<BpmChange> _bpm_changes;

	double get_bpm_at_line(int line_ind) const;

protected:
	static void _bind_methods();

public:
	godot::Array get_note_lines() const;
	godot::Array get_bpm_changes() const;
	const std::vector<godot::Ref<NoteLine>> &note_lines() const {
		return _note_lines;
	}
	int64_t get_size() const;
	auto size() const {
		return _note_lines.size();
	}

	void add_note_line(godot::String line);
	void add_bpm_change(double line_ind, double bpm);
	// gets the time between this line and the next
	double get_line_time(double line_ind);
};
