#include "chart_measure.hpp"

#include <godot_cpp/core/class_db.hpp>

void ChartMeasure::_bind_methods() {
	godot::ClassDB::bind_method(godot::D_METHOD("get_note_lines"), &ChartMeasure::get_note_lines);
	godot::ClassDB::bind_method(godot::D_METHOD("get_size"), &ChartMeasure::get_size);
	godot::ClassDB::bind_method(godot::D_METHOD("add_note_line", "line"), &ChartMeasure::add_note_line);
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::ARRAY, "note_lines"), "", "get_note_lines");
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::INT, "size"), "", "get_size");
}

godot::Array ChartMeasure::get_note_lines() const {
	godot::Array result;
	for (const godot::Ref<NoteLine> &line : _note_lines)
		result.append(line);
	return result;
}

int64_t ChartMeasure::get_size() const {
	return static_cast<int64_t>(_note_lines.size());
}

void ChartMeasure::add_note_line(godot::String line) {
	godot::Ref<NoteLine> note_line = memnew(NoteLine(line));
	_note_lines.push_back(note_line);
}
