#pragma once

#include <vector>

#include "bpm_change.hpp"
#include "chart_measure.hpp"
#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/classes/ref_counted.hpp"
#include <godot_cpp/variant/array.hpp>

class Chart : public godot::RefCounted {
	GDCLASS(Chart, godot::RefCounted)
private:
	std::vector<godot::Ref<ChartMeasure>> _measures;
	std::vector<BpmChange> _bpm_changes;
	int _cur_bpm_change;

protected:
	static void _bind_methods();

public:
	godot::Array get_measures() const;
	godot::Array get_bpm_changes() const;
	const std::vector<godot::Ref<ChartMeasure>> &measures() const {
		return _measures;
	}

	// IMPORTANT: BPM changes must have been added before this to work
	void add_measure(godot::Ref<ChartMeasure> measure);
	void parse_bpm_changes(godot::String changes);
};
