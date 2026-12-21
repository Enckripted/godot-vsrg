#include "chart_measure.hpp"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/dictionary.hpp>

void ChartMeasure::_bind_methods() {
	godot::ClassDB::bind_method(godot::D_METHOD("get_note_lines"), &ChartMeasure::get_note_lines);
	godot::ClassDB::bind_method(godot::D_METHOD("get_bpm_changes"), &ChartMeasure::get_bpm_changes);
	godot::ClassDB::bind_method(godot::D_METHOD("get_size"), &ChartMeasure::get_size);
	godot::ClassDB::bind_method(godot::D_METHOD("add_note_line", "line"), &ChartMeasure::add_note_line);
	godot::ClassDB::bind_method(godot::D_METHOD("add_bpm_change", "line_ind", "bpm"), &ChartMeasure::add_bpm_change);
	godot::ClassDB::bind_method(godot::D_METHOD("get_line_time", "line_ind"), &ChartMeasure::get_line_time);
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::ARRAY, "note_lines"), "", "get_note_lines");
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::ARRAY, "bpm_changes"), "", "get_bpm_changes");
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::INT, "size"), "", "get_size");
}

godot::Array ChartMeasure::get_note_lines() const {
	godot::Array result;
	for (const godot::Ref<NoteLine> &line : _note_lines)
		result.append(line);
	return result;
}

godot::Array ChartMeasure::get_bpm_changes() const {
	godot::Array result;
	for (const BpmChange &change : _bpm_changes) {
		godot::Dictionary entry;
		entry["beat"] = change.beat;
		entry["bpm"] = change.bpm;
		result.append(entry);
	}
	return result;
}

int64_t ChartMeasure::get_size() const {
	return static_cast<int64_t>(_note_lines.size());
}

void ChartMeasure::add_note_line(godot::String line) {
	godot::Ref<NoteLine> note_line = memnew(NoteLine(line));
	_note_lines.push_back(note_line);
}

void ChartMeasure::add_bpm_change(double line_ind, double bpm) {
	for (BpmChange &existing : _bpm_changes) {
		if (existing.beat == line_ind) {
			existing.bpm = bpm;
			return;
		}
	}

	BpmChange change{ line_ind, bpm };
	auto position = _bpm_changes.begin();
	while (position != _bpm_changes.end() && position->beat < line_ind)
		++position;
	_bpm_changes.insert(position, change);
}

double ChartMeasure::get_bpm_at_line(int line_ind) const {
	double bpm = 0.0;
	for (const BpmChange &change : _bpm_changes) {
		if (change.beat > line_ind)
			break;
		bpm = change.bpm;
	}
	return bpm;
}

double ChartMeasure::get_line_time(double line_ind) {
	const double bpm = get_bpm_at_line(line_ind);
	if (bpm <= 0.0 || _note_lines.empty())
		return 0.0;

	// A 4-beat measure divided into N note lines has 4/N beats per line.
	return (60.0 / bpm) * (4.0 / static_cast<double>(_note_lines.size()));
}
