#include "chart.hpp"

#include <cmath>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/dictionary.hpp>

void Chart::_bind_methods() {
	godot::ClassDB::bind_method(godot::D_METHOD("get_measures"), &Chart::get_measures);
	godot::ClassDB::bind_method(godot::D_METHOD("get_bpm_changes"), &Chart::get_bpm_changes);
	godot::ClassDB::bind_method(godot::D_METHOD("add_measure", "measure"), &Chart::add_measure);
	godot::ClassDB::bind_method(godot::D_METHOD("parse_bpm_changes", "changes"), &Chart::parse_bpm_changes);
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::ARRAY, "measures"), "", "get_measures");
	ADD_PROPERTY(godot::PropertyInfo(godot::Variant::ARRAY, "bpm_changes"), "", "get_bpm_changes");
}

godot::Array Chart::get_measures() const {
	godot::Array result;
	for (const godot::Ref<ChartMeasure> &measure : _measures)
		result.append(measure);
	return result;
}

godot::Array Chart::get_bpm_changes() const {
	godot::Array result;
	for (const BpmChange &change : _bpm_changes) {
		godot::Dictionary entry;
		entry["beat"] = change.beat;
		entry["bpm"] = change.bpm;
		result.append(entry);
	}
	return result;
}

void Chart::add_measure(godot::Ref<ChartMeasure> measure) {
	for (int i = 0; i < _bpm_changes.size(); i++) {
		if (_bpm_changes[i].beat / 4 == _measures.size()) {
			auto rem = std::fmod(_bpm_changes[i].beat, 4);
			measure->add_bpm_change(rem * measure->size() / 4.0, _bpm_changes[i].bpm);
		}
	}
	_measures.push_back(measure);
}

void Chart::parse_bpm_changes(godot::String change_str) {
	_bpm_changes.clear();
	auto changes = change_str.split(",");
	for (const godot::String &change : changes) {
		auto split = change.split("=");
		if (split.size() != 2)
			continue;

		auto beat = split[0].to_float();
		auto bpm = split[1].to_float();
		_bpm_changes.push_back(BpmChange{
				beat,
				bpm,
		});
	}

	auto prev_bpm = _bpm_changes[0].bpm; //we can safely assume the chart starts with a bpm at time 0
	for (int measure_index = 0; measure_index < static_cast<int>(_measures.size()); measure_index++) {
		_measures[measure_index]->add_bpm_change(0, prev_bpm);
		for (const auto &change : _bpm_changes) {
			if (change.beat / 4 == measure_index) {
				auto remainder = std::fmod(change.beat, 4.0);
				const godot::Ref<ChartMeasure> &measure = _measures[measure_index];
				measure->add_bpm_change(remainder * measure->size() / 4.0, change.bpm);
				prev_bpm = change.bpm;
			}
		}
	}
}
